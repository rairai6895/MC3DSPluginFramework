#pragma once

#include "detail_exclusive.hpp"

namespace nn::fnd::detail_atomic
{
    template <typename T>
    class AtomicImpl
    {
    public:
        T AtomicFetchSub(T v);
        T AtomicFetchAdd(T v);

    private:
        T value;
    };

    template <>
    class AtomicImpl<u32>
    {
    public:
        // FUN_0x12FDD8
        u32 AtomicFetchSub(u32 v)
        {
            u32 old;
            do
            {
                old = detail::LoadExclusive(&value);
            } while (detail::StoreExclusive(&value, old - v));
            return old;
        }

        u32 AtomicFetchAdd(u32 v)
        {
            u32 old;
            do
            {
                old = detail::LoadExclusive(&value);
            } while (detail::StoreExclusive(&value, old + v));
            return old;
        }

        // FUN_0x7E34D4

    private:
        u32 value;
    };
}    // namespace nn::fnd::detail_atomic