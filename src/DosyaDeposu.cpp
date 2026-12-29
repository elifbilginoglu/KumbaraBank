#include "DosyaDeposu.hpp"
#include "Banka.hpp"
#include "Islem.hpp"
#include "KrediKartiHesabi.hpp"
#include "Musteri.hpp"
#include "Para.hpp"
#include "Tarih.hpp"
#include "VadeliHesap.hpp"
#include "VadesizHesap.hpp"

#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace banka {

namespace {

std::vector<std::string> parcala(const std::string& satir, char ayrac) {
    std::vector<std::string> parcalar;
    std::istringstream iss(satir);
    std::string parca;
    while (std::getline(iss, parca, ayrac)) {
        parcalar.push_back(parca);
    }
    if (!satir.empty() && satir.back() == ayrac) {
        parcalar.emplace_back();
    }
    return parcalar;
}

bool tamSayiOku(const std::string& metin, int& sonuc) {
    try {
        std::size_t islenen = 0;
        const int deger = std::stoi(metin, &islenen);
        if (islenen != metin.size()) {
            return false;
        }
        sonuc = deger;
        return true;
    } catch (...) {
        return false;
    }
}

bool uzunTamSayiOku(const std::string& metin, long long& sonuc) {
    try {
        std::size_t islenen = 0;
        const long long deger = std::stoll(metin, &islenen);
        if (islenen != metin.size()) {
            return false;
        }
        sonuc = deger;
        return true;
    } catch (...) {
        return false;
    }
}

bool ondalikOku(const std::string& metin, double& sonuc) {
    try {
        std::size_t islenen = 0;
        const double deger = std::stod(metin, &islenen);
        if (islenen != metin.size()) {
            return false;
        }
        sonuc = deger;
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace

bool DosyaDeposu::kaydet(const Banka& banka, const std::string& dosyaYolu) {
    std::ofstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        return false;
    }

    const Tarih t = banka.bugun();
    dosya << "TARIH;" << t.yil << ';' << t.ay << ';' << t.gun << '\n';
    dosya << std::setprecision(10);

    // Her hesap dosyaya yalnizca bir kez yazilir (ortak hesaplar dahil).
    for (const auto& h : banka.hesaplar()) {
        if (const auto* vadesiz = dynamic_cast<const VadesizHesap*>(h.get())) {
            dosya << "HESAP;VADESIZ;" << vadesiz->no() << ';'
                  << vadesiz->bakiye().kurus() << ';'
                  << vadesiz->ekHesapLimiti().kurus() << ';'
                  << vadesiz->aylikUcret().kurus() << '\n';
        } else if (const auto* vadeli = dynamic_cast<const VadeliHesap*>(h.get())) {
            const Tarih v = vadeli->vadeTarihi();
            dosya << "HESAP;VADELI;" << vadeli->no() << ';'
                  << vadeli->bakiye().kurus() << ';'
                  << v.yil << ';' << v.ay << ';' << v.gun << ';'
                  << vadeli->yillikFaizOrani() << '\n';
        } else if (const auto* kart = dynamic_cast<const KrediKartiHesabi*>(h.get())) {
            dosya << "HESAP;KREDI;" << kart->no() << ';'
                  << kart->bakiye().kurus() << ';'
                  << kart->limit().kurus() << ';'
                  << kart->gecikmeFaizOrani() << '\n';
        }
    }

    for (const auto& h : banka.hesaplar()) {
        for (const auto& islem : h->gunluk()) {
            dosya << "ISLEM;" << h->no() << ';'
                  << islemTuruMetni(islem.tur) << ';'
                  << islem.tutar.kurus() << ';'
                  << islem.sonrakiBakiye.kurus() << ';'
                  << islem.tarih.yil << ';'
                  << islem.tarih.ay << ';'
                  << islem.tarih.gun << '\n';
        }
    }

    for (const auto& m : banka.musteriler()) {
        dosya << "MUSTERI;" << m.no() << ';' << m.ad() << ';';
        const auto& bagliHesaplar = m.hesaplar();
        for (std::size_t i = 0; i < bagliHesaplar.size(); ++i) {
            if (i > 0) {
                dosya << ',';
            }
            dosya << bagliHesaplar[i]->no();
        }
        dosya << '\n';
    }

    return dosya.good();
}

bool DosyaDeposu::yukle(Banka& banka, const std::string& dosyaYolu) {
    std::ifstream dosya(dosyaYolu);
    if (!dosya.is_open()) {
        return false;
    }

    Banka gecici;
    Tarih yuklenenTarih = gecici.bugun();

    struct MusteriBaglanti {
        std::string musteriNo;
        std::string ad;
        std::vector<std::string> hesapNolari;
    };
    struct IslemKaydi {
        std::string hesapNo;
        Islem islem;
    };

    std::vector<IslemKaydi> islemler;
    std::vector<MusteriBaglanti> musteriBaglantilari;

    std::string satir;
    while (std::getline(dosya, satir)) {
        if (!satir.empty() && satir.back() == '\r') {
            satir.pop_back();
        }
        if (satir.empty()) {
            continue;
        }
        const auto p = parcala(satir, ';');
        if (p.empty()) {
            return false;
        }

        if (p[0] == "TARIH") {
            if (p.size() != 4) {
                return false;
            }
            Tarih aday{};
            if (!tamSayiOku(p[1], aday.yil) ||
                !tamSayiOku(p[2], aday.ay) ||
                !tamSayiOku(p[3], aday.gun) ||
                !aday.gecerliMi()) {
                return false;
            }
            yuklenenTarih = aday;
        } else if (p[0] == "HESAP") {
            if (p.size() < 3) {
                return false;
            }
            if (p[1] == "VADESIZ" && p.size() == 6) {
                long long bakiye = 0;
                long long ekLimit = 0;
                long long ucret = 0;
                if (!uzunTamSayiOku(p[3], bakiye) ||
                    !uzunTamSayiOku(p[4], ekLimit) ||
                    !uzunTamSayiOku(p[5], ucret)) {
                    return false;
                }
                if (!gecici.hesapEkle(std::make_shared<VadesizHesap>(
                        p[2], Para(bakiye), Para(ekLimit), Para(ucret)))) {
                    return false;
                }
            } else if (p[1] == "VADELI" && p.size() == 8) {
                long long bakiye = 0;
                Tarih vade{};
                double faiz = 0.0;
                if (!uzunTamSayiOku(p[3], bakiye) ||
                    !tamSayiOku(p[4], vade.yil) ||
                    !tamSayiOku(p[5], vade.ay) ||
                    !tamSayiOku(p[6], vade.gun) ||
                    !vade.gecerliMi() ||
                    !ondalikOku(p[7], faiz)) {
                    return false;
                }
                if (!gecici.hesapEkle(std::make_shared<VadeliHesap>(
                        p[2], Para(bakiye), vade, faiz))) {
                    return false;
                }
            } else if (p[1] == "KREDI" && p.size() == 6) {
                long long bakiye = 0;
                long long limit = 0;
                double gecikme = 0.0;
                if (!uzunTamSayiOku(p[3], bakiye) ||
                    !uzunTamSayiOku(p[4], limit) ||
                    !ondalikOku(p[5], gecikme)) {
                    return false;
                }
                if (!gecici.hesapEkle(std::make_shared<KrediKartiHesabi>(
                        p[2], Para(limit), gecikme, Para(bakiye)))) {
                    return false;
                }
            } else {
                return false;
            }
        } else if (p[0] == "ISLEM") {
            if (p.size() != 8) {
                return false;
            }
            IslemTuru tur = IslemTuru::Yatirma;
            long long tutar = 0;
            long long sonraki = 0;
            Tarih tarih{};
            if (!islemTuruOku(p[2], tur) ||
                !uzunTamSayiOku(p[3], tutar) ||
                !uzunTamSayiOku(p[4], sonraki) ||
                !tamSayiOku(p[5], tarih.yil) ||
                !tamSayiOku(p[6], tarih.ay) ||
                !tamSayiOku(p[7], tarih.gun) ||
                !tarih.gecerliMi()) {
                return false;
            }
            islemler.push_back(IslemKaydi{p[1], Islem{tur, Para(tutar), Para(sonraki), tarih}});
        } else if (p[0] == "MUSTERI") {
            if (p.size() != 4) {
                return false;
            }
            MusteriBaglanti mb;
            mb.musteriNo = p[1];
            mb.ad = p[2];
            if (!p[3].empty()) {
                mb.hesapNolari = parcala(p[3], ',');
            }
            musteriBaglantilari.push_back(std::move(mb));
        } else {
            return false;
        }
    }

    // Once tum hesaplar kuruldu; simdi islemler eklenir.
    for (const auto& kayit : islemler) {
        Hesap* h = gecici.hesapBul(kayit.hesapNo);
        if (h == nullptr) {
            return false;
        }
        h->islemKaydet(kayit.islem);
    }

    // Ardindan musteriler kurulup mevcut shared_ptr<Hesap> nesnelerine baglanir.
    for (const auto& mb : musteriBaglantilari) {
        if (!gecici.musteriEkle(Musteri(mb.musteriNo, mb.ad))) {
            return false;
        }
        for (const auto& hesapNo : mb.hesapNolari) {
            if (!gecici.musteriyeHesapBagla(mb.musteriNo, hesapNo)) {
                return false;
            }
        }
    }

    gecici.tarihAyarla(yuklenenTarih);
    banka = std::move(gecici);
    return true;
}

} // namespace banka
