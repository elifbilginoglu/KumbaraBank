#include "Islem.hpp"

#include <ostream>

namespace banka {

std::string_view islemTuruMetni(IslemTuru tur) noexcept {
    switch (tur) {
        case IslemTuru::Yatirma:
            return "YATIRMA";
        case IslemTuru::Cekme:
            return "CEKME";
        case IslemTuru::HavaleGelen:
            return "HAVALE_GELEN";
        case IslemTuru::HavaleGiden:
            return "HAVALE_GIDEN";
        case IslemTuru::AySonuUcret:
            return "AY_SONU_UCRET";
        case IslemTuru::Faiz:
            return "FAIZ";
        case IslemTuru::GecikmeFaizi:
            return "GECIKME_FAIZI";
    }
    return "BILINMIYOR";
}

bool islemTuruOku(std::string_view metin, IslemTuru& tur) noexcept {
    if (metin == "YATIRMA") {
        tur = IslemTuru::Yatirma;
        return true;
    }
    if (metin == "CEKME") {
        tur = IslemTuru::Cekme;
        return true;
    }
    if (metin == "HAVALE_GELEN") {
        tur = IslemTuru::HavaleGelen;
        return true;
    }
    if (metin == "HAVALE_GIDEN") {
        tur = IslemTuru::HavaleGiden;
        return true;
    }
    if (metin == "AY_SONU_UCRET") {
        tur = IslemTuru::AySonuUcret;
        return true;
    }
    if (metin == "FAIZ") {
        tur = IslemTuru::Faiz;
        return true;
    }
    if (metin == "GECIKME_FAIZI") {
        tur = IslemTuru::GecikmeFaizi;
        return true;
    }
    return false;
}

std::ostream& operator<<(std::ostream& os, const Islem& islem) {
    os << islem.tarih << ' '
       << islemTuruMetni(islem.tur) << ' '
       << islem.tutar << " bakiye "
       << islem.sonrakiBakiye;
    return os;
}

} // namespace banka
