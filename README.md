# Cube-Program
Project Developed for my Computer Graphics Course

You can compile this code using Qt Creator

![Screenshot](https://raw.githubusercontent.com/Jessewb786/Cube-Program/master/img/screenshot.PNG)

## Texture Mapping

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
