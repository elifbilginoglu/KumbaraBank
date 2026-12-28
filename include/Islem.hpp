#ifndef BANKA_ISLEM_HPP
#define BANKA_ISLEM_HPP

#include "Para.hpp"
#include "Tarih.hpp"

#include <iosfwd>
#include <string_view>

namespace banka {

enum class IslemTuru {
    Yatirma,
    Cekme,
    HavaleGelen,
    HavaleGiden,
    AySonuUcret,
    Faiz,
    GecikmeFaizi
};

std::string_view islemTuruMetni(IslemTuru tur) noexcept;
bool islemTuruOku(std::string_view metin, IslemTuru& tur) noexcept;

struct Islem {
    IslemTuru tur = IslemTuru::Yatirma;
    Para tutar{};
    Para sonrakiBakiye{};
    Tarih tarih{};

    bool operator==(const Islem&) const = default;
};

std::ostream& operator<<(std::ostream& os, const Islem& islem);

} // namespace banka

#endif // BANKA_ISLEM_HPP
