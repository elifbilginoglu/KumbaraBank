#ifndef BANKA_BANKA_HPP
#define BANKA_BANKA_HPP

#include "HashTablosu.hpp"
#include "Hesap.hpp"
#include "Islem.hpp"
#include "Musteri.hpp"
#include "Para.hpp"
#include "Tarih.hpp"

#include <memory>
#include <string>
#include <vector>

namespace banka {

class Banka {
public:
    struct IslemRaporu {
        std::string hesapNo;
        Islem islem;
    };

    Banka() = default;

    bool musteriEkle(Musteri m);
    Musteri* musteriBul(const std::string& no) noexcept;
    const Musteri* musteriBul(const std::string& no) const noexcept;

    bool hesapEkle(std::shared_ptr<Hesap> hesap);
    bool musteriyeHesapBagla(const std::string& musteriNo, const std::string& hesapNo);
    Hesap* hesapBul(const std::string& hesapNo) noexcept;
    const Hesap* hesapBul(const std::string& hesapNo) const noexcept;
    std::vector<std::string> hesapSahipleri(const std::string& hesapNo) const;

    bool paraYatir(const std::string& hesapNo, Para tutar);
    bool paraCek(const std::string& hesapNo, Para tutar);
    bool havale(const std::string& kaynakNo, const std::string& hedefNo, Para tutar);

    void paraYatirGuvenli(const std::string& hesapNo, Para tutar);
    void paraCekGuvenli(const std::string& hesapNo, Para tutar);
    void havaleGuvenli(const std::string& kaynakNo, const std::string& hedefNo, Para tutar);

    Tarih bugun() const noexcept;
    void tarihAyarla(const Tarih& yeniTarih) noexcept;
    std::size_t aySonunuIslet();
    bool ornekVeriEkle();

    std::vector<IslemRaporu> enBuyukIslemler(std::size_t adet = 10) const;
    std::vector<const Musteri*> alfabetikMusteriDizini() const;
    std::vector<std::shared_ptr<Hesap>> eksiBakiyeliHesaplar() const;
    Para toplamMevduat() const;
    std::vector<std::shared_ptr<Hesap>> bakiyeyeGoreSiraliHesaplar(bool azalan = true) const;

    bool dosyayaKaydet(const std::string& dosyaYolu) const;
    bool dosyadanYukle(const std::string& dosyaYolu);

    const std::vector<std::shared_ptr<Hesap>>& hesaplar() const noexcept;
    const std::vector<Musteri>& musteriler() const noexcept;

private:
    std::vector<std::shared_ptr<Hesap>> hesaplar_;
    HashTablosu<std::string, Hesap*> hesapIndeksi_;
    std::vector<Musteri> musteriler_;
    Tarih bugun_{2026, 11, 30};
};

} // namespace banka

#endif // BANKA_BANKA_HPP
