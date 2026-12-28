#include "BankaHatalari.hpp"

namespace banka {

BankaHatasi::BankaHatasi(const std::string& ileti)
    : std::runtime_error(ileti) {}

YetersizBakiye::YetersizBakiye(const std::string& ileti)
    : BankaHatasi(ileti) {}

HesapBulunamadi::HesapBulunamadi(const std::string& hesapNo)
    : BankaHatasi("Hesap bulunamadi: " + hesapNo) {}

VadeDolmadi::VadeDolmadi(const std::string& ileti)
    : BankaHatasi(ileti) {}

} // namespace banka
