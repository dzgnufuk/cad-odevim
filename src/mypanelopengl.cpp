#include "mypanelopengl.h"
#include "openglapp.h"
#include <qopengl.h>
#include "MatrixMath.h"
#include "RotationInfo.h"
#include <cmath>
#include <algorithm>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPainter>
#include <QResizeEvent>
#include <QOpenGLContext>

#ifndef GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT
#define GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT 0x84FF
#endif

static const GLfloat vertices[] = {
    -0.25f, -0.25f,  0.25f,  0.25f, -0.25f,  0.25f,  0.25f,  0.25f,  0.25f,// Front
     0.25f,  0.25f,  0.25f, -0.25f,  0.25f,  0.25f, -0.25f, -0.25f,  0.25f,
     0.25f, -0.25f, -0.25f, -0.25f, -0.25f, -0.25f, -0.25f,  0.25f, -0.25f,// Back
    -0.25f,  0.25f, -0.25f,  0.25f,  0.25f, -0.25f,  0.25f, -0.25f, -0.25f,
    -0.25f, -0.25f, -0.25f, -0.25f, -0.25f,  0.25f, -0.25f,  0.25f,  0.25f,// Left
    -0.25f,  0.25f,  0.25f, -0.25f,  0.25f, -0.25f, -0.25f, -0.25f, -0.25f,
     0.25f, -0.25f,  0.25f,  0.25f, -0.25f, -0.25f,  0.25f,  0.25f, -0.25f,// Right
     0.25f,  0.25f, -0.25f,  0.25f,  0.25f,  0.25f,  0.25f, -0.25f,  0.25f,
    -0.25f,  0.25f,  0.25f,  0.25f,  0.25f,  0.25f,  0.25f,  0.25f, -0.25f,// Top
     0.25f,  0.25f, -0.25f, -0.25f,  0.25f, -0.25f, -0.25f,  0.25f,  0.25f,
    -0.25f, -0.25f, -0.25f,  0.25f, -0.25f, -0.25f,  0.25f, -0.25f,  0.25f,// Bottom
     0.25f, -0.25f,  0.25f, -0.25f, -0.25f,  0.25f, -0.25f, -0.25f, -0.25f
};

static const GLfloat colors[] = {
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    1.0f, 0.0f, 0.0f, 1.0f, //Red vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 1.0f, 0.0f, 1.0f, //Green vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
    0.0f, 0.0f, 1.0f, 1.0f, //Blue vertice
};

// Her yüzün dışa bakan normali (yüz başına 6 köşe, vertices[] ile aynı sıra)
static const GLfloat normals[] = {
     0, 0, 1,  0, 0, 1,  0, 0, 1,  0, 0, 1,  0, 0, 1,  0, 0, 1,   // Front
     0, 0,-1,  0, 0,-1,  0, 0,-1,  0, 0,-1,  0, 0,-1,  0, 0,-1,   // Back
    -1, 0, 0, -1, 0, 0, -1, 0, 0, -1, 0, 0, -1, 0, 0, -1, 0, 0,   // Left
     1, 0, 0,  1, 0, 0,  1, 0, 0,  1, 0, 0,  1, 0, 0,  1, 0, 0,   // Right
     0, 1, 0,  0, 1, 0,  0, 1, 0,  0, 1, 0,  0, 1, 0,  0, 1, 0,   // Top
     0,-1, 0,  0,-1, 0,  0,-1, 0,  0,-1, 0,  0,-1, 0,  0,-1, 0,   // Bottom
};

// TEXTURE: köşe başına doku koordinatları (u, v), vertices[] ile aynı sıra.
// Her yüz dışarıdan bakıldığında sol alt (0,0), sağ üst (1,1) olacak şekilde dizildi;
// altı yüzün köşe sırası aynı düzende olduğu için hepsi aynı 6 UV'yi kullanır.
#define FACE_UV 0,0, 1,0, 1,1,  1,1, 0,1, 0,0
static const GLfloat texCoords[] = {
    FACE_UV,   // Front
    FACE_UV,   // Back
    FACE_UV,   // Left
    FACE_UV,   // Right
    FACE_UV,   // Top
    FACE_UV,   // Bottom
};
#undef FACE_UV

// TEXTURE: filtreleme farkını görmek için büyük, kameradan uzaklaşan zemin düzlemi.
// Küpün hemen altında (küp -0.25'te bitiyor), 40 x 40 birim; doku 20 kez tekrar eder.
static constexpr GLfloat kGroundY = -0.26f, kGroundE = 20.0f, kGroundTiles = 20.0f;
static const GLfloat groundVertices[] = {
    -kGroundE, kGroundY,  kGroundE,   kGroundE, kGroundY,  kGroundE,   kGroundE, kGroundY, -kGroundE,
     kGroundE, kGroundY, -kGroundE,  -kGroundE, kGroundY, -kGroundE,  -kGroundE, kGroundY,  kGroundE,
};
static const GLfloat groundUV[] = {
    0, 0,  kGroundTiles, 0,  kGroundTiles, kGroundTiles,
    kGroundTiles, kGroundTiles,  0, kGroundTiles,  0, 0,
};
static const GLfloat groundNormals[] = { 0,1,0, 0,1,0, 0,1,0, 0,1,0, 0,1,0, 0,1,0 };
static const GLfloat groundColors[] = {
    0.5f,0.5f,0.5f,1, 0.5f,0.5f,0.5f,1, 0.5f,0.5f,0.5f,1,
    0.5f,0.5f,0.5f,1, 0.5f,0.5f,0.5f,1, 0.5f,0.5f,0.5f,1,
};

// Varsayılan ışık konumu, kullanıcı koordinatlarında (arayüzdeki x, y, z ile aynı):
// küpün tam üstünde
static const float kDefaultLight[3] = {0.0f, 1.0f, 0.0f};

// Başlangıç kamera açısı: neredeyse tam önden bakış. X ekranda yatay (sağa), Y dikey (yukarı),
// +Z ekranın içine doğru gider; hafif eğim Z ekseninin sağ üste doğru görünmesini sağlar.
static const float kDefaultYaw = -15.0f;
static const float kDefaultPitch = 15.0f;
static const float kDefaultDistance = 2.5f;

// MatrixMath dizileri sütun-öncelikli ([sütun][satır]) tutulur; QMatrix4x4 kurucusu satır-öncelikli bekler
static QMatrix4x4 toQMatrix(const GLfloat (&m)[4][4])
{
    return QMatrix4x4(&m[0][0]).transposed();
}

void MyPanelOpenGL::LineSet::add(float x1, float y1, float z1, float x2, float y2, float z2,
                                 float r, float g, float b)
{
    positions.insert(positions.end(), {x1, y1, z1, x2, y2, z2});
    colors.insert(colors.end(), {r, g, b, 1.0f, r, g, b, 1.0f});
}

// Eksen etiketleri ve ipucu, GL çiziminin üstündeki şeffaf bir widget'ta çizilir.
// (paintGL içinde QPainter kullanmak bu projenin GL durumuyla çakışıp hiçbir şey çizmiyordu.)
class AxisOverlay : public QWidget
{
public:
    explicit AxisOverlay(MyPanelOpenGL *panel) : QWidget(panel), panel(panel)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAttribute(Qt::WA_NoSystemBackground);
    }
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        panel->paintOverlay(painter);
    }
private:
    MyPanelOpenGL *panel;
};

MyPanelOpenGL::MyPanelOpenGL(QWidget *parent) : QOpenGLWidget(parent)
{
    wireframeState = false;
    projectionState = false;
    shadingMode = 0;  // varsayılan: aydınlatma yok (orijinal düz renkler)
    for(int i = 0; i < 3; ++i) lightUser[i] = kDefaultLight[i];
    specularStrength = 0.7f;
    attenuation = 0.15f;
    lightIntensity = 1.0f;  // cd
    buildLightMarker();
    projtoOrthRatio = 0.40;
    viewMode = 0;
    viewWidth = viewHeight = 1;
    dragging = false;
    resetCamera();

    MatrixMath::makeIdentity(&tranMatrix);
    MatrixMath::makeIdentity(&scaleMatrix);
    MatrixMath::makeIdentity(&rotXMatrix);
    MatrixMath::makeIdentity(&rotYMatrix);
    MatrixMath::makeIdentity(&rotZMatrix);
    MatrixMath::makeIdentity(&mMatrix);

    buildGrids();
    setCursor(Qt::OpenHandCursor);

    overlay = new AxisOverlay(this);
    overlay->setGeometry(rect());
}

MyPanelOpenGL::~MyPanelOpenGL()
{
    // Doku GPU'da duruyor: silmek için GL context'i aktif olmalı
    makeCurrent();
    delete texture;
    doneCurrent();
}

// ======================= TEXTURE =======================

// Varsayılan doku: 256x256, 8x8 kareli dama tahtası. Program içinde üretilir, dosya gerekmez.
// Sol üst kare kırmızı: dokunun yüzeyde dönüp dönmediği / aynalanıp aynalanmadığı görülsün.
QImage MyPanelOpenGL::makeCheckerImage()
{
    const int size = 256, cell = size / 8;
    QImage img(size, size, QImage::Format_RGBA8888);
    for(int y = 0; y < size; ++y)
        for(int x = 0; x < size; ++x){
            bool dark = ((x / cell) + (y / cell)) % 2 == 1;
            QColor c = dark ? QColor(55, 58, 68) : QColor(235, 235, 235);
            if(x < cell && y < cell) c = QColor(220, 60, 60);
            img.setPixelColor(x, y, c);
        }
    return img;
}

// QImage (CPU) -> QOpenGLTexture (GPU). Mipmap zinciri burada bir kez üretilir
// (glGenerateMipmap); trilinear/anisotropic filtre bu seviyeleri kullanır.
void MyPanelOpenGL::uploadTexture()
{
    delete texture;

    QImage img = textureImage;
    GLint maxSize = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxSize);  // ekran kartının kabul ettiği en büyük boyut
    if(maxSize > 0 && (img.width() > maxSize || img.height() > maxSize))
        img = img.scaled(maxSize, maxSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    // QImage'in ilk satırı resmin üstüdür, OpenGL'de ise v = 0 resmin altıdır: dikey çevir
    texture = new QOpenGLTexture(img.mirrored(), QOpenGLTexture::GenerateMipMaps);
}

// Wrapping ve filtering, dokuya bağlı ayarlardır (glTexParameter). Her karede bağlandıktan
// sonra uygulanır; böylece UI'dan değiştirmek için GL context'ine ihtiyaç kalmaz.
void MyPanelOpenGL::applySamplerSettings()
{
    // Wrapping: [0,1] dışındaki UV'lerde ne olacağı
    static const QOpenGLTexture::WrapMode wraps[] = {
        QOpenGLTexture::Repeat,          // tekrar et (u = 1.3 -> 0.3)
        QOpenGLTexture::ClampToEdge,     // kenar pikselini uzat
        QOpenGLTexture::MirroredRepeat,  // aynalayarak tekrar et
    };
    texture->setWrapMode(wraps[wrapMode]);

    // Filtering: (küçültme, büyütme) filtreleri
    switch(filterMode){
    case 0:  // Nearest neighbour: en yakın teksel, bloklu görünüm / uzakta titreşim
        texture->setMinMagFilters(QOpenGLTexture::Nearest, QOpenGLTexture::Nearest);
        break;
    case 1:  // Bilinear: en yakın 4 teksel ağırlıklı ortalama, mipmap yok
        texture->setMinMagFilters(QOpenGLTexture::Linear, QOpenGLTexture::Linear);
        break;
    default: // Trilinear: iki mip seviyesinde bilinear + aralarında doğrusal geçiş
        texture->setMinMagFilters(QOpenGLTexture::LinearMipMapLinear, QOpenGLTexture::Linear);
        break;
    }
    // Anisotropic: trilinear + eğik bakılan yüzeylerde uzun eksen boyunca daha fazla örnek
    // (1 = kapalı)
    if(anisoSupported)
        texture->setMaximumAnisotropy(filterMode == 3 ? maxAniso : 1.0f);
}

void MyPanelOpenGL::setTextureImage(const QImage &image)
{
    textureImage = image;
    if(!isValid()) return;  // GL henüz hazır değil: initializeGL yükleyecek
    makeCurrent();          // UI'dan çağrıldık; GL komutları için context'i aktif et
    uploadTexture();
    doneCurrent();
    update();
}

void MyPanelOpenGL::useCheckerTexture()  { setTextureImage(makeCheckerImage()); }
void MyPanelOpenGL::setTextureEnabled(bool on) { textureEnabled = on; update(); }
void MyPanelOpenGL::setMappingMode(int mode)   { mappingMode = mode; update(); }
void MyPanelOpenGL::setWrapMode(int mode)      { wrapMode = mode; update(); }
void MyPanelOpenGL::setTextureFilter(int mode) { filterMode = mode; update(); }
void MyPanelOpenGL::setUvScale(double scale)   { uvScale = (float)scale; update(); }
void MyPanelOpenGL::setGroundVisible(bool on)  { groundVisible = on; update(); }

void MyPanelOpenGL::drawGround(const QMatrix4x4 &view)
{
    shaderProgram.setUniformValue("mMatrix", QMatrix4x4());  // zemin dünya koordinatında
    shaderProgram.setUniformValue("nMatrix", view.normalMatrix());
    shaderProgram.setUniformValue("shadingMode", shadingMode);
    shaderProgram.setUniformValue("useTexture", textureEnabled ? 1 : 0);
    shaderProgram.setUniformValue("mappingMode", 0);  // zemin her zaman kendi UV'lerini kullanır
    shaderProgram.setAttributeArray("vertex", groundVertices, 3, 0);
    shaderProgram.setAttributeArray("vertexColor", groundColors, 4, 0);
    shaderProgram.setAttributeArray("vertexNormal", groundNormals, 3, 0);
    shaderProgram.setAttributeArray("vertexUV", groundUV, 2, 0);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void MyPanelOpenGL::buildGrids()
{
    const float extent = 2.0f, step = 0.25f;
    const int n = (int)std::lround(extent / step);
    for(int i = -n; i <= n; ++i){
        if(i == 0) continue;  // eksen çizgileri ayrıca çiziliyor
        float t = i * step;
        bool major = (i % 4 == 0);
        float c = major ? 0.34f : 0.22f;
        float r = c, g = c + 0.01f, b = c + 0.04f;
        grids[0].add(t, 0, -extent, t, 0, extent, r, g, b);   // XZ
        grids[0].add(-extent, 0, t, extent, 0, t, r, g, b);
        grids[1].add(t, -extent, 0, t, extent, 0, r, g, b);   // XY
        grids[1].add(-extent, t, 0, extent, t, 0, r, g, b);
        grids[2].add(0, t, -extent, 0, t, extent, r, g, b);   // YZ
        grids[2].add(0, -extent, t, 0, extent, t, r, g, b);
    }
    // Eksenlerin negatif yarıları: soluk
    const float d = 0.30f;
    grids[0].add(-extent, 0, 0, 0, 0, 0, d, d, d + 0.04f);
    grids[0].add(0, 0, -extent, 0, 0, extent, d, d, d + 0.04f);
    grids[1].add(-extent, 0, 0, 0, 0, 0, d, d, d + 0.04f);
    grids[1].add(0, -extent, 0, 0, 0, 0, d, d, d + 0.04f);
    grids[2].add(0, -extent, 0, 0, 0, 0, d, d, d + 0.04f);
    grids[2].add(0, 0, -extent, 0, 0, extent, d, d, d + 0.04f);

    // Pozitif eksenler. MatrixMath::translate z'yi ters çevirdiği için kullanıcının +z yönü
    // dünya koordinatında -z'dir; Z ekseni bu yüzden -z'ye doğru çiziliyor.
    axes.add(0, 0, 0, 1, 0, 0, 0.95f, 0.36f, 0.36f);
    axes.add(0, 0, 0, 0, 1, 0, 0.45f, 0.85f, 0.40f);
    axes.add(0, 0, 0, 0, 0, -1, 0.40f, 0.60f, 1.00f);
}

// Kullanıcının +z yönü dünyada -z olduğu için (bkz. buildGrids) z ters çevrilir
QVector3D MyPanelOpenGL::lightWorldPos() const
{
    return QVector3D(lightUser[0], lightUser[1], -lightUser[2]);
}

// Işığın sahnedeki yeri: küçük sarı bir 3 eksenli yıldız
void MyPanelOpenGL::buildLightMarker()
{
    lightMarker = LineSet();
    const QVector3D p = lightWorldPos();
    const float s = 0.08f, r = 1.0f, g = 0.85f, b = 0.25f;
    lightMarker.add(p.x()-s, p.y(), p.z(), p.x()+s, p.y(), p.z(), r, g, b);
    lightMarker.add(p.x(), p.y()-s, p.z(), p.x(), p.y()+s, p.z(), r, g, b);
    lightMarker.add(p.x(), p.y(), p.z()-s, p.x(), p.y(), p.z()+s, r, g, b);
    const float d = s * 0.6f;
    lightMarker.add(p.x()-d, p.y()-d, p.z()-d, p.x()+d, p.y()+d, p.z()+d, r, g, b);
    lightMarker.add(p.x()-d, p.y()+d, p.z()-d, p.x()+d, p.y()-d, p.z()+d, r, g, b);
    lightMarker.add(p.x()-d, p.y()-d, p.z()+d, p.x()+d, p.y()+d, p.z()-d, r, g, b);
    lightMarker.add(p.x()-d, p.y()+d, p.z()+d, p.x()+d, p.y()-d, p.z()-d, r, g, b);
}

void MyPanelOpenGL::setLightIntensity(double cd)
{
    lightIntensity = (float)cd;
    update();
}

void MyPanelOpenGL::setAttenuation(double k)
{
    attenuation = (float)k;
    update();
}

void MyPanelOpenGL::setSpecular(double ks)
{
    specularStrength = (float)ks;
    update();
}

void MyPanelOpenGL::setLightPosition(double x, double y, double z)
{
    lightUser[0] = (float)x; lightUser[1] = (float)y; lightUser[2] = (float)z;
    buildLightMarker();
    redraw();
}

void MyPanelOpenGL::initializeGL(){

    glClearColor(0.12f, 0.12f, 0.14f, 1.0f);

    shaderProgram.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/vertexShader.vsh");
    shaderProgram.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/fragmentShader.fsh");

    // macOS'un eski (legacy) OpenGL'inde 0 numaralı attribute dizi olarak açık değilse hiçbir şey
    // çizilmez. Izgara/eksen çizerken vertexNormal kapalı olduğu için 0'a "vertex" sabitlenir.
    shaderProgram.bindAttributeLocation("vertex", 0);
    shaderProgram.bindAttributeLocation("vertexColor", 1);
    shaderProgram.bindAttributeLocation("vertexNormal", 2);
    shaderProgram.bindAttributeLocation("vertexUV", 3);
    shaderProgram.link();

    // TEXTURE: anisotropic filtering bir eklentidir (GL_EXT_texture_filter_anisotropic);
    // varsa ekran kartının izin verdiği en büyük değeri sorgula
    anisoSupported = context()->hasExtension("GL_EXT_texture_filter_anisotropic");
    if(anisoSupported) glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &maxAniso);
    emit anisotropyInfo(anisoSupported, maxAniso);

    // Varsayılan doku: checker (kullanıcı daha önce resim seçmediyse)
    if(textureImage.isNull()) textureImage = makeCheckerImage();
    uploadTexture();

    numCubeVertices = 36;

    //Prepare Cube Buffer
    cubeBuffer.create();
    cubeBuffer.bind();
    cubeBuffer.allocate(numCubeVertices*(3+4)*sizeof(GLfloat));

    //Load the buffer
    cubeBuffer.write(0, vertices, numCubeVertices*3*sizeof(GLfloat));
    cubeBuffer.write(numCubeVertices*3*sizeof(GLfloat), colors, numCubeVertices*4*sizeof(GLfloat));
    cubeBuffer.release();
}

void MyPanelOpenGL::resizeGL(int width,int height){
    viewWidth = std::max(width, 1);
    viewHeight = std::max(height, 1);
}

void MyPanelOpenGL::buildMatrices(QMatrix4x4 &proj, QMatrix4x4 &view) const
{
    const float aspect = (float) std::max(width(), 1) / std::max(height(), 1);
    proj.setToIdentity();
    view.setToIdentity();

    if(viewMode == 0){
        // Serbest 3D görünüm: kamera orijin etrafında yaw/pitch ile döner
        GLfloat p[4][4];
        if(projectionState){
            MatrixMath::makeOrthographicMatrix(&p, 0.1f, 100.0f, 1.0f, -1.0f, aspect, -aspect);
        }else{
            // Yakın düzlem 0.1, dikey görüş açısı 90°
            MatrixMath::makePerspectiveMatrix(&p, 0.1f, 100.0f, 0.1f, -0.1f, 0.1f*aspect, -0.1f*aspect);
        }
        proj = toQMatrix(p);

        view.translate(0.0f, 0.0f, -camDistance);
        view.rotate(camPitch, 1.0f, 0.0f, 0.0f);
        view.rotate(camYaw, 0.0f, 1.0f, 0.0f);
        if(projectionState){
            // Ortografikte uzaklık görüntüyü değiştirmez; yakınlaştırmayı ölçekle yap
            view.scale(projtoOrthRatio * kDefaultDistance / camDistance);
        }
    }else{
        // Düzlem görünümü: eksene hizalı, derinliksiz ortografik bakış
        // ±1.5 birim: ötelenmiş küp de kadrajda kalır (tekerlekle yakınlaştırılabilir)
        float extent = 1.5f * camDistance / kDefaultDistance;
        proj.ortho(-extent*aspect, extent*aspect, -extent, extent, 0.1f, 100.0f);
        view.translate(0.0f, 0.0f, -5.0f);
        if(viewMode == 2){
            view.rotate(-90.0f, 0.0f, 1.0f, 0.0f);  // YZ: +X ekseninden bakış
        }else if(viewMode == 3){
            view.rotate(90.0f, 1.0f, 0.0f, 0.0f);   // XZ: +Y ekseninden (üstten) bakış
        }
    }
}

void MyPanelOpenGL::drawLines(const LineSet &lines)
{
    shaderProgram.setAttributeArray("vertex", lines.positions.data(), 3, 0);
    shaderProgram.setAttributeArray("vertexColor", lines.colors.data(), 4, 0);
    glDrawArrays(GL_LINES, 0, lines.vertexCount());
}

void MyPanelOpenGL::paintGL(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    QMatrix4x4 proj, view;
    buildMatrices(proj, view);

    shaderProgram.bind();
    shaderProgram.setUniformValue("pMatrix", proj);
    shaderProgram.setUniformValue("vMatrix", view);
    // Işık dünya koordinatında sabit; shader'a göz uzayındaki konumu verilir
    shaderProgram.setUniformValue("lightPos", view.map(lightWorldPos()));
    shaderProgram.setUniformValue("specularStrength", specularStrength);
    shaderProgram.setUniformValue("attenuation", attenuation);
    shaderProgram.setUniformValue("lightIntensity", lightIntensity);
    shaderProgram.setUniformValue("shadingMode", 0);  // ızgara ve eksenler aydınlatılmaz
    shaderProgram.setUniformValue("useTexture", 0);   // ...ve dokusuz çizilir
    // TEXTURE: dokuyu texture unit 0'a bağla, sampler'a "unit 0'dan oku" de
    texture->bind(0);
    applySamplerSettings();
    shaderProgram.setUniformValue("tex", 0);
    shaderProgram.setUniformValue("uvScale", uvScale);
    shaderProgram.enableAttributeArray("vertex");
    shaderProgram.enableAttributeArray("vertexColor");

    // Izgara ve eksenler (dünya koordinatında, model matrisi birim)
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    shaderProgram.setUniformValue("mMatrix", QMatrix4x4());
    int gridIndex = (viewMode == 1) ? 1 : (viewMode == 2) ? 2 : 0;
    // Zemin açıkken yatay (XZ) ızgara gizlenir; zeminin üstünde havada asılı durmasın
    if(!(groundVisible && gridIndex == 0)) drawLines(grids[gridIndex]);
    glLineWidth(2.0f);
    drawLines(axes);
    if(shadingMode != 0) drawLines(lightMarker);  // ışık yalnızca aydınlatma açıkken gösterilir
    glLineWidth(1.0f);

    // TEXTURE: zemin düzlemi (filtreleme karşılaştırması için)
    shaderProgram.enableAttributeArray("vertexNormal");
    shaderProgram.enableAttributeArray("vertexUV");
    if(groundVisible) drawGround(view);

    // Küp
    if(wireframeState){
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }else{
        glEnable(GL_DEPTH_TEST);
        // Culling kapalı: kamera küpün içine girdiğinde iç yüzler de görünsün
        // (derinlik testi gizli yüzleri zaten eliyor)
        glDisable(GL_CULL_FACE);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    shaderProgram.setUniformValue("mMatrix", mMatrix);
    // Normal matrisi: scale/shear sonrası da normaller yüzeye dik kalsın diye (VM)^-T
    shaderProgram.setUniformValue("nMatrix", (view * toQMatrix(mMatrix)).normalMatrix());
    // Wireframe'de aydınlatma anlamsız: kenarlar düz renkte çizilir
    shaderProgram.setUniformValue("shadingMode", wireframeState ? 0 : shadingMode);
    // Wireframe'de doku da kullanılmaz
    shaderProgram.setUniformValue("useTexture", (textureEnabled && !wireframeState) ? 1 : 0);
    shaderProgram.setUniformValue("mappingMode", mappingMode);
    shaderProgram.setAttributeArray("vertex", vertices,3 ,0);
    shaderProgram.setAttributeArray("vertexColor", colors, 4, 0);
    shaderProgram.setAttributeArray("vertexNormal", normals, 3, 0);
    shaderProgram.setAttributeArray("vertexUV", texCoords, 2, 0);
    glDrawArrays(GL_TRIANGLES, 0, numCubeVertices);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    shaderProgram.disableAttributeArray("vertexNormal");
    shaderProgram.disableAttributeArray("vertexUV");
    texture->release();

    //Disable the vertex attribute and release the shader program from memory
    shaderProgram.disableAttributeArray("vertex");
    shaderProgram.disableAttributeArray("vertexColor");
    shaderProgram.release();
}

void MyPanelOpenGL::redraw()
{
    update();
    if(overlay) overlay->update();
}

void MyPanelOpenGL::resizeEvent(QResizeEvent *e)
{
    QOpenGLWidget::resizeEvent(e);
    if(overlay) overlay->setGeometry(rect());
}

void MyPanelOpenGL::paintOverlay(QPainter &painter)
{
    QMatrix4x4 proj, view;
    buildMatrices(proj, view);
    const QMatrix4x4 pv = proj * view;

    auto toScreen = [&](const QVector3D &p, QPointF &out) {
        QVector4D c = pv * QVector4D(p, 1.0f);
        if(c.w() <= 0.0001f) return false;
        out = QPointF((c.x()/c.w() + 1.0f) * 0.5f * width(),
                      (1.0f - c.y()/c.w()) * 0.5f * height());
        return true;
    };

    QPointF origin;
    if(!toScreen(QVector3D(0, 0, 0), origin)) return;

    struct Label { QVector3D pos; const char *text; QColor color; };
    const Label labels[] = {
        { QVector3D(1.12f, 0, 0),  "X", QColor(242, 92, 92) },
        { QVector3D(0, 1.12f, 0),  "Y", QColor(115, 217, 102) },
        { QVector3D(0, 0, -1.12f), "Z", QColor(102, 153, 255) },
    };

    painter.setRenderHint(QPainter::TextAntialiasing);
    if(shadingMode != 0){
        QPointF ls;
        if(toScreen(lightWorldPos(), ls)){
            QFont lf = painter.font();
            lf.setPointSize(10);
            painter.setFont(lf);
            painter.setPen(QColor(255, 217, 64));
            painter.drawText(QPointF(ls.x() + 9, ls.y() - 7), QString::fromUtf8("Işık"));
        }
    }
    QFont f = painter.font();
    f.setBold(true);
    f.setPointSize(12);
    painter.setFont(f);

    for(const Label &l : labels){
        QPointF s;
        if(!toScreen(l.pos, s)) continue;
        // Kameraya doğru bakan eksen (düzlem görünümlerinde) orijine çakışır; etiketi atla
        if(QLineF(origin, s).length() < 12.0) continue;
        painter.setPen(l.color);
        painter.drawText(QRectF(s.x() - 10, s.y() - 10, 20, 20), Qt::AlignCenter, l.text);
    }

    // Rotasyon göstergesi (sol üst)
    if(hasRotation){
        auto deg = [](double v){ return QString::number(v, 'f', 1) + QString::fromUtf8("°"); };
        QFont rf = painter.font();
        rf.setBold(false);
        rf.setPointSize(11);
        painter.setFont(rf);
        const QFontMetrics fm(rf);
        const int lh = fm.height() + 2;

        QString pivot = lastRotArbitrary
            ? QString("nokta (%1, %2, %3)").arg(lastRotPivot[0], 0, 'f', 2)
                                          .arg(lastRotPivot[1], 0, 'f', 2)
                                          .arg(lastRotPivot[2], 0, 'f', 2)
            : QString::fromUtf8("kendi merkezi");

        // Durum doğrudan model matrisinden okunur: üst 3x3 = yönelim, son sütun = konum
        const float eps = 1e-3f;
        bool orientOk = true, posOk = true;
        for(int c = 0; c < 3; ++c)
            for(int r = 0; r < 3; ++r)
                if(std::fabs(mMatrix[c][r] - (r == c ? 1.0f : 0.0f)) > eps) orientOk = false;
        for(int r = 0; r < 3; ++r)
            if(std::fabs(mMatrix[3][r]) > eps) posOk = false;
        QString state;
        if(orientOk && posOk){
            state = QString::fromUtf8("Durum: başlangıçta");
        }else{
            QStringList diff;
            if(!orientOk) diff << QString::fromUtf8("yönelim farklı");
            if(!posOk)    diff << QString::fromUtf8("konum farklı");
            state = QString::fromUtf8("Durum: başlangıçta değil (") + diff.join(", ") + ")";
        }
        const bool atStart = orientOk && posOk;

        // Toplam rotasyon: girilen sayılar değil, matrisin kendisinden hesaplanır
        const RotationInfo ri = computeRotationInfo(mMatrix);
        auto degN = [&](double v){ return deg(v <= -179.95 ? 180.0 : v); };  // -180 yerine 180
        QString total, totalAxis;
        if(ri.pureRotation){
            total = QString::fromUtf8("Toplam:        X %1   Y %2   Z %3")
                        .arg(degN(ri.euler[0]), degN(ri.euler[1]), degN(ri.euler[2]));
            totalAxis = ri.angle == 0.0
                ? QString::fromUtf8("Tek eksende:   0.0°")
                : QString::fromUtf8("Tek eksende:   %1  eksen (%2, %3, %4)")
                      .arg(deg(ri.angle))
                      .arg(ri.axis[0], 0, 'f', 2).arg(ri.axis[1], 0, 'f', 2).arg(ri.axis[2], 0, 'f', 2);
        }else{
            total = QString::fromUtf8("Toplam:        hesaplanamıyor");
            totalAxis = QString::fromUtf8("(scale/shear var, matris saf rotasyon değil)");
        }

        const QStringList lines = {
            QString::fromUtf8("Son rotasyon:  X %1   Y %2   Z %3")
                .arg(deg(lastRot[0]), deg(lastRot[1]), deg(lastRot[2])),
            total,
            totalAxis,
            state,
            QString::fromUtf8("Pivot: ") + pivot,
        };

        int boxW = 0;
        for(const QString &s : lines) boxW = std::max(boxW, fm.horizontalAdvance(s));
        QRectF box(10, 10, boxW + 20, lh * lines.size() + 12);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(20, 21, 24, 200));
        painter.drawRoundedRect(box, 6, 6);
        for(int i = 0; i < lines.size(); ++i){
            if(i == 3) painter.setPen(atStart ? QColor(115, 217, 102) : QColor(240, 170, 80));
            else       painter.setPen(QColor(225, 228, 234));
            painter.drawText(QRectF(box.left() + 10, box.top() + 6 + i * lh, boxW + 4, lh),
                             Qt::AlignLeft | Qt::AlignVCenter, lines[i]);
        }
        painter.setBrush(Qt::NoBrush);
    }

    if(viewMode == 0){
        painter.setPen(QColor(120, 125, 135));
        QFont hint = painter.font();
        hint.setBold(false);
        hint.setPointSize(10);
        painter.setFont(hint);
        painter.drawText(QRectF(10, height() - 26, width() - 20, 20), Qt::AlignLeft | Qt::AlignVCenter,
                         QString::fromUtf8("Sürükle: döndür  ·  Tekerlek: yakınlaştır  ·  Çift tık: kamerayı sıfırla"));
    }
}

void MyPanelOpenGL::resetCamera()
{
    camYaw = kDefaultYaw;
    camPitch = kDefaultPitch;
    camDistance = kDefaultDistance;
    redraw();
}

void MyPanelOpenGL::mousePressEvent(QMouseEvent *e)
{
    if(viewMode == 0 && e->button() == Qt::LeftButton){
        dragging = true;
        lastMousePos = e->position().toPoint();
        setCursor(Qt::ClosedHandCursor);
    }
}

void MyPanelOpenGL::mouseMoveEvent(QMouseEvent *e)
{
    if(!dragging) return;
    QPoint pos = e->position().toPoint();
    QPoint delta = pos - lastMousePos;
    lastMousePos = pos;
    camYaw += delta.x() * 0.4f;
    camPitch = std::clamp(camPitch + delta.y() * 0.4f, -89.0f, 89.0f);
    redraw();
}

void MyPanelOpenGL::mouseReleaseEvent(QMouseEvent *e)
{
    if(e->button() == Qt::LeftButton && dragging){
        dragging = false;
        setCursor(viewMode == 0 ? Qt::OpenHandCursor : Qt::ArrowCursor);
    }
}

void MyPanelOpenGL::mouseDoubleClickEvent(QMouseEvent *e)
{
    if(e->button() == Qt::LeftButton) resetCamera();
}

void MyPanelOpenGL::wheelEvent(QWheelEvent *e)
{
    float steps = e->angleDelta().y() / 120.0f;
    // 3D görünümde kamera küpün merkezine kadar yaklaşabilir (küp ±0.25, köşesi ~0.43 uzakta);
    // düzlem görünümlerinde mesafe yalnızca yakınlaştırma ölçeği olduğu için eski sınır kalır
    const float minDist = (viewMode == 0) ? 0.01f : 1.0f;
    camDistance = std::clamp(camDistance * std::pow(0.88f, steps), minDist, 15.0f);
    redraw();
    e->accept();
}

QMatrix4x4 MyPanelOpenGL::modelMatrix() const
{
    return toQMatrix(mMatrix);
}

void MyPanelOpenGL::notifyMatrixChanged()
{
    redraw();
    emit modelMatrixChanged(modelMatrix());
}

void MyPanelOpenGL::toggleWireframe(){
    wireframeState = !wireframeState;
    update();
}

void MyPanelOpenGL::setShadingMode(int mode){
    shadingMode = mode;
    update();
}

void MyPanelOpenGL::toggleProjection(){
    // Projeksiyon artık her karede buildMatrices() içinde kuruluyor; model matrisi değişmiyor
    projectionState = !projectionState;
    redraw();
}


void MyPanelOpenGL::translateCube(double x, double y, double z){
   MatrixMath::translate(&tranMatrix,(GLfloat)x,(GLfloat)y,(GLfloat)z);
   MatrixMath::matrixMult4x4(&mMatrix, &tranMatrix, &mMatrix);
    notifyMatrixChanged();
}

void MyPanelOpenGL::rotateCube(double xRot, double yRot, double zRot, double xPos, double yPos, double zPos, bool arbitrary){
    hasRotation = true;
    lastRot[0] = xRot; lastRot[1] = yRot; lastRot[2] = zRot;
    lastRotArbitrary = arbitrary;
    lastRotPivot[0] = xPos; lastRotPivot[1] = yPos; lastRotPivot[2] = zPos;

    if(arbitrary){
        MatrixMath::translate(&tranMatrix, -xPos,-yPos, -zPos);
        MatrixMath::rotateX(&rotXMatrix,xRot);
        MatrixMath::rotateY(&rotYMatrix,yRot);
        MatrixMath::rotateZ(&rotZMatrix,zRot);
        MatrixMath::matrixMult4x4(&tempMatrix,&rotZMatrix,&tranMatrix);
        MatrixMath::matrixMult4x4(&tempMatrix,&rotYMatrix,&tempMatrix);
        MatrixMath::matrixMult4x4(&tempMatrix,&rotXMatrix,&tempMatrix);
        MatrixMath::translate(&tranMatrix, xPos, yPos, zPos);
        MatrixMath::matrixMult4x4(&tempMatrix,&tranMatrix,&tempMatrix);
        MatrixMath::matrixMult4x4(&mMatrix, &tempMatrix, &mMatrix);
    }else{
        MatrixMath::translate(&tranMatrix, -mMatrix[3][0],-mMatrix[3][1], -mMatrix[3][2]);
        MatrixMath::rotateX(&rotXMatrix,xRot);
        MatrixMath::rotateY(&rotYMatrix,yRot);
        MatrixMath::rotateZ(&rotZMatrix,zRot);
        MatrixMath::matrixMult4x4(&tempMatrix,&rotZMatrix,&tranMatrix);
        MatrixMath::matrixMult4x4(&tempMatrix,&rotYMatrix,&tempMatrix);
        MatrixMath::matrixMult4x4(&tempMatrix,&rotXMatrix,&tempMatrix);
        MatrixMath::translate(&tranMatrix,mMatrix[3][0],mMatrix[3][1], mMatrix[3][2]);
        MatrixMath::matrixMult4x4(&tempMatrix,&tranMatrix,&tempMatrix);
        MatrixMath::matrixMult4x4(&mMatrix, &tempMatrix, &mMatrix);
    }


    notifyMatrixChanged();
}

void MyPanelOpenGL::scaleCube(double x, double y, double z){
    MatrixMath::scale(&scaleMatrix,(GLfloat)x,(GLfloat)y,(GLfloat)z);
    MatrixMath::matrixMult4x4(&mMatrix,&scaleMatrix, &mMatrix);
    notifyMatrixChanged();
}

void MyPanelOpenGL::mirrorCube(bool xMirror, bool yMirror, bool zMirror){
    if(xMirror){
        MatrixMath::rotateX(&rotXMatrix,180);
        MatrixMath::matrixMult4x4(&mMatrix, &rotXMatrix, &mMatrix);
    }else if(yMirror){
        MatrixMath::rotateY(&rotYMatrix,180);
        MatrixMath::matrixMult4x4(&mMatrix, &rotYMatrix, &mMatrix);
    }else if(zMirror){
        MatrixMath::rotateZ(&rotZMatrix,180);
        MatrixMath::matrixMult4x4(&mMatrix, &rotZMatrix, &mMatrix);
    }
    notifyMatrixChanged();
}

void MyPanelOpenGL::shearCube(bool xShear ,bool yShear,bool zShear){
    if(xShear){
        mMatrix[0][1] += 0.25;
        mMatrix[0][2] += 0.25;
        mMatrix[1][0] += 0;
        mMatrix[1][2] += 0;
        mMatrix[2][0] += 0;
        mMatrix[2][1] += 0;
    }else if(yShear){
        mMatrix[0][1] += 0;
        mMatrix[0][2] += 0;
        mMatrix[1][0] += 0.25;
        mMatrix[1][2] += 0.25;
        mMatrix[2][0] += 0;
        mMatrix[2][1] += 0;
    }else if(zShear){
        mMatrix[0][1] += 0;
        mMatrix[0][2] += 0;
        mMatrix[1][0] += 0;
        mMatrix[1][2] += 0;
        mMatrix[2][0] += 0.25;
        mMatrix[2][1] += 0.25;
    }
    notifyMatrixChanged();
}

void MyPanelOpenGL::restartCube(){
    MatrixMath::makeIdentity(&mMatrix);
    hasRotation = false;
    for(int i = 0; i < 3; ++i) lastRot[i] = 0;
    notifyMatrixChanged();
}


void MyPanelOpenGL::setViewMode(int mode){
    viewMode = mode;
    dragging = false;
    if(viewMode != 0) camDistance = std::max(camDistance, 1.0f);  // küp içinden düzlem görünümüne geçiş
    setCursor(viewMode == 0 ? Qt::OpenHandCursor : Qt::ArrowCursor);
    redraw();
}
