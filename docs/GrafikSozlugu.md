# Grafik Programlama Sözlüğü (Motorumuza Göre)

> Kafan karıştıkça buraya dön. Restoran benzetmesiyle: CPU hazırlık yapar, GPU çizer.

## Büyük Resim

```
.obj dosyası → ObjLoader okur → Mesh GPU'ya yükler (VBO/EBO/VAO)
                                        ↓ her frame
                            Shader aktif → Draw() → ekranda üçgenler
```

## Temel Terimler

| Terim | Ne? | Restoran benzetmesi |
|---|---|---|
| **Vertex** | Uzayda bir köşe noktası (x,y,z). GPU her şeyi üçgenlerden çizer; vertex üçgenin köşesi | Malzemenin kendisi |
| **Mesh** | Bir şeklin tüm vertexleri (bizim `Mesh` sınıfı) | Bir yemeğin tarifi + malzemeleri |
| **VBO** (Vertex Buffer Object) | Vertexlerin GPU belleğine kopyalanmış hali. Bir kere yüklenir, orada kalır | Deponun rafına dizilmiş malzeme |
| **EBO** (Element Buffer Object) | "Hangi vertexlerden üçgen kur" index listesi. Vertex tekrarını önler | "3. + 5. + 7. malzemeyi birleştir" fişi |
| **VAO** (Vertex Array Object) | VBO'nun nasıl okunacağının kayıtlı ayarı ("her 3 float bir nokta"). Bind edince tüm ayar geri gelir | Rafın etiket düzeni |
| **Shader** | GPU'da çalışan mini program (GLSL dilinde) | Aşçının ta kendisi |

## Shader Türleri (bizde iki tane var)

- **Vertex shader** (`assets/shaders/basic.vert`) — her köşeyi alır, "ekranda nereye
  düşer" hesaplar: `projection * view * model * pozisyon`. *Aşçının şekillendirmesi.*
- **Fragment shader** (`assets/shaders/basic.frag`) — üçgenin kapladığı her piksel
  için "ne renk olacak" der. *Tabağın süslenmesi.*

## Önemli Kavramlar

- **Rasterization**: GPU'nun donanımsal süper gücü — "3 nokta ver, arasını pikselle
  doldurayım". GPU'nun üçgenden başka şey çizememesinin sebebi.
- **Üçgen neden?** 3 nokta her zaman aynı düzlemde, içi her zaman net tanımlı,
  "piksel içinde mi" testi çok ucuz. Küre bile binlerce minik üçgendir.
- **VAO/VBO/EBO üyeleri sadece sayı (ID/handle)**. Asıl kaynak GPU'da yaşar.
  Bu yüzden `Mesh` kopyalanamaz (`= delete`) — kopyalansa iki nesne aynı GPU
  kaynağını sahiplenir, biri silince diğerininki de gider (otel kartı fotokopisi).
- **Uniform**: CPU'dan shader'a her frame gönderilen değişken (`model`, `view`,
  `projection`, `objectColor`). Vertex verisi köşe başına, uniform çizim başına.
- **OBJ formatı**: satır bazlı metin. `v x y z` = vertex, `f 1/2/3 ...` = üçgen
  (index'ler 1'den başlar, biz -1 yaparız!), `vn` = normal, `vt` = UV (şimdilik atlıyoruz).

## Sınıflarımızın Rolleri

| Sınıf | Görev |
|---|---|
| `Mesh` | VAO+VBO+EBO kurar, `Draw()` çağırır. **GPU'yla konuşan tek yer** |
| `MeshManager` | Depo görevlisi — aynı mesh'i iki kere yüklememek için cache (singleton) |
| `ObjLoader` | .obj dosyasını float+index listesine çevirir. GPU'dan habersiz |
| `Shader` | Aşçıyı işe alır (derler), göreve çağırır (`use()`) |
| `Camera` | "Sahneye nereden bakıyoruz" matrisi (view/projection) |
| `Application` | Orkestra şefi — init, ana döngü, çizim sırası |

## Sırada Ne Var? (Işıklandırma Planı)

1. ~~Shader'ları dosyaya taşı~~ ✅
2. Vertex formatı 6 float: pozisyon (x,y,z) + **normal** (nx,ny,nz — yüzeyin baktığı yön)
3. Shader'da ışık: `ambient + diffuse`. Diffuse = `dot(normal, ışıkYönü)` —
   "yüzey ışığa ne kadar dik bakıyorsa o kadar parlak"
4. ObjLoader'a `vn` desteği + index deduplication (en zor kısım)
