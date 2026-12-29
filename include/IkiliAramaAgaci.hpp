#ifndef BANKA_IKILI_ARAMA_AGACI_HPP
#define BANKA_IKILI_ARAMA_AGACI_HPP

#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace banka {

template<typename T, typename Karsilastir = std::less<T>>
class IkiliAramaAgaci {
private:
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sol;
        std::unique_ptr<Dugum> sag;

        explicit Dugum(const T& d) : deger(d), sol(nullptr), sag(nullptr) {}
        explicit Dugum(T&& d) : deger(std::move(d)), sol(nullptr), sag(nullptr) {}
    };

public:
    explicit IkiliAramaAgaci(Karsilastir karsilastir = Karsilastir{})
        : karsilastir_(std::move(karsilastir)) {}

    ~IkiliAramaAgaci() noexcept {
        temizle();
    }

    IkiliAramaAgaci(const IkiliAramaAgaci& diger)
        : karsilastir_(diger.karsilastir_) {
        diger.icSiraGez([this](const T& deger) {
            ekle(deger);
        });
    }

    IkiliAramaAgaci& operator=(const IkiliAramaAgaci& diger) {
        if (this != &diger) {
            IkiliAramaAgaci kopya(diger);
            std::swap(kok_, kopya.kok_);
            std::swap(boyut_, kopya.boyut_);
            std::swap(karsilastir_, kopya.karsilastir_);
        }
        return *this;
    }

    IkiliAramaAgaci(IkiliAramaAgaci&&) noexcept = default;
    IkiliAramaAgaci& operator=(IkiliAramaAgaci&&) noexcept = default;

    bool ekle(const T& deger) {
        if (!kok_) {
            kok_ = std::make_unique<Dugum>(deger);
            ++boyut_;
            return true;
        }
        Dugum* gecerli = kok_.get();
        while (true) {
            if (karsilastir_(deger, gecerli->deger)) {
                if (!gecerli->sol) {
                    gecerli->sol = std::make_unique<Dugum>(deger);
                    ++boyut_;
                    return true;
                }
                gecerli = gecerli->sol.get();
            } else if (karsilastir_(gecerli->deger, deger)) {
                if (!gecerli->sag) {
                    gecerli->sag = std::make_unique<Dugum>(deger);
                    ++boyut_;
                    return true;
                }
                gecerli = gecerli->sag.get();
            } else {
                return false; // mukerrer kayit eklenmez
            }
        }
    }

    bool icerirMi(const T& deger) const {
        const Dugum* gecerli = kok_.get();
        while (gecerli != nullptr) {
            if (karsilastir_(deger, gecerli->deger)) {
                gecerli = gecerli->sol.get();
            } else if (karsilastir_(gecerli->deger, deger)) {
                gecerli = gecerli->sag.get();
            } else {
                return true;
            }
        }
        return false;
    }

    template<typename Func>
    void icSiraGez(Func islev) const {
        icSiraYardimci(kok_.get(), islev);
    }

    std::vector<T> icSiraListe() const {
        std::vector<T> sonuc;
        sonuc.reserve(boyut_);
        icSiraGez([&sonuc](const T& deger) {
            sonuc.push_back(deger);
        });
        return sonuc;
    }

    std::size_t boyut() const noexcept { return boyut_; }
    bool bosMu() const noexcept { return boyut_ == 0; }

    void temizle() noexcept {
        if (!kok_) {
            return;
        }
        std::vector<std::unique_ptr<Dugum>> yigin;
        yigin.push_back(std::move(kok_));
        while (!yigin.empty()) {
            std::unique_ptr<Dugum> dugum = std::move(yigin.back());
            yigin.pop_back();
            if (dugum->sol) {
                yigin.push_back(std::move(dugum->sol));
            }
            if (dugum->sag) {
                yigin.push_back(std::move(dugum->sag));
            }
        }
        boyut_ = 0;
    }

private:
    template<typename Func>
    static void icSiraYardimci(const Dugum* dugum, Func& islev) {
        if (dugum == nullptr) {
            return;
        }
        icSiraYardimci(dugum->sol.get(), islev);
        islev(dugum->deger);
        icSiraYardimci(dugum->sag.get(), islev);
    }

    std::unique_ptr<Dugum> kok_;
    std::size_t boyut_ = 0;
    Karsilastir karsilastir_;
};

} // namespace banka

#endif // BANKA_IKILI_ARAMA_AGACI_HPP
