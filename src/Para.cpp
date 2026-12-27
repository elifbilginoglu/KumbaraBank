#include "Para.hpp"

#include <cmath>
#include <ostream>

namespace banka {

Para::Para(long long kurus) noexcept : kurus_(kurus) {}

long long Para::kurus() const noexcept {
    return kurus_;
}

Para Para::operator+(const Para& sag) const noexcept {
    return Para(kurus_ + sag.kurus_);
}

Para Para::operator-(const Para& sag) const noexcept {
    return Para(kurus_ - sag.kurus_);
}

Para Para::operator-() const noexcept {
    return Para(-kurus_);
}

Para Para::operator*(int adet) const noexcept {
    return Para(kurus_ * static_cast<long long>(adet));
}

Para& Para::operator+=(const Para& sag) noexcept {
    kurus_ += sag.kurus_;
    return *this;
}

Para& Para::operator-=(const Para& sag) noexcept {
    kurus_ -= sag.kurus_;
    return *this;
}

Para Para::yuzde(double oran) const {
    return Para(std::llround(static_cast<double>(kurus_) * oran / 100.0));
}

Para operator*(int adet, const Para& p) noexcept {
    return p * adet;
}

std::ostream& operator<<(std::ostream& os, const Para& p) {
    unsigned long long mutlak = 0;
    if (p.kurus_ < 0) {
        os << '-';
        mutlak = static_cast<unsigned long long>(-(p.kurus_ + 1)) + 1ULL;
    } else {
        mutlak = static_cast<unsigned long long>(p.kurus_);
    }

    const unsigned long long lira = mutlak / 100ULL;
    const unsigned long long kurus = mutlak % 100ULL;
    os << lira << ',' << (kurus < 10ULL ? "0" : "") << kurus << " TL";
    return os;
}

} // namespace banka
