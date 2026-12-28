#ifndef BANKA_OBEK_HPP
#define BANKA_OBEK_HPP

#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace banka {

// Varsayilan olarak max-heap (Karsilastir = std::less<T>: buyuk olan tepeye cikar).
template<typename T, typename Karsilastir = std::less<T>>
class Obek {
public:
    explicit Obek(Karsilastir karsilastir = Karsilastir{})
        : karsilastir_(std::move(karsilastir)) {}

    void ekle(const T& deger) {
        veri_.push_back(deger);
        yukariTasi(veri_.size() - 1);
    }

    void ekle(T&& deger) {
        veri_.push_back(std::move(deger));
        yukariTasi(veri_.size() - 1);
    }

    bool cikar() {
        if (veri_.empty()) {
            return false;
        }
        if (veri_.size() == 1) {
            veri_.pop_back();
            return true;
        }
        std::swap(veri_.front(), veri_.back());
        veri_.pop_back();
        asagiTasi(0);
        return true;
    }

    const T& tepe() const {
        if (veri_.empty()) {
            throw std::out_of_range("Bos obekten tepe eleman okunamaz.");
        }
        return veri_.front();
    }

    bool bosMu() const noexcept { return veri_.empty(); }
    std::size_t boyut() const noexcept { return veri_.size(); }
    void temizle() noexcept { veri_.clear(); }

private:
    void yukariTasi(std::size_t indeks) {
        while (indeks > 0) {
            const std::size_t ebeveyn = (indeks - 1) / 2;
            if (!karsilastir_(veri_[ebeveyn], veri_[indeks])) {
                break;
            }
            std::swap(veri_[ebeveyn], veri_[indeks]);
            indeks = ebeveyn;
        }
    }

    void asagiTasi(std::size_t indeks) {
        const std::size_t n = veri_.size();
        while (true) {
            const std::size_t sol = 2 * indeks + 1;
            const std::size_t sag = 2 * indeks + 2;
            std::size_t secilen = indeks;

            if (sol < n && karsilastir_(veri_[secilen], veri_[sol])) {
                secilen = sol;
            }
            if (sag < n && karsilastir_(veri_[secilen], veri_[sag])) {
                secilen = sag;
            }
            if (secilen == indeks) {
                break;
            }
            std::swap(veri_[indeks], veri_[secilen]);
            indeks = secilen;
        }
    }

    std::vector<T> veri_;
    Karsilastir karsilastir_;
};

} // namespace banka

#endif // BANKA_OBEK_HPP
