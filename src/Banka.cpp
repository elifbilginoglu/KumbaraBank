#include "Banka.hpp"

#include <utility>

namespace banka {

bool Banka::musteriEkle(Musteri m) {
    if (m.no().empty() || m.ad().empty() || musteriBul(m.no()) != nullptr) {
        return false;
    }
    musteriler_.push_back(std::move(m));
    return true;
}

Musteri* Banka::musteriBul(const std::string& no) noexcept {
    for (auto& m : musteriler_) {
        if (m.no() == no) {
            return &m;
        }
    }
    return nullptr;
}

const Musteri* Banka::musteriBul(const std::string& no) const noexcept {
    for (const auto& m : musteriler_) {
        if (m.no() == no) {
            return &m;
        }
    }
    return nullptr;
}

bool Banka::hesapEkle(std::shared_ptr<Hesap> hesap) {
    if (!hesap || hesap->no().empty() || hesapBul(hesap->no()) != nullptr) {
        return false;
    }
    hesap->tarihAyarla(bugun_);
    hesaplar_.push_back(std::move(hesap));
    return true;
}

bool Banka::musteriyeHesapBagla(const std::string& musteriNo, const std::string& hesapNo) {
    Musteri* musteri = musteriBul(musteriNo);
    if (musteri == nullptr) {
        return false;
    }
    for (const auto& h : hesaplar_) {
        if (h->no() == hesapNo) {
            return musteri->hesapBagla(h);
        }
    }
    return false;
}

Hesap* Banka::hesapBul(const std::string& hesapNo) noexcept {
    for (const auto& h : hesaplar_) {
        if (h->no() == hesapNo) {
            return h.get();
        }
    }
    return nullptr;
}

const Hesap* Banka::hesapBul(const std::string& hesapNo) const noexcept {
    for (const auto& h : hesaplar_) {
        if (h->no() == hesapNo) {
            return h.get();
        }
    }
    return nullptr;
}

std::vector<std::string> Banka::hesapSahipleri(const std::string& hesapNo) const {
    std::vector<std::string> sahipler;
    for (const auto& m : musteriler_) {
        if (m.hesabaSahipMi(hesapNo)) {
            sahipler.push_back(m.ad());
        }
    }
    return sahipler;
}

bool Banka::paraYatir(const std::string& hesapNo, Para tutar) {
    Hesap* h = hesapBul(hesapNo);
    if (h == nullptr) {
        return false;
    }
    return h->paraYatir(tutar, bugun_);
}

bool Banka::paraCek(const std::string& hesapNo, Para tutar) {
    Hesap* h = hesapBul(hesapNo);
    if (h == nullptr) {
        return false;
    }
    return h->paraCek(tutar, bugun_);
}

bool Banka::havale(const std::string& kaynakNo, const std::string& hedefNo, Para tutar) {
    Hesap* kaynak = hesapBul(kaynakNo);
    Hesap* hedef = hesapBul(hedefNo);
    if (kaynak == nullptr || hedef == nullptr || kaynak == hedef || tutar <= Para(0)) {
        return false;
    }
    if (!kaynak->paraCek(tutar, bugun_, IslemTuru::HavaleGiden)) {
        return false;
    }
    hedef->paraYatir(tutar, bugun_, IslemTuru::HavaleGelen);
    return true;
}

const std::vector<std::shared_ptr<Hesap>>& Banka::hesaplar() const noexcept {
    return hesaplar_;
}

const std::vector<Musteri>& Banka::musteriler() const noexcept {
    return musteriler_;
}

} // namespace banka
