# Ufuk's CAD

Bilgisayar Grafikleri dersi için geliştirilmiş, Qt 6 ve OpenGL ile yazılmış etkileşimli bir 3B küp uygulaması.
Küpe geometrik dönüşümler uygulanabilir; aydınlatma, shading ve doku ayarları arayüzden canlı olarak değiştirilebilir.

![Ufuk's CAD arayüzü](img/arayuz.png)

> Bu proje, Jesse Wayde Brandão'nun [Cube-Program](https://github.com/Jessewb786/Cube-Program) projesi (MIT lisansı) üzerine geliştirilmiştir.

## Orijinal projeden gelenler ve eklenenler

**Orijinal projede olanlar:** öteleme, ölçekleme, döndürme (isteğe bağlı bir nokta etrafında da), aynalama ve shear dönüşümleri; wireframe/solid ve perspective/orthographic geçişi.

**Bu projede eklenenler:**

- Koyu temalı, yenilenmiş arayüz
- 3D, XY, YZ ve XZ görünümleri; fareyle kamera kontrolü
- Güncel 4×4 model matrisini gösteren panel
- Gouraud ve Phong shading
- Konumu, şiddeti, zayıflaması ve specular katsayısı ayarlanabilen ışık kaynağı
- Texture mapping (ayrıntılar [aşağıda](#texture-mapping))

## Derleme ve çalıştırma

Qt 6 ve C++17 destekli bir derleyici gerekir. Proje macOS'ta Qt 6.8.3 ile geliştirilmiştir.

**Qt Creator ile:** `src/openGLApp.pro` dosyasını açıp çalıştırın.

**Terminalden (macOS):** `qmake` PATH'te değilse tam yolunu yazın (ör. `~/Qt/6.8.3/macos/bin/qmake`).

```sh
git clone https://github.com/dzgnufuk/cad-odevim.git
cd cad-odevim
mkdir -p build && cd build
qmake ../src/openGLApp.pro
make
open UfuksCAD.app
```

## Kamera kontrolü

| İşlem | Kontrol |
|---|---|
| Kamerayı döndürme (yalnızca 3D görünümde) | Sol tuşla sürükleme |
| Yakınlaştırma / uzaklaştırma | Fare tekerleği |
| Kamerayı sıfırlama | Çift tıklama |

## Shading ve ışık

**Shading** seçenekleri:

| Mod | Işık nerede hesaplanır |
|---|---|
| Yok | Aydınlatma yok, düz renkler |
| Gouraud | Köşelerde (`vertexShader.vsh`); sonuç yüzey boyunca interpole edilir |
| Phong | Her pikselde (`fragmentShader.fsh`); normal interpole edilir |

İki modda da aynı aydınlatma modeli kullanılır: ambient + diffuse + specular (`computeLight()`).

**Light** grubundaki ayarlar:

| Ayar | Anlamı |
|---|---|
| position | Işık kaynağının konumu (x, y, z) |
| intensity | Işık şiddeti `I`, 0–10 cd |
| attenuation | Mesafeyle zayıflama katsayısı `k`: `1 / (1 + k·d²)`; 0 ise zayıflama yok |
| specular | Yansıma katsayısı `ks`; 0 mat, 1 tam parlak |

## Texture Mapping

![Checker dokusu uygulanmış küp ve Texture paneli](img/texture.png)

Computer Graphics dersi Texture Mapping raporundaki tekniklerin bu projeye uygulanışı.
Arayüzde sol paneldeki **Texture** grubundan kullanılır; grubun başlığındaki kutu dokuyu açar/kapatır.

| Özellik | Rapor | Nerede | Nasıl denenir |
|---|---|---|---|
| Texture yükleme | Bölüm 3 | `MyPanelOpenGL::uploadTexture()`, `makeCheckerImage()`, `setTextureImage()` | Varsayılan doku program içinde üretilen 8×8 checker'dır (sol üst kare kırmızı, yönelim görünsün diye). **Resim Yükle…** ile diskten resim seçilir: `QImage` → dikey çevirme → `QOpenGLTexture`. |
| Per-vertex UV | Bölüm 3.1 | `texCoords[]` (mypanelopengl.cpp), `vertexUV` attribute | **mapping: Per-vertex UV** — küpün her yüzüne [0,1] UV verilir. |
| Planar / Spherical / Cylindrical | Bölüm 3.1–3.2 | `textureCoord()` (fragmentShader.fsh) | **mapping** listesinden seçilir. UV, nesne uzayındaki konumdan hesaplanır; küp döndürülünce doku da döner. Spherical/cylindrical'da `atan` sıçramasından kaynaklanan dikiş (seam) çizgisi görülebilir. |
| Wrapping | Bölüm 3.2 | `applySamplerSettings()` | **wrap**: Repeat / Clamp to Edge / Mirrored Repeat. Farkı görmek için **tiling**'i 1'den büyük yapın (Clamp'te kenar pikselleri uzar). |
| UV ölçeği (tiling) | Bölüm 3.2 | `uvScale` uniform | **tiling** kaydırıcısı 1x–8x. |
| Filtering | Bölüm 4 | `applySamplerSettings()` | **filter**: Nearest, Bilinear, Trilinear (mipmap'ler doku yüklenince `QOpenGLTexture::GenerateMipMaps` ile üretilir), Anisotropic (`GL_EXT_texture_filter_anisotropic` varsa; yoksa seçenek devre dışı). |
| Zemin düzlemi | Bölüm 4 | `groundVertices[]`, `drawGround()` | **Zemin düzlemi** kutusu: 40×40 birimlik, dokusu 20 kez tekrar eden düzlem. Ufka doğru Nearest'te moiré/titreşim, Trilinear'da bulanıklık, Anisotropic'te keskin görüntü. |
| Doku + aydınlatma | Bölüm 5 | `computeLight()` (her iki shader) | Shading **Gouraud / Phong** seçilince doku rengi ışıkla çarpılır (modulate). Gouraud'da ışık köşede, doku pikselde hesaplanır. |

Shader'lar GLSL 1.20, OpenGL 2.1 (macOS legacy context) ile uyumludur.

## Lisans

MIT lisansı. Orijinal projenin telif hakkı Jesse Wayde Brandão'ya aittir; ayrıntılar için [LICENSE](LICENSE) dosyasına bakın.
