#version 120

// shadingMode: 0 = aydınlatma yok (ızgara, eksenler, wireframe)
//              1 = Gouraud (ışık köşelerde hesaplanır, renk yüzey boyunca interpole edilir)
//              2 = Phong   (normal ve konum interpole edilir, ışık her pikselde hesaplanır)
uniform int shadingMode;

uniform mat4 pMatrix;
uniform mat4 mMatrix;
uniform mat4 vMatrix;
uniform mat3 nMatrix;      // (view * model) üst 3x3'ünün ters-transpozu
uniform vec3 lightPos;     // göz (kamera) uzayında ışık konumu
uniform float lightIntensity;    // ışık şiddeti I, kandela (cd); 1 cd = referans parlaklık
uniform float attenuation;       // mesafeyle zayıflama katsayısı k: att = 1 / (1 + k·d²), 0 = kapalı
uniform float specularStrength;  // yansıma (specular) katsayısı ks, 0 = mat, 1 = tam parlak

attribute vec4 vertex;
attribute vec4 vertexColor;
attribute vec3 vertexNormal;

varying vec4 color;
varying vec3 eyeNormal;    // Phong için
varying vec3 eyePos;       // Phong için

// Phong aydınlatma modeli: ambient + diffuse + specular
vec3 lighting(vec3 N, vec3 P, vec3 baseColor)
{
    vec3 V = normalize(-P);                 // göz uzayında kamera orijinde
    if(dot(N, V) < 0.0) N = -N;             // iç yüzler (kamera küpün içindeyken) de aydınlansın
    vec3 toLight = lightPos - P;
    vec3 L = normalize(toLight);
    vec3 R = reflect(-L, N);

    float ambient  = 0.18;
    float diffuse  = max(dot(N, L), 0.0);
    float specular = (diffuse > 0.0) ? pow(max(dot(R, V), 0.0), 32.0) : 0.0;

    // Işık uzaklaştıkça zayıflar (ters kare yasası); ambient ışık mesafeden etkilenmez
    float d2  = dot(toLight, toLight);
    // Doğrudan gelen ışık: I · cosθ / (1 + k·d²)  (k = 1 iken uzakta fizikteki E = I·cosθ / d² lux yasasına yaklaşır)
    float att = lightIntensity / (1.0 + attenuation * d2);

    return baseColor * (ambient + 0.75 * diffuse * att) + vec3(specularStrength) * specular * att;
}

void main(void){
    vec4 eye = vMatrix * mMatrix * vertex;
    gl_Position = pMatrix * eye;

    eyePos = eye.xyz;
    // Çizgilerde normal yok (0,0,0): normalize edilirse NaN olur, o yüzden yalnızca aydınlatmada kullan
    eyeNormal = (shadingMode == 0) ? vec3(0.0, 0.0, 1.0) : normalize(nMatrix * vertexNormal);

    if(shadingMode == 1){
        color = vec4(lighting(eyeNormal, eyePos, vertexColor.rgb), vertexColor.a);
    }else{
        color = vertexColor;
    }
}
