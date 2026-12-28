#include "KrediKartiHesabi.hpp"
#include "BankaHatalari.hpp"

#include <sstream>
#include <utility>

namespace banka {

KrediKartiHesabi::KrediKartiHesabi(std::string no,
                                   Para limit,
                                   double gecikmeFaizOrani,
                                   Para baslangicBakiye)
    : Hesap(std::move(no), baslangicBakiye),
      limit_(limit),
      gecikmeFaizOrani_(gecikmeFaizOrani) {}

Para KrediKartiHesabi::limit() const noexcept {
    return limit_;
}

double KrediKartiHesabi::gecikmeFaizOrani() const noexcept {
    return gecikmeFaizOrani_;
}

Para KrediKartiHesabi::borc() const noexcept {
    return bakiye_ < Para(0) ? -bakiye_ : Para(0);
}

Para KrediKartiHesabi::kullanilabilirLimit() const noexcept {
    return limit_ + bakiye_;
}

void KrediKartiHesabi::aySonu(const Tarih& bugun) {
    guncelTarih_ = bugun;
    if (bakiye_ < Para(0) && gecikmeFaizOrani_ > 0.0) {
        const Para gecikme = borc().yuzde(gecikmeFaizOrani_);
        if (gecikme > Para(0)) {
            bakiye_ -= gecikme;
            islemKaydet(Islem{IslemTuru::GecikmeFaizi, gecikme, bakiye_, bugun});
        }
    }
}

std::string KrediKartiHesabi::ozet() const {
    std::ostringstream oss;
    oss << "[KrediKarti] " << no_ << " bakiye " << bakiye_
        << " (limit " << limit_ << ", borc " << borc() << ")";
    return oss.str();
}

std::string KrediKartiHesabi::turKodu() const {
    return "KREDI";
}

bool KrediKartiHesabi::cekilebilirMi(Para tutar) const {
    return tutar <= limit_ + bakiye_;
}

void KrediKartiHesabi::cekimDogrula(Para tutar) const {
    if (!cekilebilirMi(tutar)) {
        throw YetersizBakiye("[KrediKarti] " + no_ + ": kart limiti yetersiz.");
    }
}

} // namespace banka
