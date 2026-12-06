#pragma once

#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/Common/World/Entity/Effects.hpp"
#include <cstdint>

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\effect\\MobEffectInstance.cpp"
    class MobEffectInstance
    {
    public:
        // FUN_0x36B9D0
        MobEffectInstance(int id, int time, int level) :
            mId(id),
            mTime(time),
            mAmplifier(level),
            m0xC(0),
            m0xD(0),
            m0xE(1)
        {
        }

        bool isType(const Effect &type) const
        {
            return mId == type.getId();
        }

        int getAmplifier() const
        {
            return mAmplifier;
        }

        // FUN_0x36B894
        void update(const MobEffectInstance &takeOver)
        {
            ASSERT(mId == takeOver.mId, "This method should only be called for matching effects!");

            if (mAmplifier < takeOver.mAmplifier)
            {
                mAmplifier = takeOver.mAmplifier;
                mTime      = takeOver.mTime;
            }
            else if ((takeOver.mAmplifier == mAmplifier) && (mTime < takeOver.mTime))
            {
                mTime = takeOver.mTime;
            }
            else if (!takeOver.m0xC && m0xC)
            {
                m0xC = 0;
            }

            m0xE = takeOver.m0xE;
        }

    private:
        int mId;    // +0x0
        int mTime;    // +0x4
        int mAmplifier;    // +0x8
        u8  m0xC;
        u8  m0xD;
        u8  m0xE;
    };
}    // namespace MC3DSPluginFramework