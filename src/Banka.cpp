#include "Banka.hpp"
#include "Algoritmalar.hpp"
#include "BankaHatalari.hpp"
#include "DosyaDeposu.hpp"
#include "IkiliAramaAgaci.hpp"
#include "KrediKartiHesabi.hpp"
#include "Obek.hpp"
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
    try {
        paraYatirGuvenli(hesapNo, tutar);
        return true;
    } catch (const BankaHatasi&) {
        return false;
    }
}

bool Banka::paraCek(const std::string& hesapNo, Para tutar) {
    try {
        paraCekGuvenli(hesapNo, tutar);
        return true;
    } catch (const BankaHatasi&) {
        return false;
    }
}

bool Banka::havale(const std::string& kaynakNo, const std::string& hedefNo, Para tutar) {
    try {
        havaleGuvenli(kaynakNo, hedefNo, tutar);
        return true;
    } catch (const BankaHatasi&) {
        return false;
    }
}

void Banka::paraYatirGuvenli(const std::string& hesapNo, Para tutar) {
    Hesap* h = hesapBul(hesapNo);
    if (h == nullptr) {
        throw HesapBulunamadi(hesapNo);
    }
    if (tutar <= Para(0)) {
        throw BankaHatasi("Yatirilacak tutar sifirdan buyuk olmalidir.");
    }
    h->paraYatir(tutar, bugun_);
}

void Banka::paraCekGuvenli(const std::string& hesapNo, Para tutar) {
    Hesap* h = hesapBul(hesapNo);
    if (h == nullptr) {
        throw HesapBulunamadi(hesapNo);
    }
    h->paraCekIstisnali(tutar, bugun_);
}

void Banka::havaleGuvenli(const std::string& kaynakNo, const std::string& hedefNo, Para tutar) {
    Hesap* kaynak = hesapBul(kaynakNo);
    if (kaynak == nullptr) {
        throw HesapBulunamadi(kaynakNo);
    }
    Hesap* hedef = hesapBul(hedefNo);
    if (hedef == nullptr) {
        throw HesapBulunamadi(hedefNo);
    }
    if (kaynak == hedef) {
        throw BankaHatasi("Ayni hesaba havale yapilamaz.");
    }
    if (tutar <= Para(0)) {
        throw BankaHatasi("Havale tutari sifirdan buyuk olmalidir.");
    }
    // Guclu garanti: once cekim dogrulanip uygulanir; hata firlarsa iki hesap da degismez.
    kaynak->paraCekIstisnali(tutar, bugun_, IslemTuru::HavaleGiden);
    hedef->paraYatir(tutar, bugun_, IslemTuru::HavaleGelen);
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

std::vector<Banka::IslemRaporu> Banka::enBuyukIslemler(std::size_t adet) const {
    auto karsilastir = [](const IslemRaporu& sol, const IslemRaporu& sag) {
        if (sol.islem.tutar != sag.islem.tutar) {
            return sol.islem.tutar < sag.islem.tutar;
        }
        if (sol.islem.tarih != sag.islem.tarih) {
            return sol.islem.tarih < sag.islem.tarih;
        }
        return sol.hesapNo > sag.hesapNo;
    };

    Obek<IslemRaporu, decltype(karsilastir)> obek(karsilastir);
    for (const auto& h : hesaplar_) {
        for (const auto& islem : h->gunluk()) {
            obek.ekle(IslemRaporu{h->no(), islem});
        }
    }

    std::vector<IslemRaporu> sonuc;
    while (!obek.bosMu() && sonuc.size() < adet) {
        sonuc.push_back(obek.tepe());
        obek.cikar();
    }
    return sonuc;
}

std::vector<const Musteri*> Banka::alfabetikMusteriDizini() const {
    auto karsilastir = [](const Musteri* sol, const Musteri* sag) {
        if (sol->ad() != sag->ad()) {
            return sol->ad() < sag->ad();
        }
        return sol->no() < sag->no();
    };

    IkiliAramaAgaci<const Musteri*, decltype(karsilastir)> agac(karsilastir);
    for (const auto& m : musteriler_) {
        agac.ekle(&m);
    }
    return agac.icSiraListe();
}

std::vector<std::shared_ptr<Hesap>> Banka::eksiBakiyeliHesaplar() const {
    return filtrele(hesaplar_, [](const std::shared_ptr<Hesap>& h) {
        return h->bakiye() < Para(0);
    });
}

Para Banka::toplamMevduat() const {
    return topla(hesaplar_, Para(0), [](const std::shared_ptr<Hesap>& h) {
        return h->bakiye() > Para(0) ? h->bakiye() : Para(0);
    });
}

std::vector<std::shared_ptr<Hesap>> Banka::bakiyeyeGoreSiraliHesaplar(bool azalan) const {
    std::vector<std::shared_ptr<Hesap>> kopya = hesaplar_;
    if (azalan) {
        sirala(kopya, [](const std::shared_ptr<Hesap>& sol, const std::shared_ptr<Hesap>& sag) {
            return sol->bakiye() > sag->bakiye();
        });
    } else {
        sirala(kopya, [](const std::shared_ptr<Hesap>& sol, const std::shared_ptr<Hesap>& sag) {
            return sol->bakiye() < sag->bakiye();
        });
    }
    return kopya;
}

bool Banka::dosyayaKaydet(const std::string& dosyaYolu) const {
    return DosyaDeposu::kaydet(*this, dosyaYolu);
}

bool Banka::dosyadanYukle(const std::string& dosyaYolu) {
    return DosyaDeposu::yukle(*this, dosyaYolu);
}

const std::vector<std::shared_ptr<Hesap>>& Banka::hesaplar() const noexcept {
    return hesaplar_;
}

const std::vector<Musteri>& Banka::musteriler() const noexcept {
    return musteriler_;
}

} // namespace banka
