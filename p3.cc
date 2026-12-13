#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP

// Adapt your Dynarray from HW5 as described in the handout.#include <cassert>

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <iterator>
#include <algorithm>

template <typename T>
class Dynarray {
    static_assert(!std::is_reference_v<T>, "Dynarray cannot hold references");
    static_assert(!std::is_const_v<T> && !std::is_volatile_v<T>, "Dynarray cannot hold cv-qualified types");

    T* mData = nullptr;
    std::size_t mSize = 0;
    std::size_t mCapacity = 0;

    void reallocate(std::size_t newCapacity) {
        T* newData = static_cast<T*>(::operator new(newCapacity * sizeof(T)));
        std::size_t i = 0;
        try {
            for (; i < mSize; ++i) {
                new (newData + i) T(std::move_if_noexcept(mData[i]));
            }
        } catch (...) {
            for (std::size_t j = 0; j < i; ++j) {
                newData[j].~T();
            }
            ::operator delete(newData);
            throw;
        }
        for (std::size_t j = 0; j < mSize; ++j) {
            mData[j].~T();
        }
        ::operator delete(mData);
        mData = newData;
        mCapacity = newCapacity;
    }

public:
    using value_type = T;
    using pointer = T*;
    using reference = T&;
    using const_pointer = const T*;
    using const_reference = const T&;
    
    using iterator = T*;
    using const_iterator = const T*;
    using difference_type = std::ptrdiff_t;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    Dynarray() = default;

    explicit Dynarray(std::size_t n) : mSize(n), mCapacity(n) {
        mData = static_cast<T*>(::operator new(mCapacity * sizeof(T)));
        std::size_t i = 0;
        try {
            for (; i < mSize; ++i) {
                new (mData + i) T();
            }
        } catch (...) {
            for (std::size_t j = 0; j < i; ++j) {
                mData[j].~T();
            }
            ::operator delete(mData);
            throw;
        }
    }

    Dynarray(std::size_t n, const value_type& x) : mSize(n), mCapacity(n) {
        mData = static_cast<T*>(::operator new(mCapacity * sizeof(T)));
        std::size_t i = 0;
        try {
            for (; i < mSize; ++i) {
                new (mData + i) T(x);
            }
        } catch (...) {
            for (std::size_t j = 0; j < i; ++j) {
                mData[j].~T();
            }
            ::operator delete(mData);
            throw;
        }
    }

    template <typename ForwardIt, 
              typename = std::enable_if_t<std::is_base_of_v<
                  std::forward_iterator_tag, 
                  typename std::iterator_traits<ForwardIt>::iterator_category>>>
    Dynarray(ForwardIt begin, ForwardIt end) {
        std::size_t n = std::distance(begin, end);
        mSize = mCapacity = n;
        mData = static_cast<T*>(::operator new(mCapacity * sizeof(T)));
        std::size_t i = 0;
        try {
            for (; begin != end; ++begin, ++i) {
                new (mData + i) T(*begin);
            }
        } catch (...) {
            for (std::size_t j = 0; j < i; ++j) {
                mData[j].~T();
            }
            ::operator delete(mData);
            throw;
        }
    }

    Dynarray(const Dynarray& other) : mSize(other.mSize), mCapacity(other.mSize) {
        mData = static_cast<T*>(::operator new(mCapacity * sizeof(T)));
        std::size_t i = 0;
        try {
            for (; i < mSize; ++i) {
                new (mData + i) T(other.mData[i]);
            }
        } catch (...) {
            for (std::size_t j = 0; j < i; ++j) {
                mData[j].~T();
            }
            ::operator delete(mData);
            throw;
        }
    }

    Dynarray& operator=(const Dynarray& other) {
        if (this != &other) {
            Dynarray tmp(other);
            swap(tmp);
        }
        return *this;
    }

    Dynarray(Dynarray&& other) noexcept 
        : mData(other.mData), mSize(other.mSize), mCapacity(other.mCapacity) {
        other.mData = nullptr;
        other.mSize = other.mCapacity = 0;
    }

    Dynarray& operator=(Dynarray&& other) noexcept {
        if (this != &other) {
            clear();
            ::operator delete(mData);
            mData = other.mData;
            mSize = other.mSize;
            mCapacity = other.mCapacity;
            other.mData = nullptr;
            other.mSize = other.mCapacity = 0;
        }
        return *this;
    }

    ~Dynarray() {
        clear();
        ::operator delete(mData);
    }

    void swap(Dynarray& other) noexcept {
        std::swap(mData, other.mData);
        std::swap(mSize, other.mSize);
        std::swap(mCapacity, other.mCapacity);
    }

    void clear() {
        for (std::size_t i = 0; i < mSize; ++i) {
            mData[i].~T();
        }
        mSize = 0;
    }

    void push_back(const T& value) {
        if (mSize == mCapacity) {
            reallocate(mCapacity == 0 ? 1 : mCapacity * 2);
        }
        new (mData + mSize) T(value);
        ++mSize;
    }

    void pop_back() {
        assert(mSize > 0);
        --mSize;
        mData[mSize].~T();
    }

    iterator begin() { return mData; }
    iterator end() { return mData + mSize; }
    const_iterator begin() const { return mData; }
    const_iterator end() const { return mData + mSize; }
    const_iterator cbegin() const { return mData; }
    const_iterator cend() const { return mData + mSize; }
    
    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }
    const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
    const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
    const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
    const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }

    bool operator==(const Dynarray& other) const {
        return mSize == other.mSize && std::equal(begin(), end(), other.begin());
    }

    bool operator!=(const Dynarray& other) const { return !(*this == other); }

    bool operator<(const Dynarray& other) const {
        return std::lexicographical_compare(begin(), end(), other.begin(), other.end());
    }

    bool operator>(const Dynarray& other) const { return other < *this; }
    bool operator<=(const Dynarray& other) const { return !(other < *this); }
    bool operator>=(const Dynarray& other) const { return !(*this < other); }

    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const Dynarray<U>& arr);
};

template <typename ForwardIt>
Dynarray(ForwardIt, ForwardIt) -> Dynarray<typename std::iterator_traits<ForwardIt>::value_type>;

template <typename T>
std::ostream& operator<<(std::ostream& os, const Dynarray<T>& arr) {
    for (const auto& elem : arr) {
        os << elem << " ";
    }
    return os;
}

#endif
