#ifndef BANKA_VADESIZ_HESAP_HPP
#define BANKA_VADESIZ_HESAP_HPP

#include "Hesap.hpp"

namespace banka {

class VadesizHesap : public Hesap {
public:
    VadesizHesap(std::string no,
                 Para bakiye,
                 Para ekHesapLimiti,
                 Para aylikUcret = Para(500));

    Para ekHesapLimiti() const noexcept;
    Para aylikUcret() const noexcept;

    void aySonu(const Tarih& bugun) override;
    std::string ozet() const override;
    std::string turKodu() const override;

protected:
    bool cekilebilirMi(Para tutar) const override;
    void cekimDogrula(Para tutar) const override;

private:
    Para ekHesapLimiti_;
    Para aylikUcret_;
};

} // namespace banka

#endif // BANKA_VADESIZ_HESAP_HPP
