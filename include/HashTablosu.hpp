#ifndef BANKA_HASH_TABLOSU_HPP
#define BANKA_HASH_TABLOSU_HPP

#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace banka {

template<typename K, typename V>
class HashTablosu {
private:
    struct Dugum {
        K anahtar;
        V deger;
        std::unique_ptr<Dugum> sonraki;

        Dugum(K a, V d, std::unique_ptr<Dugum> s = nullptr)
            : anahtar(std::move(a)), deger(std::move(d)), sonraki(std::move(s)) {}
    };

public:
    explicit HashTablosu(std::size_t baslangicKova = 16)
        : kovalar_(baslangicKova == 0 ? 16 : baslangicKova) {}

    HashTablosu(const HashTablosu& diger)
        : kovalar_(diger.kovalar_.size()) {
        for (const auto& kova : diger.kovalar_) {
            const Dugum* gecerli = kova.get();
            while (gecerli != nullptr) {
                ekle(gecerli->anahtar, gecerli->deger);
                gecerli = gecerli->sonraki.get();
            }
        }
    }

    HashTablosu& operator=(const HashTablosu& diger) {
        if (this != &diger) {
            HashTablosu kopya(diger);
            std::swap(kovalar_, kopya.kovalar_);
            std::swap(boyut_, kopya.boyut_);
        }
        return *this;
    }

    HashTablosu(HashTablosu&&) noexcept = default;
    HashTablosu& operator=(HashTablosu&&) noexcept = default;

    ~HashTablosu() noexcept {
        temizle();
    }

    void ekle(const K& anahtar, const V& deger) {
        if (kovalar_.empty()) {
            kovalar_.resize(16);
        }
        if ((boyut_ + 1) * 4 > kovalar_.size() * 3) {
            yenidenKarma(kovalar_.size() * 2);
        }

        const std::size_t indeks = kovaIndeksi(anahtar, kovalar_.size());
        Dugum* gecerli = kovalar_[indeks].get();
        while (gecerli != nullptr) {
            if (gecerli->anahtar == anahtar) {
                gecerli->deger = deger;
                return;
            }
            gecerli = gecerli->sonraki.get();
        }

        auto yeni = std::make_unique<Dugum>(anahtar, deger, std::move(kovalar_[indeks]));
        kovalar_[indeks] = std::move(yeni);
        ++boyut_;
    }

    V* bul(const K& anahtar) noexcept {
        if (kovalar_.empty()) {
            return nullptr;
        }
        const std::size_t indeks = kovaIndeksi(anahtar, kovalar_.size());
        Dugum* gecerli = kovalar_[indeks].get();
        while (gecerli != nullptr) {
            if (gecerli->anahtar == anahtar) {
                return &gecerli->deger;
            }
            gecerli = gecerli->sonraki.get();
        }
        return nullptr;
    }

    const V* bul(const K& anahtar) const noexcept {
        if (kovalar_.empty()) {
            return nullptr;
        }
        const std::size_t indeks = kovaIndeksi(anahtar, kovalar_.size());
        const Dugum* gecerli = kovalar_[indeks].get();
        while (gecerli != nullptr) {
            if (gecerli->anahtar == anahtar) {
                return &gecerli->deger;
            }
            gecerli = gecerli->sonraki.get();
        }
        return nullptr;
    }

    bool sil(const K& anahtar) noexcept {
        if (kovalar_.empty()) {
            return false;
        }
        const std::size_t indeks = kovaIndeksi(anahtar, kovalar_.size());
        std::unique_ptr<Dugum>* baglanti = &kovalar_[indeks];
        while (*baglanti) {
            if ((*baglanti)->anahtar == anahtar) {
                *baglanti = std::move((*baglanti)->sonraki);
                --boyut_;
                return true;
            }
            baglanti = &((*baglanti)->sonraki);
        }
        return false;
    }

    bool icerirMi(const K& anahtar) const noexcept {
        return bul(anahtar) != nullptr;
    }

    std::size_t boyut() const noexcept { return boyut_; }
    std::size_t kovaSayisi() const noexcept { return kovalar_.size(); }
    bool bosMu() const noexcept { return boyut_ == 0; }

    void temizle() noexcept {
        for (auto& kova : kovalar_) {
            while (kova) {
                kova = std::move(kova->sonraki);
            }
        }
        boyut_ = 0;
    }

private:
    static std::size_t kovaIndeksi(const K& anahtar, std::size_t kovaSayisi) noexcept {
        return std::hash<K>{}(anahtar) % kovaSayisi;
    }

    void yenidenKarma(std::size_t yeniKovaSayisi) {
        std::vector<std::unique_ptr<Dugum>> yeniKovalar(yeniKovaSayisi);
        for (auto& kova : kovalar_) {
            while (kova) {
                std::unique_ptr<Dugum> dugum = std::move(kova);
                kova = std::move(dugum->sonraki);
                const std::size_t yeniIndeks = kovaIndeksi(dugum->anahtar, yeniKovaSayisi);
                dugum->sonraki = std::move(yeniKovalar[yeniIndeks]);
                yeniKovalar[yeniIndeks] = std::move(dugum);
            }
        }
        kovalar_ = std::move(yeniKovalar);
    }

    std::vector<std::unique_ptr<Dugum>> kovalar_;
    std::size_t boyut_ = 0;
};

} // namespace banka

#endif // BANKA_HASH_TABLOSU_HPP
