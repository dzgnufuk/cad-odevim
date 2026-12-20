#version 120

uniform int shadingMode;   // 0 = yok, 1 = Gouraud, 2 = Phong
uniform vec3 lightPos;     // göz uzayında ışık konumu
uniform float lightIntensity;    // ışık şiddeti I, kandela (cd); 1 cd = referans parlaklık
uniform float attenuation;       // mesafeyle zayıflama katsayısı k: att = 1 / (1 + k·d²), 0 = kapalı
uniform float specularStrength;  // yansıma (specular) katsayısı ks, 0 = mat, 1 = tam parlak

varying vec4 color;
varying vec3 eyeNormal;
varying vec3 eyePos;

// vertexShader.vsh içindekiyle aynı Phong aydınlatma modeli
vec3 lighting(vec3 N, vec3 P, vec3 baseColor)
{
    vec3 V = normalize(-P);
    if(dot(N, V) < 0.0) N = -N;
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
    if(shadingMode == 2){
        // Interpole edilen normal birim uzunlukta değildir; yeniden normalize et
        gl_FragColor = vec4(lighting(normalize(eyeNormal), eyePos, color.rgb), color.a);
    }else{
        // Gouraud'da renk zaten vertex shader'da hesaplandı
        gl_FragColor = color;
    }
}
