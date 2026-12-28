#ifndef BANKA_KUYRUK_HPP
#define BANKA_KUYRUK_HPP

#include <cstddef>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <utility>

namespace banka {

template<typename T>
class Kuyruk {
private:
    struct Dugum {
        T deger;
        std::unique_ptr<Dugum> sonraki;

        explicit Dugum(const T& d) : deger(d), sonraki(nullptr) {}
        explicit Dugum(T&& d) : deger(std::move(d)), sonraki(nullptr) {}
    };

public:
    class const_iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        explicit const_iterator(const Dugum* dugum = nullptr) noexcept
            : dugum_(dugum) {}

        const T& operator*() const noexcept { return dugum_->deger; }
        const T* operator->() const noexcept { return &dugum_->deger; }

        const_iterator& operator++() noexcept {
            dugum_ = dugum_->sonraki.get();
            return *this;
        }

        const_iterator operator++(int) noexcept {
            const_iterator eski = *this;
            ++(*this);
            return eski;
        }

        bool operator==(const const_iterator& diger) const noexcept {
            return dugum_ == diger.dugum_;
        }

        bool operator!=(const const_iterator& diger) const noexcept {
            return dugum_ != diger.dugum_;
        }

    private:
        const Dugum* dugum_;
    };

    Kuyruk() noexcept = default;

    Kuyruk(const Kuyruk& diger) {
        for (const auto& eleman : diger) {
            ekle(eleman);
        }
    }

    Kuyruk& operator=(const Kuyruk& diger) {
        if (this != &diger) {
            Kuyruk kopya(diger);
            std::swap(bas_, kopya.bas_);
            std::swap(son_, kopya.son_);
            std::swap(boyut_, kopya.boyut_);
        }
        return *this;
    }

    Kuyruk(Kuyruk&& diger) noexcept
        : bas_(std::move(diger.bas_)),
          son_(diger.son_),
          boyut_(diger.boyut_) {
        diger.son_ = nullptr;
        diger.boyut_ = 0;
    }

    Kuyruk& operator=(Kuyruk&& diger) noexcept {
        if (this != &diger) {
            temizle();
            bas_ = std::move(diger.bas_);
            son_ = diger.son_;
            boyut_ = diger.boyut_;
            diger.son_ = nullptr;
            diger.boyut_ = 0;
        }
        return *this;
    }

    ~Kuyruk() noexcept {
        temizle();
    }

    void ekle(const T& deger) {
        auto yeniDugum = std::make_unique<Dugum>(deger);
        dugumBagla(std::move(yeniDugum));
    }

    void ekle(T&& deger) {
        auto yeniDugum = std::make_unique<Dugum>(std::move(deger));
        dugumBagla(std::move(yeniDugum));
    }

    bool cikar() noexcept {
        if (!bas_) {
            return false;
        }
        bas_ = std::move(bas_->sonraki);
        --boyut_;
        if (!bas_) {
            son_ = nullptr;
        }
        return true;
    }

    T& on() {
        if (!bas_) {
            throw std::out_of_range("Bos kuyruktan on eleman okunamaz.");
        }
        return bas_->deger;
    }

    const T& on() const {
        if (!bas_) {
            throw std::out_of_range("Bos kuyruktan on eleman okunamaz.");
        }
        return bas_->deger;
    }

    bool bosMu() const noexcept { return boyut_ == 0; }
    std::size_t boyut() const noexcept { return boyut_; }

    void temizle() noexcept {
        while (bas_) {
            bas_ = std::move(bas_->sonraki);
        }
        son_ = nullptr;
        boyut_ = 0;
    }

    const_iterator begin() const noexcept { return const_iterator(bas_.get()); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }

private:
    void dugumBagla(std::unique_ptr<Dugum> yeniDugum) noexcept {
        Dugum* ham = yeniDugum.get();
        if (!bas_) {
            bas_ = std::move(yeniDugum);
        } else {
            son_->sonraki = std::move(yeniDugum);
        }
        son_ = ham;
        ++boyut_;
    }

    std::unique_ptr<Dugum> bas_;
    Dugum* son_ = nullptr;
    std::size_t boyut_ = 0;
};

} // namespace banka

#endif // BANKA_KUYRUK_HPP
