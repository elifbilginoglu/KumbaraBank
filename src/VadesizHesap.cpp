#include "VadesizHesap.hpp"
#include "BankaHatalari.hpp"

#include <sstream>
#include <utility>

namespace banka {

VadesizHesap::VadesizHesap(std::string no,
                           Para bakiye,
                           Para ekHesapLimiti,
                           Para aylikUcret)
    : Hesap(std::move(no), bakiye),
      ekHesapLimiti_(ekHesapLimiti),
      aylikUcret_(aylikUcret) {}

Para VadesizHesap::ekHesapLimiti() const noexcept {
    return ekHesapLimiti_;
}

Para VadesizHesap::aylikUcret() const noexcept {
    return aylikUcret_;
}

void VadesizHesap::aySonu(const Tarih& bugun) {
    guncelTarih_ = bugun;
    if (aylikUcret_ > Para(0)) {
        bakiye_ -= aylikUcret_;
        islemKaydet(Islem{IslemTuru::AySonuUcret, aylikUcret_, bakiye_, bugun});
    }
}

std::string VadesizHesap::ozet() const {
    std::ostringstream oss;
    oss << "[Vadesiz] " << no_ << " bakiye " << bakiye_
        << " (ek hesap limiti " << ekHesapLimiti_ << ")";
    return oss.str();
}

std::string VadesizHesap::turKodu() const {
    return "VADESIZ";
}

bool VadesizHesap::cekilebilirMi(Para tutar) const {
    return tutar <= bakiye_ + ekHesapLimiti_;
}

void VadesizHesap::cekimDogrula(Para tutar) const {
    if (!cekilebilirMi(tutar)) {
        throw YetersizBakiye("[Vadesiz] " + no_ + ": bakiye ve ek hesap limiti yetersiz.");
    }
}

} // namespace banka
