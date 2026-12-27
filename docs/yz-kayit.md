# Yapay Zekâ Kullanım Kaydı (Bölüm 7.6)

Bu dosya, KTÜ BILB2001 Dönem Projesi raporu **"Kaynaklar ve YZ Kullanımı"** bölümü için geliştirme süresince yapılan tüm yapay zekâ kullanımlarını kayıt altına alır.

## Kayıt Kuralı

- Her yol haritası adımı (Adım 1–7) ve ek puan maddesi (E1–E6) tamamlanıp `ctest` geçtiğinde, commit atmadan önce aşağıdaki tabloya o adım için yeni bir satır eklenir.
- Sütunlar: `| Araç | Ne için (Dosya/Sınıf) | Nasıl doğrulandı |`
- "Kod yazıldı" gibi genel ifadeler kullanılmaz; tam sınıf/fonksiyon adı ve çalıştırılan spesifik test veya derleyici/sanitizer kontrolü yazılır.

| Araç | Ne için (Dosya/Sınıf) | Nasıl doğrulandı |
| :--- | :--- | :--- |
| Antigravity (Gemini) | İlk kurulum: `CMakeLists.txt`, `include/kumbarabank.hpp` (`banka::projeAdi`), `src/kumbarabank.cpp`, `src/main.cpp`, `tests/testler.cpp`, `.gitignore`, `README.md`, `docs/yz-kayit.md` | `cmake -S . -B build`, `cmake --build build` (`g++ 16.2.0`, Ninja, `-Wall -Wextra` sıfır uyarı) ve `ctest --test-dir build --output-on-failure` (`tum_testler` 1/1 geçti, `.\build\uygulama.exe` çıktısı kontrol edildi) |
