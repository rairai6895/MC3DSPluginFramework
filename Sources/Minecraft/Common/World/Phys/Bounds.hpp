#pragma once

#include "../Level/BlockPos.hpp"
#include <algorithm>

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\project\\3DS\\..\\..\\src\\common\\util/Bounds.h"
    class Bounds
    {
    public:
        struct Iterator : public BlockPos
        {

            Iterator(const Bounds &parent, int startIdx = 0) :
                BlockPos(parent.mMin), mBounds(parent), mIdx(startIdx)
            {
            }

            Iterator &operator++()
            {
                ++x;
                ++mIdx;
                if (mBounds.mMax.x < x)
                {
                    ++z;
                    x = mBounds.mMin.x;
                    if (mBounds.mMax.z < z)
                    {
                        z = mBounds.mMin.z;
                        ++y;
                    }
                }
                return *this;
            }

            BlockPos &operator*()
            {
                return *this;
            }

            bool operator!=(const Iterator &rhs) const
            {
                return rhs.mIdx != mIdx;
            }

            int index() const
            {
                return mIdx;
            }

        protected:
            const Bounds &mBounds;
            int           mIdx;
        };

        BlockPos gridToChunk(const BlockPos &p) const
        {
            return BlockPos(p.x >> 4, std::clamp(p.y, 0, 128 - 1) / mSide, p.z >> 4);
        }

        // FUN_0x5E5D54
        Bounds(const BlockPos &minBlock, const BlockPos &maxBlock, int side, bool flatten) :
            mArea(0),
            mVolume(0),
            mSide(side)
        {
            ASSERT(minBlock.x <= maxBlock.x && minBlock.y <= maxBlock.y && minBlock.z <= maxBlock.z, "Max need to be less and equal than min");
            ASSERT(side > 0, "Chunk side can't be 0");

            BlockPos min = gridToChunk(minBlock);
            BlockPos max = gridToChunk(maxBlock);

            if (flatten)
            {
                min.y = 0;
                max.y = 0;
            }

            resize(min, max);
        }

        void resize(const BlockPos &min, const BlockPos &max)
        {
            mMin    = min;
            mMax    = max;
            mDim    = mMax - mMin + 1;
            mArea   = mDim.x * mDim.z;
            mVolume = mArea * mDim.y;
        }

        Iterator begin() const
        {
            return Iterator(*this, 0);
        }

        Iterator end() const
        {
            return Iterator(*this, mVolume);
        }

    private:
        BlockPos mMin;    // +0x0
        BlockPos mMax;    // +0xC
        BlockPos mDim;    // +0x18
        int      mArea;    // +0x24
        int      mVolume;    // +0x28
        int      mSide;    // +0x2C
    };
}    // namespace MC3DSPluginFramework