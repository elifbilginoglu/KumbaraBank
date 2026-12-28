#include "Banka.hpp"
#include "KrediKartiHesabi.hpp"
#include "VadeliHesap.hpp"
#include "VadesizHesap.hpp"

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
    Hesap* gozlemci = hesap.get();
    const std::string no = hesap->no();
    hesaplar_.push_back(std::move(hesap));
    hesapIndeksi_.ekle(no, gozlemci);
    return true;
}

bool Banka::musteriyeHesapBagla(const std::string& musteriNo, const std::string& hesapNo) {
    Musteri* musteri = musteriBul(musteriNo);
    if (musteri == nullptr || !hesapIndeksi_.icerirMi(hesapNo)) {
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
    Hesap** bulundu = hesapIndeksi_.bul(hesapNo);
    return bulundu != nullptr ? *bulundu : nullptr;
}

const Hesap* Banka::hesapBul(const std::string& hesapNo) const noexcept {
    const Hesap* const* bulundu = hesapIndeksi_.bul(hesapNo);
    return bulundu != nullptr ? *bulundu : nullptr;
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

Tarih Banka::bugun() const noexcept {
    return bugun_;
}

void Banka::tarihAyarla(const Tarih& yeniTarih) noexcept {
    bugun_ = yeniTarih;
    for (const auto& h : hesaplar_) {
        h->tarihAyarla(yeniTarih);
    }
}

std::size_t Banka::aySonunuIslet() {
    bugun_ = bugun_.sonrakiAySonu();
    for (const auto& h : hesaplar_) {
        h->aySonu(bugun_);
    }
    return hesaplar_.size();
}

bool Banka::ornekVeriEkle() {
    if (hesapBul("TR0001") != nullptr || musteriBul("M001") != nullptr) {
        return false;
    }

    tarihAyarla(Tarih{2026, 11, 30});

    musteriEkle(Musteri("M001", "Ayse Yilmaz"));
    musteriEkle(Musteri("M002", "Mehmet Kaya"));
    musteriEkle(Musteri("M003", "Zeynep Demir"));

    auto ortakVadesiz = std::make_shared<VadesizHesap>("TR0001", Para(0), Para(100000));
    hesapEkle(ortakVadesiz);
    musteriyeHesapBagla("M001", "TR0001");
    musteriyeHesapBagla("M002", "TR0001");
    ortakVadesiz->paraYatir(Para(200000), Tarih{2026, 11, 2});
    ortakVadesiz->paraCek(Para(75000), Tarih{2026, 11, 17});
    ortakVadesiz->tarihAyarla(bugun_);

    auto vadeli = std::make_shared<VadeliHesap>("TR0002", Para(1000000), Tarih{2027, 5, 1}, 24.0);
    hesapEkle(vadeli);
    musteriyeHesapBagla("M001", "TR0002");

    auto kart = std::make_shared<KrediKartiHesabi>("TR0003", Para(500000), 3.5);
    hesapEkle(kart);
    musteriyeHesapBagla("M003", "TR0003");
    kart->paraCek(Para(100000), Tarih{2026, 11, 10});
    kart->tarihAyarla(bugun_);

    return true;
}

const std::vector<std::shared_ptr<Hesap>>& Banka::hesaplar() const noexcept {
    return hesaplar_;
}

const std::vector<Musteri>& Banka::musteriler() const noexcept {
    return musteriler_;
}

} // namespace banka
