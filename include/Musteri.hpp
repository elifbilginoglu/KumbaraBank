#ifndef BANKA_MUSTERI_HPP
#define BANKA_MUSTERI_HPP

#include "Hesap.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace banka {

class Musteri {
public:
    Musteri(std::string no, std::string ad);

    const std::string& no() const noexcept;
    const std::string& ad() const noexcept;

    bool hesapBagla(std::shared_ptr<Hesap> hesap);
    std::size_t hesapSayisi() const noexcept;

    Hesap& hesap(std::size_t indeks);
    const Hesap& hesap(std::size_t indeks) const;
    const std::vector<std::shared_ptr<Hesap>>& hesaplar() const noexcept;
    bool hesabaSahipMi(const std::string& hesapNo) const noexcept;

private:
    std::string no_;
    std::string ad_;
    std::vector<std::shared_ptr<Hesap>> hesaplar_;
};

} // namespace banka

#endif // BANKA_MUSTERI_HPP
