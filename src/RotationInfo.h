#ifndef ROTATION_INFO_H
#define ROTATION_INFO_H

#include <qopengl.h>
#include <cmath>
#include <algorithm>

// Model matrisinden küpün toplam rotasyonunu çıkarır (kullanıcı koordinatında, derece).
//
// Notlar:
//  - mMatrix sütun-öncelikli saklanır: m[sütun][satır].
//  - MatrixMath::translate z'yi ters çevirdiği için kullanıcının +z'si GL'de -z'dir.
//    Kullanıcı uzayındaki matris: R_u = S * R_gl * S,  S = diag(1, 1, -1).
//  - rotateCube açıları Z, sonra Y, sonra X sırasıyla uygular: R = Rx(a) * Ry(b) * Rz(c).
//    Buradan çıkan (a, b, c), Reset'ten sonra tek bir Rotate ile girildiğinde aynı
//    yönelimi verir.
struct RotationInfo {
    bool pureRotation;   // false: scale / shear gibi rotasyon dışı bir dönüşüm de var
    double euler[3];     // X, Y, Z (derece) — R = Rx * Ry * Rz
    double angle;        // tek bir eksen etrafında toplam dönme açısı (0..180 derece)
    double axis[3];      // o eksen (birim vektör); angle ≈ 0 ise anlamsız
};

inline RotationInfo computeRotationInfo(const GLfloat (&m)[4][4])
{
    const double s[3] = {1, 1, -1};
    double R[3][3];
    for(int r = 0; r < 3; ++r)
        for(int c = 0; c < 3; ++c)
            R[r][c] = s[r] * s[c] * m[c][r];

    RotationInfo info{};

    // Saf rotasyon mu? Sütunlar birim ve dik olmalı, determinant +1.
    double maxErr = 0;
    for(int i = 0; i < 3; ++i)
        for(int j = 0; j < 3; ++j){
            double dot = 0;
            for(int k = 0; k < 3; ++k) dot += R[k][i] * R[k][j];
            maxErr = std::max(maxErr, std::fabs(dot - (i == j ? 1.0 : 0.0)));
        }
    double det = R[0][0]*(R[1][1]*R[2][2] - R[1][2]*R[2][1])
               - R[0][1]*(R[1][0]*R[2][2] - R[1][2]*R[2][0])
               + R[0][2]*(R[1][0]*R[2][1] - R[1][1]*R[2][0]);
    info.pureRotation = (maxErr < 1e-3) && (det > 0);

    const double toDeg = 180.0 / M_PI;
    auto clean = [](double v){ return std::fabs(v) < 0.05 ? 0.0 : v; };  // "-0.0" görünmesin

    // Euler: R = Rx(a) Ry(b) Rz(c)
    //   R[0][2] = sin b,  R[1][2] = -sin a cos b,  R[2][2] = cos a cos b
    //   R[0][1] = -cos b sin c,  R[0][0] = cos b cos c
    double sb = std::clamp(R[0][2], -1.0, 1.0);
    double a, b = std::asin(sb), c;
    if(std::fabs(sb) < 0.99999){
        a = std::atan2(-R[1][2], R[2][2]);
        c = std::atan2(-R[0][1], R[0][0]);
    }else{
        // Gimbal kilidi (Y = ±90): X ve Z aynı eksene düşer, Z'yi 0 kabul et
        a = std::atan2(R[2][1], R[1][1]);
        c = 0;
    }
    info.euler[0] = clean(a * toDeg);
    info.euler[1] = clean(b * toDeg);
    info.euler[2] = clean(c * toDeg);

    // Eksen-açı: tek bir eksen etrafında ne kadar dönmüş
    double tr = R[0][0] + R[1][1] + R[2][2];
    double th = std::acos(std::clamp((tr - 1.0) / 2.0, -1.0, 1.0));
    info.angle = clean(th * toDeg);
    double ax[3] = {R[2][1] - R[1][2], R[0][2] - R[2][0], R[1][0] - R[0][1]};
    if(std::sin(th) < 1e-3 && th > 1.0){
        // ~180°: eksen köşegenden bulunur, işaret en büyük bileşene göre düzeltilir
        int k = 0;
        for(int i = 1; i < 3; ++i) if(R[i][i] > R[k][k]) k = i;
        ax[k] = std::sqrt(std::max(0.0, (R[k][k] + 1.0) / 2.0));
        for(int i = 0; i < 3; ++i)
            if(i != k) ax[i] = (R[i][k] + R[k][i]) / (4.0 * ax[k]);
    }
    double len = std::sqrt(ax[0]*ax[0] + ax[1]*ax[1] + ax[2]*ax[2]);
    for(int i = 0; i < 3; ++i){
        double v = len > 1e-9 ? ax[i] / len : 0.0;
        info.axis[i] = std::fabs(v) < 5e-4 ? 0.0 : v;
    }
    return info;
}

#endif
