#include "openglapp.h"
#include "ui_openglapp.h"
#include <QButtonGroup>
#include <QLabel>
#include <cmath>
#include <algorithm>
#include <QScrollBar>
#include <QStyle>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QStandardItemModel>

OpenGLApp::OpenGLApp(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::OpenGLApp)
{
    ui->setupUi(this);

    // Görünüm butonları: 3D, XY (önden), YZ (yandan), XZ (üstten)
    connect(ui->view3D, &QPushButton::clicked, this, [this]{ ui->panelGL->setViewMode(0); });
    connect(ui->viewXY, &QPushButton::clicked, this, [this]{ ui->panelGL->setViewMode(1); });
    connect(ui->viewYZ, &QPushButton::clicked, this, [this]{ ui->panelGL->setViewMode(2); });
    connect(ui->viewXZ, &QPushButton::clicked, this, [this]{ ui->panelGL->setViewMode(3); });

    // Shading seçimi: Yok (orijinal) / Gouraud (köşe başına) / Phong (piksel başına)
    connect(ui->flatButton,    &QPushButton::clicked, this, [this]{ ui->panelGL->setShadingMode(0); });
    connect(ui->gouraudButton, &QPushButton::clicked, this, [this]{ ui->panelGL->setShadingMode(1); });
    connect(ui->phongButton,   &QPushButton::clicked, this, [this]{ ui->panelGL->setShadingMode(2); });

    // Işık konumu: spinbox değiştikçe anında uygulanır
    auto sendLight = [this]{
        ui->panelGL->setLightPosition(ui->xLight->value(), ui->yLight->value(), ui->zLight->value());
    };
    for(QDoubleSpinBox *sb : {ui->xLight, ui->yLight, ui->zLight})
        connect(sb, &QDoubleSpinBox::valueChanged, this, sendLight);
    connect(ui->lightResetButton, &QPushButton::clicked, this, [this]{
        ui->xLight->setValue(0.0);
        ui->yLight->setValue(1.0);
        ui->zLight->setValue(0.0);
        ui->specularValue->setValue(0.7);
        ui->attenuationValue->setValue(0.15);
        ui->intensityValue->setValue(1.0);
    });

    // Specular (ks): kaydırıcı 0..100 ile kutu 0.00..1.00 birbirini günceller
    connect(ui->specularSlider, &QSlider::valueChanged, this, [this](int v){
        ui->specularValue->setValue(v / 100.0);
    });
    connect(ui->specularValue, &QDoubleSpinBox::valueChanged, this, [this](double ks){
        const QSignalBlocker block(ui->specularSlider);
        ui->specularSlider->setValue((int)std::lround(ks * 100.0));
        ui->panelGL->setSpecular(ks);
    });
    ui->panelGL->setSpecular(ui->specularValue->value());

    // Attenuation (k): kaydırıcı 0..100 ile kutu 0.00..1.00 birbirini günceller
    connect(ui->attenuationSlider, &QSlider::valueChanged, this, [this](int v){
        ui->attenuationValue->setValue(v / 100.0);
    });
    connect(ui->attenuationValue, &QDoubleSpinBox::valueChanged, this, [this](double k){
        const QSignalBlocker block(ui->attenuationSlider);
        ui->attenuationSlider->setValue((int)std::lround(k * 100.0));
        ui->panelGL->setAttenuation(k);
    });
    ui->panelGL->setAttenuation(ui->attenuationValue->value());

    // Işık şiddeti (cd): kaydırıcı 0..100 ile kutu 0.0..10.0 cd birbirini günceller
    connect(ui->intensitySlider, &QSlider::valueChanged, this, [this](int v){
        ui->intensityValue->setValue(v / 10.0);
    });
    connect(ui->intensityValue, &QDoubleSpinBox::valueChanged, this, [this](double cd){
        const QSignalBlocker block(ui->intensitySlider);
        ui->intensitySlider->setValue((int)std::lround(cd * 10.0));
        ui->panelGL->setLightIntensity(cd);
    });
    ui->panelGL->setLightIntensity(ui->intensityValue->value());
    sendLight();

    // ---- TEXTURE ----
    // Grubun başlığındaki kutu dokuyu açar/kapatır
    connect(ui->textureGroup, &QGroupBox::toggled, ui->panelGL, &MyPanelOpenGL::setTextureEnabled);

    // Doku kaynağı: program içi checker ya da diskten resim
    connect(ui->checkerButton, &QPushButton::clicked, this, [this]{
        ui->panelGL->useCheckerTexture();
        ui->textureInfo->setText(QString::fromUtf8("Checker 256×256"));
    });
    connect(ui->loadTextureButton, &QPushButton::clicked, this, [this]{
        QString path = QFileDialog::getOpenFileName(this, QString::fromUtf8("Doku resmi seç"), QString(),
                           "Resimler (*.png *.jpg *.jpeg *.bmp *.gif *.tif *.tiff)");
        if(path.isEmpty()) return;  // iptal
        QImage img(path);
        if(img.isNull()){
            QMessageBox::warning(this, "Texture", QString::fromUtf8("Resim açılamadı:\n") + path);
            return;
        }
        ui->panelGL->setTextureImage(img);
        ui->textureInfo->setText(QString::fromUtf8("%1  %2×%3")
                                     .arg(QFileInfo(path).fileName()).arg(img.width()).arg(img.height()));
    });

    connect(ui->mappingCombo, &QComboBox::currentIndexChanged, ui->panelGL, &MyPanelOpenGL::setMappingMode);
    connect(ui->wrapCombo,    &QComboBox::currentIndexChanged, ui->panelGL, &MyPanelOpenGL::setWrapMode);
    connect(ui->filterCombo,  &QComboBox::currentIndexChanged, ui->panelGL, &MyPanelOpenGL::setTextureFilter);
    connect(ui->groundCheck,  &QCheckBox::toggled,             ui->panelGL, &MyPanelOpenGL::setGroundVisible);

    // Tiling: kaydırıcı ve kutu birbirini günceller (1x..8x)
    connect(ui->tilingSlider, &QSlider::valueChanged, ui->tilingValue, &QSpinBox::setValue);
    connect(ui->tilingValue, &QSpinBox::valueChanged, this, [this](int v){
        const QSignalBlocker block(ui->tilingSlider);
        ui->tilingSlider->setValue(v);
        ui->panelGL->setUvScale(v);
    });

    // Anisotropic desteklenmiyorsa seçenek devre dışı; destekleniyorsa en büyük değeri göster
    connect(ui->panelGL, &MyPanelOpenGL::anisotropyInfo, this, [this](bool ok, float maxAniso){
        if(ok){
            ui->filterCombo->setItemText(3, QString("Anisotropic (%1x)").arg(maxAniso));
        }else{
            ui->filterCombo->setItemText(3, QString::fromUtf8("Anisotropic (desteklenmiyor)"));
            if(auto *m = qobject_cast<QStandardItemModel*>(ui->filterCombo->model()))
                m->item(3)->setEnabled(false);
        }
    });

    // Başlangıçta panel ile arayüzdeki değerler aynı olsun
    ui->panelGL->setTextureEnabled(ui->textureGroup->isChecked());
    ui->panelGL->setMappingMode(ui->mappingCombo->currentIndex());
    ui->panelGL->setWrapMode(ui->wrapCombo->currentIndex());
    ui->panelGL->setTextureFilter(ui->filterCombo->currentIndex());
    ui->panelGL->setUvScale(ui->tilingValue->value());
    ui->panelGL->setGroundVisible(ui->groundCheck->isChecked());

    // Mirror ve shear eksen seçimleri aynı groupbox içinde; birbirini etkilemesinler diye ayrı gruplar
    auto *mirrorGroup = new QButtonGroup(this);
    mirrorGroup->addButton(ui->xMirror);
    mirrorGroup->addButton(ui->yMirror);
    mirrorGroup->addButton(ui->zMirror);
    auto *shearGroup = new QButtonGroup(this);
    shearGroup->addButton(ui->xShear);
    shearGroup->addButton(ui->yShear);
    shearGroup->addButton(ui->zShear);

    // Toggle butonları o anki durumu gösterir
    connect(ui->toggleButton, &QPushButton::toggled, this, [this](bool on){
        ui->toggleButton->setText(on ? "Wireframe" : "Solid");
    });
    connect(ui->projectionToggle, &QPushButton::toggled, this, [this](bool on){
        ui->projectionToggle->setText(on ? "Orthographic" : "Perspective");
    });

    // Başlangıçta kontrol paneli dar, 3D görünüm geniş olsun
    ui->splitter->setStretchFactor(0, 0);
    ui->splitter->setStretchFactor(1, 1);
    // "role" özelliği uic tarafından widget'lar stillendikten sonra atanabiliyor;
    // QSS'teki QLabel[role="..."] kurallarının eşleşmesi için yeniden stillendir
    for(QWidget *w : findChildren<QWidget*>()){
        if(w->property("role").isValid()){
            w->style()->unpolish(w);
            w->style()->polish(w);
        }
    }

    // Kontrol paneli içeriği kırpılmasın: genişliği içeriğin minimumuna göre ayarla
    ui->controlPanel->ensurePolished();
    int panelWidth = ui->controlPanel->minimumSizeHint().width()
                   + ui->controlScroll->verticalScrollBar()->sizeHint().width();
    ui->controlScroll->setMinimumWidth(panelWidth);
    ui->controlScroll->setMaximumWidth(std::max(panelWidth, 460));
    ui->splitter->setSizes({panelWidth, width() - panelWidth});

    // Model matrisi paneli
    for(int r = 0; r < 4; ++r)
        for(int c = 0; c < 4; ++c)
            matrixCells[r][c] = findChild<QLabel*>(QString("m%1%2").arg(r).arg(c));
    connect(ui->panelGL, &MyPanelOpenGL::modelMatrixChanged, this, &OpenGLApp::showModelMatrix);
    showModelMatrix(ui->panelGL->modelMatrix());

}

void OpenGLApp::showModelMatrix(const QMatrix4x4 &m)
{
    for(int r = 0; r < 4; ++r){
        for(int c = 0; c < 4; ++c){
            float v = m(r, c);
            if(std::fabs(v) < 0.0005f) v = 0.0f;  // "-0.000" görünmesin
            matrixCells[r][c]->setText(QString::number(v, 'f', 3));
        }
    }
}

OpenGLApp::~OpenGLApp()
{
    delete ui;
}

void OpenGLApp::on_transButton_clicked()
{
    emit sendTranslation(ui->xTrans->value(), ui->yTrans->value(), ui->zTrans->value());
    ui->xTrans->setValue(0.0);
    ui->yTrans->setValue(0.0);
    ui->zTrans->setValue(0.0);
}

void OpenGLApp::on_scaleButton_clicked()
{
    emit sendScale(ui->xScale->value(), ui->yScale->value(), ui->zScale->value());
    ui->xScale->setValue(1.0);
    ui->yScale->setValue(1.0);
    ui->zScale->setValue(1.0);
}

void OpenGLApp::on_rotButton_clicked()
{
    emit sendRotation(ui->xRot->value(), ui->yRot->value(), ui->zRot->value(), ui->xPos->value(), ui->yPos->value(), ui->zPos->value(), ui->arbitrary->isChecked());
    ui->xRot->setValue(0);
    ui->yRot->setValue(0);
    ui->zRot->setValue(0);
    ui->xPos->setValue(0.0);
    ui->yPos->setValue(0.0);
    ui->zPos->setValue(0.0);

}

void OpenGLApp::on_mirrorButton_clicked()
{
    emit sendMirror(ui->xMirror->isChecked(), ui->yMirror->isChecked(), ui->zMirror->isChecked());
}

void OpenGLApp::on_shearButton_clicked()
{
    emit sendShear(ui->xShear->isChecked(), ui->yShear->isChecked(), ui->zShear->isChecked());
}

void OpenGLApp::on_zScale_valueChanged(double arg1)
{
    if(ui->checkScale->isChecked()){
        ui->xScale->setValue(arg1);
        ui->yScale->setValue(arg1);
    }
}

void OpenGLApp::on_yScale_valueChanged(double arg1)
{
    if(ui->checkScale->isChecked()){
        ui->xScale->setValue(arg1);
        ui->zScale->setValue(arg1);
    }
}

void OpenGLApp::on_xScale_valueChanged(double arg1)
{
    if(ui->checkScale->isChecked()){
        ui->yScale->setValue(arg1);
        ui->zScale->setValue(arg1);
    }
}

void OpenGLApp::on_arbitrary_clicked(bool checked)
{
    if(checked){
        ui->xPos->setEnabled(true);
        ui->yPos->setEnabled(true);
        ui->zPos->setEnabled(true);
    }else{
        ui->xPos->setEnabled(false);
        ui->yPos->setEnabled(false);
        ui->zPos->setEnabled(false);
    }
}
