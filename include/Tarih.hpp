#ifndef BANKA_TARIH_HPP
#define BANKA_TARIH_HPP

#include <compare>
#include <iosfwd>

namespace banka {

struct Tarih {
    int yil = 2026; // Sira onemli: <=> once yili, sonra ayi, en son gunu karsilastirir
    int ay = 1;
    int gun = 1;

    bool operator==(const Tarih&) const = default;
    auto operator<=>(const Tarih&) const = default;

    static bool artikYilMi(int yil) noexcept;
    static int ayinGunSayisi(int yil, int ay) noexcept;

    bool gecerliMi() const noexcept;
    Tarih sonrakiAySonu() const noexcept;
};

std::ostream& operator<<(std::ostream& os, const Tarih& t);
std::istream& operator>>(std::istream& is, Tarih& t);

} // namespace banka

#endif // BANKA_TARIH_HPP
