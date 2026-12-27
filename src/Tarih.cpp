#include "Tarih.hpp"

#include <iomanip>
#include <istream>
#include <ostream>

namespace banka {

bool Tarih::artikYilMi(int yil) noexcept {
    return (yil % 4 == 0 && yil % 100 != 0) || (yil % 400 == 0);
}

int Tarih::ayinGunSayisi(int yil, int ay) noexcept {
    switch (ay) {
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            return 31;
        case 4:
        case 6:
        case 9:
        case 11:
            return 30;
        case 2:
            return artikYilMi(yil) ? 29 : 28;
        default:
            return 0;
    }
}

bool Tarih::gecerliMi() const noexcept {
    if (yil < 1 || ay < 1 || ay > 12) {
        return false;
    }
    const int enFazlaGun = ayinGunSayisi(yil, ay);
    return gun >= 1 && gun <= enFazlaGun;
}

Tarih Tarih::sonrakiAySonu() const noexcept {
    int yeniYil = yil;
    int yeniAy = ay + 1;
    if (yeniAy > 12) {
        yeniAy = 1;
        ++yeniYil;
    }
    return Tarih{yeniYil, yeniAy, ayinGunSayisi(yeniYil, yeniAy)};
}

std::ostream& operator<<(std::ostream& os, const Tarih& t) {
    const char eskiDolgu = os.fill('0');
    os << std::setw(4) << t.yil << '-'
       << std::setw(2) << t.ay << '-'
       << std::setw(2) << t.gun;
    os.fill(eskiDolgu);
    return os;
}

std::istream& operator>>(std::istream& is, Tarih& t) {
    Tarih aday{};
    if (!(is >> aday.yil >> aday.ay >> aday.gun)) {
        return is;
    }
    if (!aday.gecerliMi()) {
        is.setstate(std::ios::failbit);
        return is;
    }
    t = aday;
    return is;
}

} // namespace banka
