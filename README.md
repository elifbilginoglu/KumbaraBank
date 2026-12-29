# KumbaraBank — Banka Hesap Simülatörü

Karadeniz Teknik Üniversitesi — Yazılım Geliştirme I (BILB2001) Dönem Projesi (**Proje 3: KumbaraBank**, 2026–2027 Güz).

Saf **C++20** ve **CMake 3.20+** ile geliştirilen; vadesiz, vadeli ve kredi kartı hesaplarını, ortak hesap paylaşımını, işlem günlüğünü, havale mekanizmasını ve ay sonu simülasyonunu içeren konsol uygulaması.

## Gereksinimler

- C++20 uyumlu derleyici (`g++` 11+, `clang++` 14+ veya Visual Studio 2022)
- CMake 3.20+
- Git

## Derleme ve Çalıştırma

### Standart Derleme (Linux / macOS / Windows)

```bash
cmake -S . -B build
cmake --build build
```

Çalıştırma:

- **Linux / macOS:** `./build/uygulama`
- **Windows (PowerShell):** `.\build\uygulama.exe`

### Testler (CTest)

```bash
ctest --test-dir build --output-on-failure
```

### Sanitizer (ASan / UBSan) Derlemesi

`g++` veya `clang++` ile (Windows'ta WSL veya MSYS2 / uyumlu toolchain):

```bash
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
./build-asan/testler
```

> Not: `assert` tabanlı testleri `Release` kipinde değil, varsayılan veya `Debug` kipinde derleyin.

## Proje Yapısı

```text
kumbarabank/
├── CMakeLists.txt
├── README.md
├── include/          # .hpp başlık dosyaları ve şablonlar (ad uzayı: banka)
├── src/              # .cpp kaynak dosyaları ve main.cpp
├── tests/            # testler.cpp (ctest hedefleri)
└── docs/             # rapor.pdf, UML diyagramı ve yz-kayit.md
```

## Yol Haritası (Bölüm 3.5)

- [x] Adım 1: `Para` ve `Tarih` değer tipleri (`Para::yuzde`)
- [x] Adım 2: Soyut ve kopyalanamaz `Hesap` taban sınıfı
- [x] Adım 3: `VadesizHesap`, `VadeliHesap`, `KrediKartiHesabi`
- [x] Adım 4: `Musteri` ve `std::shared_ptr` ile ortak hesap paylaşımı
- [x] Adım 5: Kendi şablon yapılarımız: `Kuyruk<T>` ve `SinirliGunluk<T>`
- [x] Adım 6: `Banka::havale` (ya hep ya hiç)
- [x] Adım 7: Simülasyon takvimi, ay sonu işlemi, örnek veri ve menü

## Hedeflenen Ek Puan Maddeleri (E1–E6)

- [x] **E1 (+3)** `[hash tablosu]` Kendi `HashTablosu<K, V>` şablonu ile hesap numarasına göre O(1) erişim
- [x] **E2 (+4)** `[istisnalar]` `BankaHatasi` tabanından `YetersizBakiye`, `HesapBulunamadi`, `VadeDolmadi` ile güçlü garanti
- [x] **E3 (+3)** `[öbek]` Kendi `Obek<T>` şablonu ile tüm hesaplardaki en büyük 10 işlem
- [x] **E4 (+2)** `[ikili arama ağacı]` Kendi `IkiliAramaAgaci<T>` şablonu ile ada göre alfabetik müşteri dizini
- [x] **E5 (+3)** `[generic algoritmalar]` Kendi `filtrele`, `topla`, `sirala` şablonları ile raporlar
- [x] **E6 (+3)** `[dosya akışları]` Tür etiketiyle kaydetme/yükleme; ortak hesabın tek kez yazılıp yüklemede hesap numarasıyla `std::shared_ptr` olarak bağlanması

## Ekip Üyeleri

- Elif Bilginoglu (`@elifbilginoglu`)
- Zühal Pelin İldeniz (`@plnldnz`)
- Irmak Çetinöz (`@irmakcetinozz`)

## Belgeler ve Demo

- Yapay Zekâ Kullanım Kaydı: [docs/yz-kayit.md](docs/yz-kayit.md)
- Proje Raporu (5 sayfa): [docs/rapor.pdf](docs/rapor.pdf)
- UML Sınıf Diyagramı: [docs/sinif-diyagrami.png](docs/sinif-diyagrami.png) · Mermaid kaynağı: [docs/sinif-diyagrami.mmd](docs/sinif-diyagrami.mmd)
- Demo Videosu: *(3–5 dk video çekildikten sonra bağlantı eklenecek)*
