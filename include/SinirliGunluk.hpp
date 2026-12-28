#ifndef BANKA_SINIRLI_GUNLUK_HPP
#define BANKA_SINIRLI_GUNLUK_HPP

#include "Kuyruk.hpp"

#include <cstddef>

namespace banka {

template<typename T>
class SinirliGunluk {
public:
    explicit SinirliGunluk(std::size_t kapasite = 20) noexcept
        : kapasite_(kapasite) {}

    void ekle(const T& kayit) {
        if (kapasite_ == 0) {
            return;
        }
        kuyruk_.ekle(kayit);
        if (kuyruk_.boyut() > kapasite_) {
            kuyruk_.cikar();
        }
    }

    std::size_t boyut() const noexcept { return kuyruk_.boyut(); }
    std::size_t kapasite() const noexcept { return kapasite_; }
    bool bosMu() const noexcept { return kuyruk_.bosMu(); }
    void temizle() noexcept { kuyruk_.temizle(); }

    using const_iterator = typename Kuyruk<T>::const_iterator;
    const_iterator begin() const noexcept { return kuyruk_.begin(); }
    const_iterator end() const noexcept { return kuyruk_.end(); }

private:
    Kuyruk<T> kuyruk_;
    std::size_t kapasite_;
};

} // namespace banka

#endif // BANKA_SINIRLI_GUNLUK_HPP
