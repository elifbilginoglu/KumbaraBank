#ifndef BANKA_KREDI_KARTI_HESABI_HPP
#define BANKA_KREDI_KARTI_HESABI_HPP

#include "Hesap.hpp"

namespace banka {

class KrediKartiHesabi : public Hesap {
public:
    KrediKartiHesabi(std::string no,
                     Para limit,
                     double gecikmeFaizOrani = 3.5,
                     Para baslangicBakiye = Para(0));

    Para limit() const noexcept;
    double gecikmeFaizOrani() const noexcept;
    Para borc() const noexcept;
    Para kullanilabilirLimit() const noexcept;

    void aySonu(const Tarih& bugun) override;
    std::string ozet() const override;
    std::string turKodu() const override;

protected:
    bool cekilebilirMi(Para tutar) const override;
    void cekimDogrula(Para tutar) const override;

private:
    Para limit_;
    double gecikmeFaizOrani_;
};

} // namespace banka

#endif // BANKA_KREDI_KARTI_HESABI_HPP
