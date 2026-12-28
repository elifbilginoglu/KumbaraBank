#include "Hesap.hpp"

#include <ostream>
#include <utility>

namespace banka {

Hesap::Hesap(std::string no, Para bakiye, std::size_t gunlukKapasitesi)
    : no_(std::move(no)), bakiye_(bakiye), gunluk_(gunlukKapasitesi) {}

const std::string& Hesap::no() const noexcept {
    return no_;
}

Para Hesap::bakiye() const noexcept {
    return bakiye_;
}

Tarih Hesap::guncelTarih() const noexcept {
    return guncelTarih_;
}

void Hesap::tarihAyarla(const Tarih& tarih) noexcept {
    guncelTarih_ = tarih;
}

bool Hesap::paraYatir(Para tutar) {
    return paraYatir(tutar, guncelTarih_, IslemTuru::Yatirma);
}

bool Hesap::paraYatir(Para tutar, const Tarih& tarih, IslemTuru tur) {
    if (tutar <= Para(0)) {
        return false;
    }
    guncelTarih_ = tarih;
    bakiye_ += tutar;
    islemKaydet(Islem{tur, tutar, bakiye_, tarih});
    return true;
}

bool Hesap::paraCek(Para tutar) {
    return paraCek(tutar, guncelTarih_, IslemTuru::Cekme);
}

bool Hesap::paraCek(Para tutar, const Tarih& tarih, IslemTuru tur) {
    const Tarih eskiTarih = guncelTarih_;
    guncelTarih_ = tarih;
    if (tutar <= Para(0) || !cekilebilirMi(tutar)) {
        guncelTarih_ = eskiTarih;
        return false;
    }
    bakiye_ -= tutar;
    islemKaydet(Islem{tur, tutar, bakiye_, tarih});
    return true;
}

const SinirliGunluk<Islem>& Hesap::gunluk() const noexcept {
    return gunluk_;
}

void Hesap::islemKaydet(const Islem& islem) {
    gunluk_.ekle(islem);
}

bool Hesap::cekilebilirMi(Para tutar) const {
    return tutar <= bakiye_;
}

std::ostream& operator<<(std::ostream& os, const Hesap& h) {
    return os << h.ozet();
}

} // namespace banka
