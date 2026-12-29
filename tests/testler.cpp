#include "kumbarabank.hpp"
#include "Algoritmalar.hpp"
#include "Banka.hpp"
#include "BankaHatalari.hpp"
#include "HashTablosu.hpp"
#include "Hesap.hpp"
#include "IkiliAramaAgaci.hpp"
#include "Islem.hpp"
#include "KrediKartiHesabi.hpp"
#include "Kuyruk.hpp"
#include "Musteri.hpp"
#include "Obek.hpp"
#include "Para.hpp"
#include "SinirliGunluk.hpp"
#include "Tarih.hpp"
#include "VadeliHesap.hpp"
#include "VadesizHesap.hpp"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

namespace {

std::string paraMetni(const banka::Para& p) {
    std::ostringstream oss;
    oss << p;
    return oss.str();
}

std::string tarihMetni(const banka::Tarih& t) {
    std::ostringstream oss;
    oss << t;
    return oss.str();
}

void testPara() {
    using banka::Para;

    // Varsayilan kurucu ve sifir degeri
    const Para sifir;
    assert(sifir.kurus() == 0);
    assert(paraMetni(sifir) == "0,00 TL");

    // Temel aritmetik ve simetrik carpma
    const Para a(1250);
    const Para b(350);
    assert((a + b) == Para(1600));
    assert((a - b) == Para(900));
    assert((-a) == Para(-1250));
    assert((a * 3) == Para(3750));
    assert((3 * a) == Para(3750));
    assert((3 * Para(5)) == Para(15));
    assert(paraMetni(a * 3) == "37,50 TL");
    assert(paraMetni(3 * Para(5)) == "0,15 TL");

    // Bilesik atama
    Para c(100);
    c += Para(250);
    assert(c == Para(350));
    c -= Para(500);
    assert(c == Para(-150));

    // Karsilastirma operatorleri
    assert(Para(100) < Para(250));
    assert(Para(100) <= Para(100));
    assert(Para(250) > Para(100));
    assert(Para(250) >= Para(250));
    assert(Para(100) != Para(250));
    assert(Para(-50) < Para(0));

    // Faiz / yuzde ve yuvarlama sinirlari
    assert(Para(100000).yuzde(1.5) == Para(1500));
    assert(paraMetni(Para(100000).yuzde(1.5)) == "15,00 TL");
    assert(Para(100).yuzde(1.5) == Para(2)); // 1.5 -> 2 kurusa yuvarlanir
    assert(Para(0).yuzde(12.5) == Para(0));
    assert(Para(5000).yuzde(0.0) == Para(0));
    assert(Para(-100000).yuzde(2.5) == Para(-2500));

    // Negatif ve tek haneli kurus bicimlendirmesi
    assert(paraMetni(Para(0)) == "0,00 TL");
    assert(paraMetni(Para(5)) == "0,05 TL");
    assert(paraMetni(Para(1250)) == "12,50 TL");
    assert(paraMetni(Para(-50)) == "-0,50 TL");
    assert(paraMetni(Para(-5)) == "-0,05 TL");
    assert(paraMetni(Para(-90000)) == "-900,00 TL");
}

void testTarih() {
    using banka::Tarih;

    // Karsilastirma ve alan sirasi (yil, ay, gun)
    assert((Tarih{2026, 11, 26} > Tarih{2026, 11, 23}));
    assert((Tarih{2025, 12, 1} > Tarih{2025, 1, 2}));
    assert((Tarih{2026, 5, 10} == Tarih{2026, 5, 10}));
    assert((Tarih{2026, 5, 10} != Tarih{2026, 5, 11}));
    assert((Tarih{2024, 12, 31} < Tarih{2025, 1, 1}));

    // Artik yil ve ay gun sayisi sinirlari
    assert(Tarih::artikYilMi(2024));
    assert(!Tarih::artikYilMi(2026));
    assert(!Tarih::artikYilMi(1900));
    assert(Tarih::artikYilMi(2000));
    assert(Tarih::ayinGunSayisi(2024, 2) == 29);
    assert(Tarih::ayinGunSayisi(2026, 2) == 28);
    assert(Tarih::ayinGunSayisi(2026, 4) == 30);
    assert(Tarih::ayinGunSayisi(2026, 12) == 31);
    assert(Tarih::ayinGunSayisi(2026, 0) == 0);
    assert(Tarih::ayinGunSayisi(2026, 13) == 0);

    // Gecerlilik sinir durumlari
    assert((Tarih{2024, 2, 29}).gecerliMi());
    assert(!(Tarih{2026, 2, 29}).gecerliMi());
    assert(!(Tarih{1900, 2, 29}).gecerliMi());
    assert((Tarih{2000, 2, 29}).gecerliMi());
    assert(!(Tarih{2026, 0, 10}).gecerliMi());
    assert(!(Tarih{2026, 13, 1}).gecerliMi());
    assert(!(Tarih{2026, 4, 31}).gecerliMi());
    assert(!(Tarih{0, 1, 1}).gecerliMi());

    // sonrakiAySonu sinir durumlari
    assert((Tarih{2026, 11, 30}).sonrakiAySonu() == (Tarih{2026, 12, 31}));
    assert((Tarih{2026, 12, 31}).sonrakiAySonu() == (Tarih{2027, 1, 31}));
    assert((Tarih{2026, 1, 31}).sonrakiAySonu() == (Tarih{2026, 2, 28}));
    assert((Tarih{2024, 1, 31}).sonrakiAySonu() == (Tarih{2024, 2, 29}));

    // operator<< sifir dolgusu ve dolgu karakterinin korunmasi
    std::ostringstream oss;
    oss.fill('*');
    oss << Tarih{2026, 11, 2};
    assert(oss.str() == "2026-11-02");
    assert(oss.fill() == '*');
    assert(tarihMetni(Tarih{2026, 1, 5}) == "2026-01-05");

    // operator>> gecerli giris
    Tarih okunan{};
    std::istringstream gecerli("2026 11 23");
    assert(static_cast<bool>(gecerli >> okunan));
    assert(okunan == (Tarih{2026, 11, 23}));

    // operator>> gecersiz tarih (failbit ve mevcut deger korunur)
    Tarih korunan{2026, 5, 1};
    std::istringstream gecersiz("2026 2 29");
    assert(!(gecersiz >> korunan));
    assert(gecersiz.fail());
    assert(korunan == (Tarih{2026, 5, 1}));

    // operator>> harf girisi (failbit ve mevcut deger korunur)
    std::istringstream harf("abc");
    assert(!(harf >> korunan));
    assert(harf.fail());
    assert(korunan == (Tarih{2026, 5, 1}));
}

class TestHesap final : public banka::Hesap {
public:
    using banka::Hesap::Hesap;

    void aySonu(const banka::Tarih& bugun) override {
        guncelTarih_ = bugun;
    }

    std::string ozet() const override {
        std::ostringstream oss;
        oss << "[Test] " << no_ << " bakiye " << bakiye_;
        return oss.str();
    }

    std::string turKodu() const override {
        return "TEST";
    }
};

void testHesapTabani() {
    using banka::Hesap;
    using banka::Para;
    using banka::Tarih;

    static_assert(std::is_abstract_v<Hesap>);
    static_assert(!std::is_copy_constructible_v<Hesap>);
    static_assert(!std::is_copy_assignable_v<Hesap>);

    TestHesap h("TRTEST", Para(50000));
    Hesap& taban = h;

    assert(taban.no() == "TRTEST");
    assert(taban.bakiye() == Para(50000));
    assert(taban.turKodu() == "TEST");

    // Sifir ve negatif tutar sinirlari
    assert(!taban.paraYatir(Para(0)));
    assert(!taban.paraYatir(Para(-100)));
    assert(!taban.paraCek(Para(0)));
    assert(!taban.paraCek(Para(-100)));
    assert(taban.bakiye() == Para(50000));

    // Normal yatirma ve cekme
    assert(taban.paraYatir(Para(25000), Tarih{2026, 11, 2}));
    assert(taban.bakiye() == Para(75000));
    assert(taban.guncelTarih() == (Tarih{2026, 11, 2}));

    // Yetersiz bakiye sinir durumu
    assert(!taban.paraCek(Para(75001)));
    assert(taban.bakiye() == Para(75000));

    // Tam bakiyeyi cekme
    assert(taban.paraCek(Para(75000), Tarih{2026, 11, 15}));
    assert(taban.bakiye() == Para(0));
    assert(taban.guncelTarih() == (Tarih{2026, 11, 15}));

    // Polimorfik operator<<
    std::ostringstream oss;
    oss << taban;
    assert(oss.str() == "[Test] TRTEST bakiye 0,00 TL");
}

void testHesapTurleri() {
    using banka::Hesap;
    using banka::KrediKartiHesabi;
    using banka::Para;
    using banka::Tarih;
    using banka::VadeliHesap;
    using banka::VadesizHesap;

    // Vadesiz: 200 TL bakiye + 1000 TL ek hesap
    std::unique_ptr<Hesap> vadesiz =
        std::make_unique<VadesizHesap>("TR0001", Para(20000), Para(100000));
    assert(vadesiz->turKodu() == "VADESIZ");
    assert(vadesiz->paraCek(Para(110000)));
    assert(vadesiz->bakiye() == Para(-90000));
    assert(!vadesiz->paraCek(Para(130000))); // ek hesap limitini asar
    assert(vadesiz->bakiye() == Para(-90000));
    vadesiz->aySonu(Tarih{2026, 12, 31});
    assert(vadesiz->bakiye() == Para(-90500)); // 5,00 TL aylik ucret

    // Vadeli: vade oncesi cekim yok, vade tarihinde cekim var, ay sonu faiz
    std::unique_ptr<Hesap> vadeli =
        std::make_unique<VadeliHesap>("TR0002", Para(100000), Tarih{2027, 5, 1}, 24.0);
    assert(vadeli->turKodu() == "VADELI");
    assert(!vadeli->paraCek(Para(10000), Tarih{2027, 4, 30}));
    assert(vadeli->guncelTarih() == (Tarih{2026, 11, 30})); // basarisiz cekim tarihi degistirmez
    vadeli->aySonu(Tarih{2026, 12, 31});
    assert(vadeli->bakiye() == Para(102000)); // aylik %2 faiz = 20,00 TL
    assert(vadeli->paraCek(Para(2000), Tarih{2027, 5, 1})); // tam vade siniri
    assert(vadeli->bakiye() == Para(100000));

    // Sifir bakiyeli vadeli hesapta aySonu faiz eklemez
    VadeliHesap bosVadeli("TR0002B", Para(0), Tarih{2027, 1, 1}, 30.0);
    bosVadeli.aySonu(Tarih{2026, 12, 31});
    assert(bosVadeli.bakiye() == Para(0));

    // Kredi karti: limit ici harcama, limit ustu ret, gecikme faizi
    auto kart = std::make_unique<KrediKartiHesabi>("TR0003", Para(500000), 4.0);
    assert(kart->turKodu() == "KREDI");
    kart->aySonu(Tarih{2026, 11, 30}); // borcsuz ayda faiz yok
    assert(kart->bakiye() == Para(0));
    assert(kart->paraCek(Para(100000))); // 1000 TL borc
    assert(kart->borc() == Para(100000));
    assert(kart->kullanilabilirLimit() == Para(400000));
    assert(!kart->paraCek(Para(400001))); // limit ustu
    kart->aySonu(Tarih{2026, 12, 31}); // %4 gecikme = 40 TL
    assert(kart->borc() == Para(104000));
    assert(kart->bakiye() == Para(-104000));

    // Polimorfik operator<< ozetleri
    std::ostringstream s1, s2, s3;
    s1 << *vadesiz;
    s2 << *vadeli;
    s3 << *kart;
    assert(s1.str().find("[Vadesiz] TR0001") != std::string::npos);
    assert(s2.str().find("[Vadeli] TR0002") != std::string::npos);
    assert(s3.str().find("[KrediKarti] TR0003") != std::string::npos);
}

void testMusteriVeOrtakHesap() {
    using banka::Musteri;
    using banka::Para;
    using banka::VadesizHesap;

    auto ortak = std::make_shared<VadesizHesap>("TR0001", Para(0), Para(100000));
    assert(ortak.use_count() == 1);

    Musteri ayse("M001", "Ayse Yilmaz");
    assert(ayse.hesapSayisi() == 0);
    assert(!ayse.hesapBagla(nullptr)); // null reddi

    // Gecersiz indeks sinir durumu
    bool istisnaAtildi = false;
    try {
        (void)ayse.hesap(0);
    } catch (const std::out_of_range&) {
        istisnaAtildi = true;
    }
    assert(istisnaAtildi);

    assert(ayse.hesapBagla(ortak));
    assert(!ayse.hesapBagla(ortak)); // mukerrer hesap baglama reddi
    assert(ortak.use_count() == 2);

    {
        Musteri mehmet("M002", "Mehmet Kaya");
        assert(mehmet.hesapBagla(ortak));
        assert(ortak.use_count() == 3);

        // Birinden yapilan yatirma digerinde gorulur (tek nesne)
        assert(ayse.hesap(0).paraYatir(Para(200000)));
        assert(mehmet.hesap(0).bakiye() == Para(200000));
        assert(&ayse.hesap(0) == &mehmet.hesap(0));
    }

    // Mehmet kapsamdan ciksa da hesap Ayse ve ortak uzerinden yasar
    assert(ortak.use_count() == 2);
    assert(ayse.hesap(0).bakiye() == Para(200000));
}

void testKuyrukVeGunluk() {
    using banka::Islem;
    using banka::IslemTuru;
    using banka::Kuyruk;
    using banka::Para;
    using banka::SinirliGunluk;
    using banka::Tarih;
    using banka::VadesizHesap;

    // Bos kuyruk sinir durumlari
    Kuyruk<int> k;
    assert(k.bosMu());
    assert(k.boyut() == 0);
    assert(!k.cikar());
    bool onIstisnasi = false;
    try {
        (void)k.on();
    } catch (const std::out_of_range&) {
        onIstisnasi = true;
    }
    assert(onIstisnasi);

    // Tek eleman ekle/cikar ve son_ isaretcisinin sifirlanip yeniden kurulmasi
    k.ekle(42);
    assert(k.boyut() == 1);
    assert(k.on() == 42);
    assert(k.cikar());
    assert(k.bosMu());
    k.ekle(10);
    k.ekle(20);
    k.ekle(30);
    assert(k.boyut() == 3);
    assert(k.on() == 10);

    // const Kuyruk uzerinde aralik-tabanli for
    const Kuyruk<int>& ck = k;
    std::vector<int> sira;
    for (const auto& x : ck) {
        sira.push_back(x);
    }
    assert((sira == std::vector<int>{10, 20, 30}));

    // Derin kopya ve tasima
    Kuyruk<int> kopya = ck;
    assert(kopya.cikar());
    assert(kopya.on() == 20);
    assert(k.on() == 10); // orijinal etkilenmedi

    Kuyruk<int> tasinan = std::move(kopya);
    assert(tasinan.boyut() == 2);
    assert(tasinan.on() == 20);
    assert(kopya.bosMu());

    // Kapasitesi 3 olan SinirliGunluk'e 1..5 eklenince 3 4 5 kalir
    SinirliGunluk<int> gunluk(3);
    for (int i = 1; i <= 5; ++i) {
        gunluk.ekle(i);
    }
    std::ostringstream oss;
    for (const auto& x : gunluk) {
        oss << x << ' ';
    }
    assert(oss.str() == "3 4 5 ");
    assert(gunluk.boyut() == 3);

    // Kapasitesi 0 olan SinirliGunluk sinir durumu
    SinirliGunluk<int> sifirGunluk(0);
    sifirGunluk.ekle(99);
    assert(sifirGunluk.bosMu());
    assert(sifirGunluk.boyut() == 0);

    // IslemTuru donusumleri
    IslemTuru cozulmus = IslemTuru::Yatirma;
    assert(banka::islemTuruOku(banka::islemTuruMetni(IslemTuru::Faiz), cozulmus));
    assert(cozulmus == IslemTuru::Faiz);
    assert(!banka::islemTuruOku("GECERSIZ", cozulmus));

    // Hesap islemlerinin gunluge kaydedilmesi
    VadesizHesap vh("TR0099", Para(0), Para(10000));
    assert(vh.paraYatir(Para(200000), Tarih{2026, 11, 2}));
    assert(vh.paraCek(Para(75000), Tarih{2026, 11, 17}));
    assert(!vh.paraCek(Para(500000), Tarih{2026, 11, 18})); // reddedilen islem gunluge girmez
    vh.aySonu(Tarih{2026, 12, 31});

    std::vector<Islem> kayitlar;
    for (const auto& islem : vh.gunluk()) {
        kayitlar.push_back(islem);
    }
    assert(kayitlar.size() == 3);
    assert(kayitlar[0].tur == IslemTuru::Yatirma && kayitlar[0].sonrakiBakiye == Para(200000));
    assert(kayitlar[1].tur == IslemTuru::Cekme && kayitlar[1].sonrakiBakiye == Para(125000));
    assert(kayitlar[2].tur == IslemTuru::AySonuUcret && kayitlar[2].sonrakiBakiye == Para(124500));
}

void testBankaVeHavale() {
    using banka::Banka;
    using banka::Musteri;
    using banka::Para;
    using banka::Tarih;
    using banka::VadeliHesap;
    using banka::VadesizHesap;

    Banka b;
    assert(b.musteriEkle(Musteri("M1", "Ayse Yilmaz")));
    assert(b.musteriEkle(Musteri("M2", "Mehmet Kaya")));
    assert(!b.musteriEkle(Musteri("M1", "Tekrar"))); // mukerrer reddi
    assert(!b.musteriEkle(Musteri("", "Bos No")));

    auto h1 = std::make_shared<VadesizHesap>("TR01", Para(50000), Para(10000));
    auto h2 = std::make_shared<VadesizHesap>("TR02", Para(10000), Para(0));
    auto h3 = std::make_shared<VadeliHesap>("TR03", Para(100000), Tarih{2027, 5, 1}, 24.0);
    assert(b.hesapEkle(h1));
    assert(b.hesapEkle(h2));
    assert(b.hesapEkle(h3));
    assert(!b.hesapEkle(nullptr));
    assert(!b.hesapEkle(std::make_shared<VadesizHesap>("TR01", Para(0), Para(0))));

    // Ortak hesap baglama ve sahip listesi
    assert(b.musteriyeHesapBagla("M1", "TR01"));
    assert(b.musteriyeHesapBagla("M2", "TR01"));
    assert(!b.musteriyeHesapBagla("YOK", "TR01"));
    assert((b.hesapSahipleri("TR01") == std::vector<std::string>{"Ayse Yilmaz", "Mehmet Kaya"}));

    // Basarili havale
    assert(b.havale("TR01", "TR02", Para(20000)));
    assert(h1->bakiye() == Para(30000));
    assert(h2->bakiye() == Para(30000));
    assert(h1->gunluk().boyut() == 1);
    assert(h2->gunluk().boyut() == 1);

    // Yetersiz bakiyeli havale (ek hesap dahil asim) -> iki hesap ve gunluk degismez
    assert(!b.havale("TR01", "TR02", Para(40001)));
    assert(h1->bakiye() == Para(30000));
    assert(h2->bakiye() == Para(30000));
    assert(h1->gunluk().boyut() == 1);
    assert(h2->gunluk().boyut() == 1);

    // Ayni hesaba ve sifir/negatif tutarli havale reddi
    assert(!b.havale("TR01", "TR01", Para(1000)));
    assert(!b.havale("TR01", "TR02", Para(0)));
    assert(!b.havale("TR01", "TR02", Para(-500)));

    // Vadesi dolmamis vadeli hesaptan havale reddi
    assert(!b.havale("TR03", "TR02", Para(5000)));
    assert(h3->bakiye() == Para(100000));
    assert(h2->bakiye() == Para(30000));
}

void testTakvimVeOrnekVeri() {
    using banka::Banka;
    using banka::Para;
    using banka::Tarih;

    Banka b;
    assert(b.bugun() == (Tarih{2026, 11, 30}));
    assert(b.aySonunuIslet() == 0); // bos bankada ay sonu sinir durumu
    assert(b.bugun() == (Tarih{2026, 12, 31}));

    Banka ornek;
    assert(ornek.ornekVeriEkle());
    assert(!ornek.ornekVeriEkle()); // ikinci kez yukleme reddedilir
    assert(ornek.bugun() == (Tarih{2026, 11, 30}));
    assert((ornek.hesapSahipleri("TR0001") == std::vector<std::string>{"Ayse Yilmaz", "Mehmet Kaya"}));
    assert(ornek.hesapBul("TR0001")->bakiye() == Para(125000));
    assert(ornek.hesapBul("TR0002")->bakiye() == Para(1000000));
    assert(ornek.hesapBul("TR0003")->bakiye() == Para(-100000));
    assert(!ornek.paraCek("TR0002", Para(50000))); // vade dolmadan cekim yok

    assert(ornek.aySonunuIslet() == 3);
    assert(ornek.bugun() == (Tarih{2026, 12, 31}));
    assert(ornek.hesapBul("TR0001")->bakiye() == Para(124500)); // 5,00 TL aylik ucret
    assert(ornek.hesapBul("TR0002")->bakiye() == Para(1020000)); // aylik %2 faiz = 200,00 TL
    assert(ornek.hesapBul("TR0003")->bakiye() == Para(-103500)); // %3.5 gecikme = 35,00 TL
}

void testHashTablosuE1() {
    using banka::Banka;
    using banka::HashTablosu;
    using banka::Para;
    using banka::VadesizHesap;

    // Bos tablo sinir durumlari
    HashTablosu<std::string, int> tablo(4);
    assert(tablo.bosMu());
    assert(tablo.boyut() == 0);
    assert(tablo.bul("yok") == nullptr);
    assert(!tablo.sil("yok"));

    // Ekleme, guncelleme ve silme
    tablo.ekle("A", 1);
    tablo.ekle("A", 99);
    assert(tablo.boyut() == 1);
    assert(*tablo.bul("A") == 99);
    assert(tablo.sil("A"));
    assert(!tablo.icerirMi("A"));

    // Cakisma ve otomatik yeniden karma (120 kayit)
    for (int i = 0; i < 120; ++i) {
        tablo.ekle("K" + std::to_string(i), i * 10);
    }
    assert(tablo.boyut() == 120);
    assert(tablo.kovaSayisi() > 4);
    for (int i = 0; i < 120; ++i) {
        const int* v = tablo.bul("K" + std::to_string(i));
        assert(v != nullptr && *v == i * 10);
    }

    // Banka uzerinde O(1) erisim ve derin kopya dogrulamasi
    Banka b;
    for (int i = 0; i < 50; ++i) {
        const std::string no = "TR" + std::to_string(1000 + i);
        assert(b.hesapEkle(std::make_shared<VadesizHesap>(no, Para(i * 100), Para(0))));
    }
    assert(b.hesapBul("TR1042") != nullptr);
    assert(b.hesapBul("TR1042")->bakiye() == Para(4200));
    assert(b.hesapBul("TR9999") == nullptr);
}

void testIstisnalarVeGucluGarantiE2() {
    using banka::Banka;
    using banka::BankaHatasi;
    using banka::HesapBulunamadi;
    using banka::Para;
    using banka::VadeDolmadi;
    using banka::YetersizBakiye;

    Banka b;
    assert(b.ornekVeriEkle());

    const Para tr1Once = b.hesapBul("TR0001")->bakiye();
    const std::size_t tr1GunlukOnce = b.hesapBul("TR0001")->gunluk().boyut();
    const Para tr2Once = b.hesapBul("TR0002")->bakiye();
    const std::size_t tr2GunlukOnce = b.hesapBul("TR0002")->gunluk().boyut();

    // HesapBulunamadi
    bool yakalandi = false;
    try {
        b.havaleGuvenli("YOK", "TR0001", Para(100));
    } catch (const HesapBulunamadi&) {
        yakalandi = true;
    }
    assert(yakalandi);

    // YetersizBakiye + guclu garanti (iki bakiye ve gunlukler degismez)
    yakalandi = false;
    try {
        b.havaleGuvenli("TR0001", "TR0002", Para(500000));
    } catch (const YetersizBakiye&) {
        yakalandi = true;
    }
    assert(yakalandi);
    assert(b.hesapBul("TR0001")->bakiye() == tr1Once);
    assert(b.hesapBul("TR0001")->gunluk().boyut() == tr1GunlukOnce);
    assert(b.hesapBul("TR0002")->bakiye() == tr2Once);
    assert(b.hesapBul("TR0002")->gunluk().boyut() == tr2GunlukOnce);

    // VadeDolmadi + guclu garanti
    yakalandi = false;
    try {
        b.havaleGuvenli("TR0002", "TR0001", Para(50000));
    } catch (const VadeDolmadi&) {
        yakalandi = true;
    }
    assert(yakalandi);
    assert(b.hesapBul("TR0001")->bakiye() == tr1Once);
    assert(b.hesapBul("TR0001")->gunluk().boyut() == tr1GunlukOnce);
    assert(b.hesapBul("TR0002")->bakiye() == tr2Once);
    assert(b.hesapBul("TR0002")->gunluk().boyut() == tr2GunlukOnce);

    // Ayni hesap / negatif tutar -> BankaHatasi
    yakalandi = false;
    try {
        b.havaleGuvenli("TR0001", "TR0001", Para(100));
    } catch (const BankaHatasi&) {
        yakalandi = true;
    }
    assert(yakalandi);
}

void testObekE3() {
    using banka::Banka;
    using banka::Obek;
    using banka::Para;
    using banka::VadesizHesap;

    // Bos obek sinir durumlari
    Obek<int> obek;
    assert(obek.bosMu());
    assert(!obek.cikar());
    bool istisna = false;
    try {
        (void)obek.tepe();
    } catch (const std::out_of_range&) {
        istisna = true;
    }
    assert(istisna);

    // Tek eleman ve tekrarlayan degerler
    obek.ekle(7);
    assert(obek.boyut() == 1 && obek.tepe() == 7);
    assert(obek.cikar() && obek.bosMu());

    for (int x : {5, 1, 9, 9, 3, 7, 2}) {
        obek.ekle(x);
    }
    std::vector<int> sirali;
    while (!obek.bosMu()) {
        sirali.push_back(obek.tepe());
        assert(obek.cikar());
    }
    assert((sirali == std::vector<int>{9, 9, 7, 5, 3, 2, 1}));

    // Banka: 15 islem arasindan en buyuk 10 islem
    Banka b;
    assert(b.enBuyukIslemler(10).empty()); // bos banka sinir durumu
    assert(b.hesapEkle(std::make_shared<VadesizHesap>("TR1", Para(0), Para(0))));
    for (int i = 1; i <= 15; ++i) {
        assert(b.paraYatir("TR1", Para(i * 1000)));
    }
    const auto top10 = b.enBuyukIslemler(10);
    assert(top10.size() == 10);
    assert(top10.front().islem.tutar == Para(15000));
    assert(top10.back().islem.tutar == Para(6000));
    for (std::size_t i = 1; i < top10.size(); ++i) {
        assert(top10[i - 1].islem.tutar >= top10[i].islem.tutar);
    }
}

void testIkiliAramaAgaciE4() {
    using banka::Banka;
    using banka::IkiliAramaAgaci;
    using banka::Musteri;

    // Bos agac sinir durumlari
    IkiliAramaAgaci<int> agac;
    assert(agac.bosMu());
    assert(agac.boyut() == 0);
    assert(!agac.icerirMi(10));
    assert(agac.icSiraListe().empty());

    // Tek dugum
    assert(agac.ekle(20));
    assert(!agac.ekle(20)); // mukerrer reddi
    assert(agac.boyut() == 1);
    assert(agac.icerirMi(20));

    // Ters sirali ve karisik ekleme + ic sira gezinme
    for (int x : {15, 10, 5, 30, 25}) {
        assert(agac.ekle(x));
    }
    assert((agac.icSiraListe() == std::vector<int>{5, 10, 15, 20, 25, 30}));

    // Banka alfabetik musteri dizini (ayni ada sahip iki musteri dahil)
    Banka b;
    assert(b.alfabetikMusteriDizini().empty());
    assert(b.musteriEkle(Musteri("M3", "Zeynep Demir")));
    assert(b.musteriEkle(Musteri("M1", "Ayse Yilmaz")));
    assert(b.musteriEkle(Musteri("M2", "Mehmet Kaya")));
    assert(b.musteriEkle(Musteri("M4", "Ayse Yilmaz")));

    const auto dizin = b.alfabetikMusteriDizini();
    assert(dizin.size() == 4);
    assert(dizin[0]->ad() == "Ayse Yilmaz" && dizin[0]->no() == "M1");
    assert(dizin[1]->ad() == "Ayse Yilmaz" && dizin[1]->no() == "M4");
    assert(dizin[2]->ad() == "Mehmet Kaya");
    assert(dizin[3]->ad() == "Zeynep Demir");
}

void testAlgoritmalarE5() {
    using banka::Banka;
    using banka::Para;

    // Bos ve tek elemanli kap sinir durumlari
    const std::vector<int> bos;
    assert(banka::filtrele(bos, [](int x) { return x > 0; }).empty());
    assert(banka::topla(bos, 0) == 0);
    std::vector<int> bosSirala;
    banka::sirala(bosSirala);
    assert(bosSirala.empty());

    std::vector<int> tek{42};
    banka::sirala(tek);
    assert((tek == std::vector<int>{42}));

    // filtrele, topla, sirala
    const std::vector<int> sayilar{5, -2, 9, 0, -7, 3};
    assert((banka::filtrele(sayilar, [](int x) { return x < 0; }) == std::vector<int>{-2, -7}));
    assert(banka::topla(sayilar, 0) == 8);

    std::vector<int> sirali = sayilar;
    banka::sirala(sirali);
    assert((sirali == std::vector<int>{-7, -2, 0, 3, 5, 9}));

    // Banka raporlari
    Banka b;
    assert(b.ornekVeriEkle());

    const auto eksiler = b.eksiBakiyeliHesaplar();
    assert(eksiler.size() == 1 && eksiler[0]->no() == "TR0003");
    assert(b.toplamMevduat() == Para(1125000)); // 1250 + 10000 TL

    const auto azalan = b.bakiyeyeGoreSiraliHesaplar(true);
    assert(azalan.size() == 3);
    assert(azalan[0]->no() == "TR0002");
    assert(azalan[1]->no() == "TR0001");
    assert(azalan[2]->no() == "TR0003");

    const auto artan = b.bakiyeyeGoreSiraliHesaplar(false);
    assert(artan[0]->no() == "TR0003");
    assert(artan[2]->no() == "TR0002");
}

void testDosyaAkislariE6() {
    using banka::Banka;
    using banka::Para;

    const std::string dosyaYolu = "kumbarabank_test_e6.txt";
    std::filesystem::remove(dosyaYolu);

    Banka kaynak;
    assert(kaynak.ornekVeriEkle());
    assert(kaynak.dosyayaKaydet(dosyaYolu));

    // Ortak hesap dosyada yalnizca BIR KEZ yazilmis olmali
    std::ifstream okuma(dosyaYolu);
    assert(okuma.is_open());
    int ortakHesapSatiriSayisi = 0;
    std::string satir;
    while (std::getline(okuma, satir)) {
        if (satir.rfind("HESAP;VADESIZ;TR0001;", 0) == 0) {
            ++ortakHesapSatiriSayisi;
        }
    }
    okuma.close();
    assert(ortakHesapSatiriSayisi == 1);

    // Yeni bir Banka'ya yukle
    Banka yuklenen;
    assert(yuklenen.dosyadanYukle(dosyaYolu));
    assert(yuklenen.bugun() == kaynak.bugun());
    assert(yuklenen.hesaplar().size() == 3);
    assert(yuklenen.musteriler().size() == 3);
    assert(yuklenen.hesapBul("TR0001")->bakiye() == Para(125000));
    assert(yuklenen.hesapBul("TR0001")->gunluk().boyut() == 2);
    assert(yuklenen.hesapBul("TR0002")->bakiye() == Para(1000000));
    assert(yuklenen.hesapBul("TR0003")->bakiye() == Para(-100000));

    // Ortak hesap iki musteride AYNI shared_ptr nesnesi olmali
    auto* m1 = yuklenen.musteriBul("M001");
    auto* m2 = yuklenen.musteriBul("M002");
    assert(m1 != nullptr && m2 != nullptr);
    assert(&m1->hesap(0) == &m2->hesap(0));
    assert(m1->hesap(0).paraYatir(Para(50000)));
    assert(m2->hesap(0).bakiye() == Para(175000));

    // Olmayan dosya sinir durumu (mevcut durum bozulmaz)
    assert(!yuklenen.dosyadanYukle("olmayan_dosya_xyz.txt"));
    assert(yuklenen.hesapBul("TR0001")->bakiye() == Para(175000));

    std::filesystem::remove(dosyaYolu);
}

} // namespace

int main() {
    assert(banka::projeAdi() == "KumbaraBank");
    testPara();
    testTarih();
    testHesapTabani();
    testHesapTurleri();
    testMusteriVeOrtakHesap();
    testKuyrukVeGunluk();
    testBankaVeHavale();
    testTakvimVeOrnekVeri();
    testHashTablosuE1();
    testIstisnalarVeGucluGarantiE2();
    testObekE3();
    testIkiliAramaAgaciE4();
    testAlgoritmalarE5();
    testDosyaAkislariE6();
    std::cout << "Tum testler gecti.\n";
    return 0;
}
