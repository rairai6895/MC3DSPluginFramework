#pragma once

#include "../fnd/detail/detail_exclusive.hpp"
#include "../svc/svc_Api.hpp"

namespace nn::os
{
    static Handle &arbiter = *(Handle *)0xA35768;

    class SimpleLock
    {
    public:
        SimpleLock() :
            mCounter(0)
        {
        }

        bool Initialized() const
        {
            return mCounter != -1;
        }

        void Initialize()
        {
            do
            {
                fnd::detail::LoadExclusive(&mCounter);
            } while (fnd::detail::StoreExclusive(&mCounter, 1));
        }

        void Unlock()
        {
            s32 val = 0;

            while (true)
            {
                val = fnd::detail::LoadExclusive(&mCounter);

                if (fnd::detail::StoreExclusive(&mCounter, -val))
                    continue;

                // 1(ロック所持+待機スレッド0) or 負数(ロック未所持)の場合リターン
                if (val <= 1)
                    return;

                svc::ArbitrateAddress(arbiter, (u32)this, ARBITRATION_SIGNAL, 1, 0);
            }
        }

        void Lock()
        {
            reinterpret_cast<void (*)(SimpleLock *)>(0x11B554)(this);
        }

    private:
        s32 mCounter;
    };
}    // namespace nn::os