#include "openglapp.h"
#include "mypanelopengl.h"
#include <QApplication>
#include <QStyleFactory>
#include <QPalette>
#include <QFile>

static void applyDarkTheme(QApplication &app)
{
    // Fusion, platformdan bağımsız tutarlı bir görünüm sağlar ve paleti tam olarak uygular
    app.setStyle(QStyleFactory::create("Fusion"));

    QPalette p;
    p.setColor(QPalette::Window,          QColor(30, 31, 34));
    p.setColor(QPalette::WindowText,      QColor(230, 230, 230));
    p.setColor(QPalette::Base,            QColor(22, 23, 26));
    p.setColor(QPalette::AlternateBase,   QColor(43, 45, 49));
    p.setColor(QPalette::ToolTipBase,     QColor(43, 45, 49));
    p.setColor(QPalette::ToolTipText,     QColor(230, 230, 230));
    p.setColor(QPalette::Text,            QColor(230, 230, 230));
    p.setColor(QPalette::Button,          QColor(58, 61, 67));
    p.setColor(QPalette::ButtonText,      QColor(230, 230, 230));
    p.setColor(QPalette::BrightText,      Qt::red);
    p.setColor(QPalette::Highlight,       QColor(61, 111, 182));
    p.setColor(QPalette::HighlightedText, Qt::white);
    p.setColor(QPalette::Disabled, QPalette::Text,       QColor(107, 111, 118));
    p.setColor(QPalette::Disabled, QPalette::WindowText, QColor(107, 111, 118));
    p.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(107, 111, 118));
    app.setPalette(p);

    QFile qss(":/style.qss");
    if (qss.open(QFile::ReadOnly | QFile::Text))
        app.setStyleSheet(QString::fromUtf8(qss.readAll()));
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    applyDarkTheme(a);

    OpenGLApp w;
    w.setWindowTitle("Ufuk's CAD");
    w.show();

    return a.exec();
}
