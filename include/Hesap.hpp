#ifndef BANKA_HESAP_HPP
#define BANKA_HESAP_HPP

#include "Para.hpp"
#include "Tarih.hpp"

#include <iosfwd>
#include <string>

namespace banka {

class Hesap {
public:
    Hesap(std::string no, Para bakiye);
    Hesap(const Hesap&) = delete;
    Hesap& operator=(const Hesap&) = delete;
    virtual ~Hesap() = default;

    const std::string& no() const noexcept;
    Para bakiye() const noexcept;
    Tarih guncelTarih() const noexcept;
    void tarihAyarla(const Tarih& tarih) noexcept;

    bool paraYatir(Para tutar);
    bool paraYatir(Para tutar, const Tarih& tarih);
    bool paraCek(Para tutar);
    bool paraCek(Para tutar, const Tarih& tarih);

    virtual void aySonu(const Tarih& bugun) = 0;
    virtual std::string ozet() const = 0;
    virtual std::string turKodu() const = 0;

protected:
    virtual bool cekilebilirMi(Para tutar) const;

    std::string no_;
    Para bakiye_;
    Tarih guncelTarih_{2026, 11, 30};
};

std::ostream& operator<<(std::ostream& os, const Hesap& h);

} // namespace banka

#endif // BANKA_HESAP_HPP
