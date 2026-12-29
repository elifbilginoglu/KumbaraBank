#ifndef BANKA_ALGORITMALAR_HPP
#define BANKA_ALGORITMALAR_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace banka {

template<typename Kap, typename Kosul>
auto filtrele(const Kap& kap, Kosul kosul) {
    using ElemanT = typename Kap::value_type;
    std::vector<ElemanT> sonuc;
    for (const auto& eleman : kap) {
        if (kosul(eleman)) {
            sonuc.push_back(eleman);
        }
    }
    return sonuc;
}

template<typename Kap, typename Sonuc, typename Donusturucu>
Sonuc topla(const Kap& kap, Sonuc baslangic, Donusturucu donustur) {
    Sonuc birikim = std::move(baslangic);
    for (const auto& eleman : kap) {
        birikim = birikim + donustur(eleman);
    }
    return birikim;
}

template<typename Kap, typename Sonuc>
Sonuc topla(const Kap& kap, Sonuc baslangic) {
    Sonuc birikim = std::move(baslangic);
    for (const auto& eleman : kap) {
        birikim = birikim + eleman;
    }
    return birikim;
}

namespace detay {

template<typename T, typename Karsilastir>
void birlestirSirala(std::vector<T>& dizi,
                     std::vector<T>& gecici,
                     std::size_t sol,
                     std::size_t sag,
                     Karsilastir& karsilastir) {
    if (sag - sol <= 1) {
        return;
    }
    const std::size_t orta = sol + (sag - sol) / 2;
    birlestirSirala(dizi, gecici, sol, orta, karsilastir);
    birlestirSirala(dizi, gecici, orta, sag, karsilastir);

    std::size_t i = sol;
    std::size_t j = orta;
    std::size_t k = sol;
    while (i < orta && j < sag) {
        if (karsilastir(dizi[j], dizi[i])) {
            gecici[k++] = std::move(dizi[j++]);
        } else {
            gecici[k++] = std::move(dizi[i++]);
        }
    }
    while (i < orta) {
        gecici[k++] = std::move(dizi[i++]);
    }
    while (j < sag) {
        gecici[k++] = std::move(dizi[j++]);
    }
    for (std::size_t p = sol; p < sag; ++p) {
        dizi[p] = std::move(gecici[p]);
    }
}

} // namespace detay

// Kararli birlestirme siralamasi (merge sort, O(n log n)).
template<typename T, typename Karsilastir = std::less<T>>
void sirala(std::vector<T>& dizi, Karsilastir karsilastir = Karsilastir{}) {
    if (dizi.size() <= 1) {
        return;
    }
    std::vector<T> gecici(dizi.size());
    detay::birlestirSirala(dizi, gecici, 0, dizi.size(), karsilastir);
}

} // namespace banka

#endif // BANKA_ALGORITMALAR_HPP
