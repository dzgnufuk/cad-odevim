#version 120

uniform int shadingMode;   // 0 = yok, 1 = Gouraud, 2 = Phong
uniform vec3 lightPos;     // göz uzayında ışık konumu
uniform float lightIntensity;    // ışık şiddeti I, kandela (cd); 1 cd = referans parlaklık
uniform float attenuation;       // mesafeyle zayıflama katsayısı k: att = 1 / (1 + k·d²), 0 = kapalı
uniform float specularStrength;  // yansıma (specular) katsayısı ks, 0 = mat, 1 = tam parlak

// ---- TEXTURE ----
uniform sampler2D tex;     // bağlı doku (texture unit 0)
uniform int useTexture;    // 1 = yüzey rengi dokudan okunur, 0 = vertex rengi kullanılır
uniform int mappingMode;   // 0 = per-vertex UV, 1 = planar, 2 = spherical, 3 = cylindrical
uniform float uvScale;     // tiling: UV bu sayıyla çarpılır (Repeat'te doku o kadar tekrar eder)

varying vec4 color;
varying vec3 eyeNormal;
varying vec3 eyePos;
varying vec2 gouraudLight;
varying vec2 uv;
varying vec3 objPos;

const float PI = 3.14159265;

// vertexShader.vsh içindekiyle aynı Phong aydınlatma modeli
vec2 computeLight(vec3 N, vec3 P)
{
    vec3 V = normalize(-P);
    if(dot(N, V) < 0.0) N = -N;
    vec3 toLight = lightPos - P;
    vec3 L = normalize(toLight);
    vec3 R = reflect(-L, N);

    float ambient  = 0.18;
    float diffuse  = max(dot(N, L), 0.0);
    float specular = (diffuse > 0.0) ? pow(max(dot(R, V), 0.0), 32.0) : 0.0;

    float d2  = dot(toLight, toLight);
    float att = lightIntensity / (1.0 + attenuation * d2);

    return vec2(ambient + 0.75 * diffuse * att, specularStrength * specular * att);
}

// TEXTURE: doku koordinatı fonksiyonları. 3B noktadan (nesne uzayı) 2B (u, v) üretir.
// Nesne uzayı kullanıldığı için küp döndürülünce/ölçeklenince doku da onunla birlikte hareket eder.
// Küp nesne uzayında -0.25..0.25 aralığında: "/ 0.5 + 0.5" bu aralığı 0..1'e taşır.
vec2 textureCoord()
{
    vec2 st;
    if(mappingMode == 1){
        // Planar: XY düzlemine dik izdüşüm, z atılır.
        // Ön/arka yüzde doku düzgün; yan yüzlerde tek piksel sütunu uzar (planar'ın bilinen kusuru).
        st = objPos.xy / 0.5 + 0.5;
    }else if(mappingMode == 2){
        // Spherical: noktanın merkeze göre yönü -> boylam (u) ve enlem (v)
        vec3 d = normalize(objPos);
        st = vec2(0.5 + atan(d.z, d.x) / (2.0 * PI),
                  0.5 + asin(d.y) / PI);
    }else if(mappingMode == 3){
        // Cylindrical: Y ekseni etrafında açı (u), yükseklik (v)
        st = vec2(0.5 + atan(objPos.z, objPos.x) / (2.0 * PI),
                  objPos.y / 0.5 + 0.5);
    }else{
        // Per-vertex: köşelerde verilen UV'ler üçgen boyunca interpole edildi
        st = uv;
    }
    // Not: spherical/cylindrical'da atan() -x yönünde 1'den 0'a atlar (dikiş / seam).
    // Mipmap açıkken GPU bu sıçramayı çok büyük bir türev sanıp en küçük mip seviyesini seçer;
    // bu yüzden o hatta ince bir çizgi görünür.
    return st * uvScale;
}

void main(void){
    // Yüzey rengi: doku açıksa dokudan (texture lookup), değilse vertex renginden
    vec4 base = (useTexture == 1) ? texture2D(tex, textureCoord()) : color;

    if(shadingMode == 2){
        // Phong: ışık her pikselde; interpole edilen normal yeniden normalize edilir
        vec2 l = computeLight(normalize(eyeNormal), eyePos);
        gl_FragColor = vec4(base.rgb * l.x + vec3(l.y), base.a);
    }else{
        // Gouraud: köşelerde hesaplanıp interpole edilen çarpanlar (shadingMode 0'da (1, 0) = ışıksız)
        gl_FragColor = vec4(base.rgb * gouraudLight.x + vec3(gouraudLight.y), base.a);
    }
}
