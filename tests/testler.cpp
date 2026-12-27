#include "kumbarabank.hpp"
#include "Hesap.hpp"
#include "Para.hpp"
#include "Tarih.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>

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

} // namespace

int main() {
    assert(banka::projeAdi() == "KumbaraBank");
    testPara();
    testTarih();
    testHesapTabani();
    std::cout << "Tum testler gecti.\n";
    return 0;
}
