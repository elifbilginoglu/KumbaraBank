#ifndef BANKA_VADELI_HESAP_HPP
#define BANKA_VADELI_HESAP_HPP

#include "Hesap.hpp"

namespace banka {

class VadeliHesap : public Hesap {
public:
    VadeliHesap(std::string no,
                Para bakiye,
                Tarih vadeTarihi,
                double yillikFaizOrani);

    Tarih vadeTarihi() const noexcept;
    double yillikFaizOrani() const noexcept;

    void aySonu(const Tarih& bugun) override;
    std::string ozet() const override;
    std::string turKodu() const override;

protected:
    bool cekilebilirMi(Para tutar) const override;
    void cekimDogrula(Para tutar) const override;

private:
    Tarih vadeTarihi_;
    double yillikFaizOrani_;
};

} // namespace banka

#endif // BANKA_VADELI_HESAP_HPP
