#ifndef BANKA_DOSYA_DEPOSU_HPP
#define BANKA_DOSYA_DEPOSU_HPP

#include <string>

namespace banka {

class Banka;

class DosyaDeposu {
public:
    static bool kaydet(const Banka& banka, const std::string& dosyaYolu);
    static bool yukle(Banka& banka, const std::string& dosyaYolu);
};

} // namespace banka

#endif // BANKA_DOSYA_DEPOSU_HPP
