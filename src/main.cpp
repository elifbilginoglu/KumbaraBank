#include "Banka.hpp"
#include "BankaHatalari.hpp"
#include "KrediKartiHesabi.hpp"
#include "Musteri.hpp"
#include "Para.hpp"
#include "Tarih.hpp"
#include "VadeliHesap.hpp"
#include "VadesizHesap.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <string>

namespace {

void satirTemizle() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool menuSecimiOku(int& secim) {
    while (!(std::cin >> secim)) {
        if (std::cin.eof()) {
            return false;
        }
        std::cin.clear();
        satirTemizle();
        std::cout << "Lutfen bir sayi girin: ";
    }
    satirTemizle();
    return true;
}

bool satirOku(const std::string& istem, std::string& deger) {
    std::cout << istem;
    if (!std::getline(std::cin, deger)) {
        return false;
    }
    return true;
}

bool paraOku(const std::string& istem, banka::Para& sonuc) {
    double tl = 0.0;
    std::cout << istem;
    while (!(std::cin >> tl)) {
        if (std::cin.eof()) {
            return false;
        }
        std::cin.clear();
        satirTemizle();
        std::cout << "Gecersiz tutar. Tekrar girin: ";
    }
    satirTemizle();
    sonuc = banka::Para(std::llround(tl * 100.0));
    return true;
}

bool oranOku(const std::string& istem, double& oran) {
    std::cout << istem;
    while (!(std::cin >> oran)) {
        if (std::cin.eof()) {
            return false;
        }
        std::cin.clear();
        satirTemizle();
        std::cout << "Gecersiz oran. Tekrar girin: ";
    }
    satirTemizle();
    return true;
}

bool tarihOku(const std::string& istem, banka::Tarih& tarih) {
    std::cout << istem;
    while (!(std::cin >> tarih)) {
        if (std::cin.eof()) {
            return false;
        }
        std::cin.clear();
        satirTemizle();
        std::cout << "Gecersiz tarih (YYYY AA GG). Tekrar girin: ";
    }
    satirTemizle();
    return true;
}

void hesapOzetiGoster(const banka::Banka& banka) {
    std::string hesapNo;
    if (!satirOku("Hesap no: ", hesapNo)) {
        return;
    }
    const banka::Hesap* h = banka.hesapBul(hesapNo);
    if (h == nullptr) {
        std::cout << "Hesap bulunamadi: " << hesapNo << '\n';
        return;
    }
    std::cout << *h << '\n';

    const auto sahipler = banka.hesapSahipleri(hesapNo);
    std::cout << "Sahipler: ";
    if (sahipler.empty()) {
        std::cout << "(yok)";
    } else {
        for (std::size_t i = 0; i < sahipler.size(); ++i) {
            if (i > 0) {
                std::cout << ", ";
            }
            std::cout << sahipler[i];
        }
    }
    std::cout << "\nSon islemler (eskiden yeniye):\n";
    if (h->gunluk().bosMu()) {
        std::cout << "  (kayit yok)\n";
    } else {
        for (const auto& islem : h->gunluk()) {
            std::cout << "  " << islem << '\n';
        }
    }
}

void hesapAc(banka::Banka& banka) {
    int tur = 0;
    std::cout << "Hesap turu (1: Vadesiz, 2: Vadeli, 3: Kredi Karti): ";
    if (!menuSecimiOku(tur)) {
        return;
    }
    std::string musteriNo;
    std::string hesapNo;
    if (!satirOku("Musteri no: ", musteriNo) || !satirOku("Hesap no: ", hesapNo)) {
        return;
    }
    if (banka.musteriBul(musteriNo) == nullptr) {
        std::cout << "Musteri bulunamadi.\n";
        return;
    }

    std::shared_ptr<banka::Hesap> yeniHesap;
    if (tur == 1) {
        banka::Para bakiye{};
        banka::Para ekLimit{};
        if (!paraOku("Baslangic bakiye (TL): ", bakiye) ||
            !paraOku("Ek hesap limiti (TL): ", ekLimit)) {
            return;
        }
        yeniHesap = std::make_shared<banka::VadesizHesap>(hesapNo, bakiye, ekLimit);
    } else if (tur == 2) {
        banka::Para bakiye{};
        banka::Tarih vade{};
        double faiz = 0.0;
        if (!paraOku("Baslangic bakiye (TL): ", bakiye) ||
            !tarihOku("Vade tarihi (YYYY AA GG): ", vade) ||
            !oranOku("Yillik faiz orani (%): ", faiz)) {
            return;
        }
        yeniHesap = std::make_shared<banka::VadeliHesap>(hesapNo, bakiye, vade, faiz);
    } else if (tur == 3) {
        banka::Para limit{};
        double gecikme = 0.0;
        if (!paraOku("Kart limiti (TL): ", limit) ||
            !oranOku("Aylik gecikme faiz orani (%): ", gecikme)) {
            return;
        }
        yeniHesap = std::make_shared<banka::KrediKartiHesabi>(hesapNo, limit, gecikme);
    } else {
        std::cout << "Gecersiz hesap turu.\n";
        return;
    }

    if (!banka.hesapEkle(yeniHesap) || !banka.musteriyeHesapBagla(musteriNo, hesapNo)) {
        std::cout << "Hesap acilamadi (numara bos veya zaten mevcut olabilir).\n";
        return;
    }
    std::cout << "Hesap acildi: " << *yeniHesap << '\n';
}

void raporlariGoster(const banka::Banka& banka) {
    std::cout << "\n--- Raporlar ---\n"
              << "1) En buyuk 10 islem\n"
              << "2) Alfabetik musteri dizini\n"
              << "3) Eksi bakiyeli hesaplar\n"
              << "4) Toplam mevduat\n"
              << "5) Bakiyeye gore sirali hesaplar\n"
              << "Seciminiz: ";
    int alt = 0;
    if (!menuSecimiOku(alt)) {
        return;
    }
    if (alt == 1) {
        const auto liste = banka.enBuyukIslemler(10);
        if (liste.empty()) {
            std::cout << "  (kayitli islem yok)\n";
            return;
        }
        std::cout << "En buyuk islemler:\n";
        for (std::size_t i = 0; i < liste.size(); ++i) {
            std::cout << "  " << (i + 1) << ". [" << liste[i].hesapNo << "] "
                      << liste[i].islem << '\n';
        }
    } else if (alt == 2) {
        const auto dizin = banka.alfabetikMusteriDizini();
        if (dizin.empty()) {
            std::cout << "  (kayitli musteri yok)\n";
            return;
        }
        std::cout << "Alfabetik musteri dizini:\n";
        for (const auto* m : dizin) {
            std::cout << "  " << m->ad() << " (" << m->no() << ")\n";
        }
    } else if (alt == 3) {
        const auto eksi = banka.eksiBakiyeliHesaplar();
        if (eksi.empty()) {
            std::cout << "  (eksi bakiyeli hesap yok)\n";
            return;
        }
        std::cout << "Eksi bakiyeli hesaplar:\n";
        for (const auto& h : eksi) {
            std::cout << "  " << *h << '\n';
        }
    } else if (alt == 4) {
        std::cout << "Toplam mevduat: " << banka.toplamMevduat() << '\n';
    } else if (alt == 5) {
        const auto sirali = banka.bakiyeyeGoreSiraliHesaplar(true);
        if (sirali.empty()) {
            std::cout << "  (hesap yok)\n";
            return;
        }
        std::cout << "Bakiyeye gore sirali hesaplar (azalan):\n";
        for (const auto& h : sirali) {
            std::cout << "  " << *h << '\n';
        }
    } else {
        std::cout << "Gecersiz rapor secimi.\n";
    }
}

} // namespace

int main() {
    banka::Banka banka;
    int secim = -1;

    while (secim != 0) {
        std::cout << "\n====== KumbaraBank ====== (simulasyon tarihi: "
                  << banka.bugun() << ")\n"
                  << "1) Musteri ekle   2) Hesap ac         3) Ortak hesaba ortak ekle\n"
                  << "4) Para yatir     5) Para cek         6) Havale\n"
                  << "7) Hesap ozeti    8) Ay sonunu islet  9) Ornek veri yukle\n"
                  << "10) Raporlar      11) Dosyaya kaydet   12) Dosyadan yukle\n"
                  << "0) Cikis\n"
                  << "Seciminiz: ";

        if (!menuSecimiOku(secim)) {
            break;
        }

        switch (secim) {
            case 1: {
                std::string no;
                std::string ad;
                if (satirOku("Musteri no: ", no) && satirOku("Ad Soyad: ", ad)) {
                    if (banka.musteriEkle(banka::Musteri(no, ad))) {
                        std::cout << "Musteri eklendi.\n";
                    } else {
                        std::cout << "Musteri eklenemedi (bos alan veya mukerrer no).\n";
                    }
                }
                break;
            }
            case 2:
                hesapAc(banka);
                break;
            case 3: {
                std::string musteriNo;
                std::string hesapNo;
                if (satirOku("Ortak eklenecek musteri no: ", musteriNo) &&
                    satirOku("Hesap no: ", hesapNo)) {
                    if (banka.musteriyeHesapBagla(musteriNo, hesapNo)) {
                        std::cout << "Ortak eklendi.\n";
                    } else {
                        std::cout << "Ortak eklenemedi (bilgileri kontrol edin).\n";
                    }
                }
                break;
            }
            case 4: {
                std::string hesapNo;
                banka::Para tutar{};
                if (satirOku("Hesap no: ", hesapNo) && paraOku("Tutar (TL): ", tutar)) {
                    try {
                        banka.paraYatirGuvenli(hesapNo, tutar);
                        std::cout << "Para yatirildi.\n";
                    } catch (const banka::BankaHatasi& e) {
                        std::cout << "Hata: " << e.what() << '\n';
                    }
                }
                break;
            }
            case 5: {
                std::string hesapNo;
                banka::Para tutar{};
                if (satirOku("Hesap no: ", hesapNo) && paraOku("Tutar (TL): ", tutar)) {
                    try {
                        banka.paraCekGuvenli(hesapNo, tutar);
                        std::cout << "Para cekildi.\n";
                    } catch (const banka::BankaHatasi& e) {
                        std::cout << "Hata: " << e.what() << '\n';
                    }
                }
                break;
            }
            case 6: {
                std::string kaynak;
                std::string hedef;
                banka::Para tutar{};
                if (satirOku("Kaynak hesap no: ", kaynak) &&
                    satirOku("Hedef hesap no: ", hedef) &&
                    paraOku("Tutar (TL): ", tutar)) {
                    try {
                        banka.havaleGuvenli(kaynak, hedef, tutar);
                        std::cout << "Havale tamamlandi.\n";
                    } catch (const banka::BankaHatasi& e) {
                        std::cout << "Hata: " << e.what() << " (hicbir hesap degismedi)\n";
                    }
                }
                break;
            }
            case 7:
                hesapOzetiGoster(banka);
                break;
            case 8: {
                const std::size_t adet = banka.aySonunuIslet();
                std::cout << "Ay sonu islendi (yeni tarih " << banka.bugun()
                          << "): " << adet << " hesap guncellendi.\n";
                break;
            }
            case 9:
                if (banka.ornekVeriEkle()) {
                    std::cout << "Ornek veriler yuklendi.\n";
                } else {
                    std::cout << "Ornek veriler zaten yuklu.\n";
                }
                break;
            case 10:
                raporlariGoster(banka);
                break;
            case 11: {
                std::string yol;
                if (satirOku("Kayit dosya yolu (orn. veri.txt): ", yol)) {
                    if (banka.dosyayaKaydet(yol)) {
                        std::cout << "Veriler kaydedildi: " << yol << '\n';
                    } else {
                        std::cout << "Dosyaya kaydetme basarisiz.\n";
                    }
                }
                break;
            }
            case 12: {
                std::string yol;
                if (satirOku("Yuklenecek dosya yolu: ", yol)) {
                    if (banka.dosyadanYukle(yol)) {
                        std::cout << "Veriler yuklendi: " << yol << '\n';
                    } else {
                        std::cout << "Dosyadan yukleme basarisiz (mevcut durum korundu).\n";
                    }
                }
                break;
            }
            case 0:
                std::cout << "Cikiliyor...\n";
                break;
            default:
                std::cout << "Gecersiz secim.\n";
                break;
        }
    }

    return 0;
}
