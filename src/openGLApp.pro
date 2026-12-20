#-------------------------------------------------
#
# Project created by QtCreator 2013-12-04T22:12:04
#
#-------------------------------------------------

QT       += core gui opengl

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
greaterThan(QT_MAJOR_VERSION, 5): QT += openglwidgets

TARGET = UfuksCAD
TEMPLATE = app


SOURCES += main.cpp\
        openglapp.cpp \
    mypanelopengl.cpp \
    MatrixMath.cpp

HEADERS  += openglapp.h \
    mypanelopengl.h \
    MatrixMath.h \
    RotationInfo.h \

FORMS    += openglapp.ui

OTHER_FILES += \
    vertexShader.vsh \
    fragmentShader.fsh \
    style.qss

RESOURCES += resources.qrc

