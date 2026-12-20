#ifndef MYPANELOPENGL_H
#define MYPANELOPENGL_H

#include <QOpenGLWidget>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>
#include <QMatrix4x4>
#include <QPoint>
#include <vector>

class QPainter;

class MyPanelOpenGL : public QOpenGLWidget
{
    Q_OBJECT

public:
    explicit MyPanelOpenGL(QWidget *parent = 0);
    ~MyPanelOpenGL();

    // 0 = serbest 3D, 1 = XY (önden), 2 = YZ (yandan), 3 = XZ (üstten)
    void setViewMode(int mode);

    // Küpün güncel model matrisi (matematiksel satır/sütun düzeninde)
    QMatrix4x4 modelMatrix() const;

    // Eksen etiketlerini ve ipucunu çizer (AxisOverlay tarafından çağrılır)
    void paintOverlay(QPainter &painter);

signals:
    void modelMatrixChanged(const QMatrix4x4 &m);

protected:
    void initializeGL() override;
    void resizeGL(int ,int) override;
    void paintGL() override;

    // Fareyle kamera kontrolü (yalnızca 3D görünümde)
    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    void mouseDoubleClickEvent(QMouseEvent *e) override;
    void wheelEvent(QWheelEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;

private:
    struct LineSet {
        std::vector<GLfloat> positions;  // xyz
        std::vector<GLfloat> colors;     // rgba
        void add(float x1, float y1, float z1, float x2, float y2, float z2,
                 float r, float g, float b);
        int vertexCount() const { return (int)positions.size() / 3; }
    };

    void buildGrids();
    void buildMatrices(QMatrix4x4 &proj, QMatrix4x4 &view) const;
    void drawLines(const LineSet &lines);
    void redraw();
    void resetCamera();
    void notifyMatrixChanged();
    void buildLightMarker();
    QVector3D lightWorldPos() const;

    GLfloat tranMatrix[4][4];
    GLfloat scaleMatrix[4][4];
    GLfloat rotXMatrix[4][4];
    GLfloat rotYMatrix[4][4];
    GLfloat rotZMatrix[4][4];
    GLfloat tempMatrix[4][4];
    GLfloat mMatrix[4][4];
    GLfloat projtoOrthRatio;
    QOpenGLShaderProgram shaderProgram;
    QOpenGLBuffer cubeBuffer;
    bool wireframeState, projectionState;
    int numCubeVertices, viewWidth, viewHeight;
    int viewMode;
    int shadingMode;  // 0 = yok, 1 = Gouraud, 2 = Phong
    float lightUser[3];  // ışık konumu, kullanıcı koordinatlarında
    LineSet lightMarker;
    float lightIntensity;    // I, kandela (cd)
    float attenuation;       // k: att = 1 / (1 + k·d²)
    float specularStrength;  // ks: ışığın yüzeyden ne kadar yansıyacağı (0..1)

    // Kamera yörüngesi (derece) ve uzaklığı
    float camYaw, camPitch, camDistance;
    QPoint lastMousePos;
    bool dragging;

    // Izgaralar: 0 = XZ (zemin), 1 = XY, 2 = YZ
    LineSet grids[3];
    LineSet axes;

    QWidget *overlay = nullptr;

    // Rotasyon göstergesi: son uygulanan rotasyon (derece) ve matristen okunan durum
    bool hasRotation = false;
    double lastRot[3] = {0, 0, 0};
    bool lastRotArbitrary = false;
    double lastRotPivot[3] = {0, 0, 0};

public slots:
    void restartCube();
    void toggleWireframe();
    void toggleProjection();
    void setShadingMode(int mode);  // 0 = yok, 1 = Gouraud, 2 = Phong
    void setLightPosition(double x, double y, double z);  // kullanıcı koordinatları
    void setSpecular(double ks);  // 0..1
    void setAttenuation(double k);  // 0 = kapalı
    void setLightIntensity(double cd);  // kandela
    void translateCube(double, double, double);
    void rotateCube(double, double, double, double, double, double, bool);
    void scaleCube(double, double, double);
    void mirrorCube(bool,bool,bool);
    void shearCube(bool,bool,bool);
};

#endif // MYPANELOPENGL_H
