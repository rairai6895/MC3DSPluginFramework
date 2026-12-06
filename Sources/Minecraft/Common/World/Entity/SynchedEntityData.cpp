#include "SynchedEntityData.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x386194
    SynchedEntityData::SynchedEntityData() :
        mMinDirty(0xFFFF),
        mMaxDirty(0)
    {
    }

    void SynchedEntityData::setDirty(DataItemBase &item)
    {
        item.setDirty();
        mMinDirty = std::min(mMinDirty, item.getId());
        mMaxDirty = std::max(mMaxDirty, item.getId());
    }

    void SynchedEntityData::resetDirty()
    {
        for (int i = mMinDirty; i <= mMaxDirty; ++i)
            mDataItems[i]->resetDirty();

        mMinDirty = 0xFFFF;
        mMaxDirty = 0;
    }

    // FUN_0x6F2CEC
    SynchedEntityData::DataItemBase *SynchedEntityData::_find(short id) const
    {
        // 未初期化値を避けるため？
        return id < mDataItems.size() ? mDataItems[id].get() : nullptr;
    }

    // FUN_0x38601C
    SynchedEntityData::DataItemBase *SynchedEntityData::_get(short id) const
    {
        ASSERT(_find(id), "Data item not found");
        return _find(id);
    }

    char SynchedEntityData::getByte(short id) const
    {
        DataItemBase *item = _find(id);

        if (!item || item->getType() != DataTypeMap::typeFor<char>())
            return 0;

        return reinterpret_cast<DataItem<char> *>(item)->mData;
    }

    short SynchedEntityData::getShort(short id) const
    {
        DataItemBase *item = _find(id);

        if (!item || item->getType() != DataTypeMap::typeFor<short>())
            return 0;

        return reinterpret_cast<DataItem<short> *>(item)->mData;
    }

    int SynchedEntityData::getInt(short id) const
    {
        DataItemBase *item = _find(id);

        if (!item || item->getType() != DataTypeMap::typeFor<int>())
            return 0;

        return reinterpret_cast<DataItem<int> *>(item)->mData;
    }

    float SynchedEntityData::getFloat(short id) const
    {
        DataItemBase *item = _find(id);

        if (!item || item->getType() != DataTypeMap::typeFor<float>())
            return 0;

        return reinterpret_cast<DataItem<float> *>(item)->mData;
    }

    gstd::string &SynchedEntityData::getString(short id) const
    {
        DataItemBase *item = _find(id);

        if (!item || item->getType() != DataTypeMap::typeFor<gstd::string>())
            return Util::EMPTY_STRING;

        return reinterpret_cast<DataItem<gstd::string> *>(item)->mData;
    }

    s64 SynchedEntityData::getInt64(short id) const
    {
        DataItemBase *item = _find(id);

        if (!item || item->getType() != DataTypeMap::typeFor<s64>())
            return 0;

        return reinterpret_cast<DataItem<s64> *>(item)->mData;
    }

}    // namespace MC3DSPluginFramework