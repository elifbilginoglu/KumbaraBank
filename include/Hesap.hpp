#ifndef BANKA_HESAP_HPP
#define BANKA_HESAP_HPP

#include "Islem.hpp"
#include "Para.hpp"
#include "SinirliGunluk.hpp"
#include "Tarih.hpp"

#include <cstddef>
#include <iosfwd>
#include <string>

namespace banka {

class Hesap {
public:
    Hesap(std::string no, Para bakiye, std::size_t gunlukKapasitesi = 20);
    Hesap(const Hesap&) = delete;
    Hesap& operator=(const Hesap&) = delete;
    virtual ~Hesap() = default;

    const std::string& no() const noexcept;
    Para bakiye() const noexcept;
    Tarih guncelTarih() const noexcept;
    void tarihAyarla(const Tarih& tarih) noexcept;

    bool paraYatir(Para tutar);
    bool paraYatir(Para tutar, const Tarih& tarih, IslemTuru tur = IslemTuru::Yatirma);
    bool paraCek(Para tutar);
    bool paraCek(Para tutar, const Tarih& tarih, IslemTuru tur = IslemTuru::Cekme);
    void paraCekIstisnali(Para tutar, const Tarih& tarih, IslemTuru tur = IslemTuru::Cekme);

    const SinirliGunluk<Islem>& gunluk() const noexcept;
    void islemKaydet(const Islem& islem);

    virtual void aySonu(const Tarih& bugun) = 0;
    virtual std::string ozet() const = 0;
    virtual std::string turKodu() const = 0;

protected:
    virtual bool cekilebilirMi(Para tutar) const;
    virtual void cekimDogrula(Para tutar) const;

    std::string no_;
    Para bakiye_;
    Tarih guncelTarih_{2026, 11, 30};
    SinirliGunluk<Islem> gunluk_;
};

std::ostream& operator<<(std::ostream& os, const Hesap& h);

} // namespace banka

#endif // BANKA_HESAP_HPP
