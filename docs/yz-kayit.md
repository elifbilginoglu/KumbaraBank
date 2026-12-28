# Yapay Zekâ Kullanım Kaydı (Bölüm 7.6)

Bu dosya, KTÜ BILB2001 Dönem Projesi raporu **"Kaynaklar ve YZ Kullanımı"** bölümü için geliştirme süresince yapılan tüm yapay zekâ kullanımlarını kayıt altına alır.

## Kayıt Kuralı

- Her yol haritası adımı (Adım 1–7) ve ek puan maddesi (E1–E6) tamamlanıp `ctest` geçtiğinde, commit atmadan önce aşağıdaki tabloya o adım için yeni bir satır eklenir.
- Sütunlar: `| Araç | Ne için (Dosya/Sınıf) | Nasıl doğrulandı |`
- "Kod yazıldı" gibi genel ifadeler kullanılmaz; tam sınıf/fonksiyon adı ve çalıştırılan spesifik test veya derleyici/sanitizer kontrolü yazılır.

| Araç | Ne için (Dosya/Sınıf) | Nasıl doğrulandı |
| :--- | :--- | :--- |
| Antigravity (Gemini) | İlk kurulum: `CMakeLists.txt`, `include/kumbarabank.hpp` (`banka::projeAdi`), `src/kumbarabank.cpp`, `src/main.cpp`, `tests/testler.cpp`, `.gitignore`, `README.md`, `docs/yz-kayit.md` | `cmake -S . -B build`, `cmake --build build` (`g++ 16.2.0`, Ninja, `-Wall -Wextra` sıfır uyarı) ve `ctest --test-dir build --output-on-failure` (`tum_testler` 1/1 geçti, `.\build\uygulama.exe` çıktısı kontrol edildi) |
| Antigravity (Gemini) | Adım 1: `Para` (`include/Para.hpp`, `src/Para.cpp`: aritmetik, `yuzde`, `<=>`, negatif-güvenli `operator<<`) ve `Tarih` (`include/Tarih.hpp`, `src/Tarih.cpp`: `<=>`, `artikYilMi`, `ayinGunSayisi`, `gecerliMi`, `sonrakiAySonu`, `operator<<`/`>>`) ile `testPara()` ve `testTarih()` (`tests/testler.cpp`) | `g++ 16.2.0` (`build/`) ve `clang++ 23.1.3` (`build-clang/`) ile `-Wall -Wextra` sıfır uyarı; `ctest --test-dir build --output-on-failure` ve `ctest --test-dir build-clang --output-on-failure` (`tum_testler` 1/1 geçti) |
| Antigravity (Gemini) | Adım 2: Soyut ve kopyalanamaz `Hesap` taban sınıfı (`include/Hesap.hpp`, `src/Hesap.cpp`: `paraYatir`, `paraCek`, `protected cekilebilirMi`, saf sanal `aySonu`, `ozet`, `turKodu`, serbest `operator<<`) ve `testHesapTabani()` (`tests/testler.cpp`) | `g++ 16.2.0` ve `clang++ 23.1.3` ile `-Wall -Wextra` sıfır uyarı; `static_assert` soyutluk/kopyalanamazlık kontrolleri ve `ctest` (`tum_testler` 1/1 geçti) |
| Antigravity (Gemini) | Adım 3: `VadesizHesap` (`include/VadesizHesap.hpp`, `src/VadesizHesap.cpp`), `VadeliHesap` (`include/VadeliHesap.hpp`, `src/VadeliHesap.cpp`), `KrediKartiHesabi` (`include/KrediKartiHesabi.hpp`, `src/KrediKartiHesabi.cpp`) ve `Hesap::paraCek` başarısız çekimde tarih geri yükleme + `testHesapTurleri()` (`tests/testler.cpp`) | `g++ 16.2.0` ve `clang++ 23.1.3` ile `-Wall -Wextra` sıfır uyarı; `ctest --test-dir build --output-on-failure` (`tum_testler` 1/1 geçti) |
| Antigravity (Gemini) | Adım 4: `Musteri` (`include/Musteri.hpp`, `src/Musteri.cpp`: `hesapBagla`, `hesap`, `hesabaSahipMi`, `std::shared_ptr<Hesap>` ortak sahiplik) ve `testMusteriVeOrtakHesap()` (`tests/testler.cpp`) | `g++ 16.2.0` ve `clang++ 23.1.3` ile `-Wall -Wextra` sıfır uyarı; `use_count()` ve tek nesne adresi doğrulamasıyla `ctest` (`tum_testler` 1/1 geçti) |
| Antigravity (Gemini) | Adım 5: `Islem`/`IslemTuru` (`include/Islem.hpp`, `src/Islem.cpp`), `Kuyruk<T>` (`include/Kuyruk.hpp`: `const_iterator`, kopya/taşıma, döngüsel yıkıcı), `SinirliGunluk<T>` (`include/SinirliGunluk.hpp`: kompozisyonla sınırlı FIFO), `Hesap` ve türevlerinin günlük entegrasyonu + `testKuyrukVeGunluk()` (`tests/testler.cpp`) | `g++ 16.2.0` ve `clang++ 23.1.3` ile `-Wall -Wextra` sıfır uyarı; boş/tek/kapasite-0/derin-kopya ve hesap günlüğü doğrulamasıyla `ctest` (`tum_testler` 1/1 geçti) |
