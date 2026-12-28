#include "VadeliHesap.hpp"
#include "BankaHatalari.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace banka {

VadeliHesap::VadeliHesap(std::string no,
                         Para bakiye,
                         Tarih vadeTarihi,
                         double yillikFaizOrani)
    : Hesap(std::move(no), bakiye),
      vadeTarihi_(vadeTarihi),
      yillikFaizOrani_(yillikFaizOrani) {}

Tarih VadeliHesap::vadeTarihi() const noexcept {
    return vadeTarihi_;
}

double VadeliHesap::yillikFaizOrani() const noexcept {
    return yillikFaizOrani_;
}

void VadeliHesap::aySonu(const Tarih& bugun) {
    guncelTarih_ = bugun;
    if (bakiye_ > Para(0) && yillikFaizOrani_ > 0.0) {
        const Para faiz = bakiye_.yuzde(yillikFaizOrani_ / 12.0);
        if (faiz > Para(0)) {
            bakiye_ += faiz;
            islemKaydet(Islem{IslemTuru::Faiz, faiz, bakiye_, bugun});
        }
    }
}

std::string VadeliHesap::ozet() const {
    std::ostringstream oss;
    oss << "[Vadeli] " << no_ << " bakiye " << bakiye_
        << " (vade " << vadeTarihi_
        << ", yillik faiz %" << std::fixed << std::setprecision(1)
        << yillikFaizOrani_ << ")";
    return oss.str();
}

std::string VadeliHesap::turKodu() const {
    return "VADELI";
}

bool VadeliHesap::cekilebilirMi(Para tutar) const {
    return guncelTarih_ >= vadeTarihi_ && tutar <= bakiye_;
}

void VadeliHesap::cekimDogrula(Para tutar) const {
    if (guncelTarih_ < vadeTarihi_) {
        std::ostringstream oss;
        oss << "[Vadeli] " << no_
            << ": vade dolmadan cekim yapilamaz (vade " << vadeTarihi_ << ").";
        throw VadeDolmadi(oss.str());
    }
    if (tutar > bakiye_) {
        throw YetersizBakiye("[Vadeli] " + no_ + ": yetersiz bakiye.");
    }
}

} // namespace banka
