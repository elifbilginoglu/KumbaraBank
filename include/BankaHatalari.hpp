#ifndef BANKA_BANKA_HATALARI_HPP
#define BANKA_BANKA_HATALARI_HPP

#include <stdexcept>
#include <string>

namespace banka {

class BankaHatasi : public std::runtime_error {
public:
    explicit BankaHatasi(const std::string& ileti);
};

class YetersizBakiye : public BankaHatasi {
public:
    explicit YetersizBakiye(const std::string& ileti);
};

class HesapBulunamadi : public BankaHatasi {
public:
    explicit HesapBulunamadi(const std::string& hesapNo);
};

class VadeDolmadi : public BankaHatasi {
public:
    explicit VadeDolmadi(const std::string& ileti);
};

} // namespace banka

#endif // BANKA_BANKA_HATALARI_HPP
