#pragma once

#include "Minecraft/Other/RuntimeFunctions.hpp"
#include "gstd_allocator.hpp"
#include <array>
#include <vector>

namespace MC3DSPluginFramework::gstd
{
    template <typename T>
    using vector = ::std::vector<T, gstd::allocator<T>>;

    template <typename T, size_t C>
    class static_vector
    {
    private:
        static constexpr size_t _M_capacity = C;

        std::aligned_storage_t<sizeof(T), alignof(T)> _M_data[_M_capacity];
        size_t                                        _M_size;

        void _destroy()
        {
            T *m = reinterpret_cast<T *>(_M_data);

            for (size_t i = 0; i < _M_size; ++i)
                m[i].~T();
        }

    public:
        using iterator       = T *;
        using const_iterator = const T *;

        static_vector() :
            _M_size(0) {}

        ~static_vector()
        {
            _destroy();
        }

        iterator begin()
        {
            return reinterpret_cast<iterator>(_M_data);
        }

        const_iterator begin() const
        {
            return reinterpret_cast<const_iterator>(_M_data);
        }

        iterator end()
        {
            return reinterpret_cast<iterator>(_M_data) + _M_size;
        }

        const_iterator end() const
        {
            return reinterpret_cast<const_iterator>(_M_data) + _M_size;
        }

        T &operator[](size_t __n)
        {
            return reinterpret_cast<T *>(_M_data)[__n];
        }

        const T &operator[](size_t __n) const
        {
            return reinterpret_cast<const T *>(_M_data)[__n];
        }

        T &at(size_t __n)
        {
            if (size() <= __n)
                Runtime::__terminate();

            return (*this)[__n];
        }

        const T &at(size_t __n) const
        {
            if (size() <= __n)
                Runtime::__terminate();

            return (*this)[__n];
        }

        void push_back(T &&__x)
        {
            if (_M_size == _M_capacity)
                return;

            new (reinterpret_cast<T *>(&_M_data[_M_size])) T(std::move(__x));
            ++_M_size;
        }

        void clear()
        {
            _destroy();
            _M_size = 0;
        }

        size_t size() const
        {
            return _M_size;
        }

        size_t capacity() const
        {
            return _M_capacity;
        }
    };

}    // namespace MC3DSPluginFramework::gstd