#include "Musteri.hpp"

#include <utility>

namespace banka {

Musteri::Musteri(std::string no, std::string ad)
    : no_(std::move(no)), ad_(std::move(ad)) {}

const std::string& Musteri::no() const noexcept {
    return no_;
}

const std::string& Musteri::ad() const noexcept {
    return ad_;
}

bool Musteri::hesapBagla(std::shared_ptr<Hesap> hesap) {
    if (!hesap || hesabaSahipMi(hesap->no())) {
        return false;
    }
    hesaplar_.push_back(std::move(hesap));
    return true;
}

std::size_t Musteri::hesapSayisi() const noexcept {
    return hesaplar_.size();
}

Hesap& Musteri::hesap(std::size_t indeks) {
    return *hesaplar_.at(indeks);
}

const Hesap& Musteri::hesap(std::size_t indeks) const {
    return *hesaplar_.at(indeks);
}

const std::vector<std::shared_ptr<Hesap>>& Musteri::hesaplar() const noexcept {
    return hesaplar_;
}

bool Musteri::hesabaSahipMi(const std::string& hesapNo) const noexcept {
    for (const auto& h : hesaplar_) {
        if (h->no() == hesapNo) {
            return true;
        }
    }
    return false;
}

} // namespace banka
