#ifndef BANKA_PARA_HPP
#define BANKA_PARA_HPP

#include <compare>
#include <iosfwd>

namespace banka {

class Para {
public:
    explicit Para(long long kurus = 0) noexcept;

    long long kurus() const noexcept;

    Para operator+(const Para& sag) const noexcept;
    Para operator-(const Para& sag) const noexcept;
    Para operator-() const noexcept;
    Para operator*(int adet) const noexcept;
    Para& operator+=(const Para& sag) noexcept;
    Para& operator-=(const Para& sag) noexcept;

    Para yuzde(double oran) const;

    bool operator==(const Para&) const = default;
    auto operator<=>(const Para&) const = default;

    friend std::ostream& operator<<(std::ostream& os, const Para& p);

private:
    long long kurus_;
};

Para operator*(int adet, const Para& p) noexcept;

} // namespace banka

#endif // BANKA_PARA_HPP
