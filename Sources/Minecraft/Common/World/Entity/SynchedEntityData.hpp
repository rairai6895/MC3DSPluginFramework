#pragma once

#include "../Item/ItemInstance.hpp"
#include "../Level/BlockPos.hpp"
#include "Minecraft/Helper/Structs.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework
{
    // そのうち整理する

    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\project\\3DS\\..\\..\\src\\common\\world/entity/SynchedEntityData.h
    class SynchedEntityData
    {
    public:
        enum ID : u16 {
            EntityState = 0,
            Oxygen      = 7,
            EffectColor = 8,
            Size        = 0x27,
            MaxOxygen   = 0x2C,
        };

        enum class EntitySharedFlag {
            Burning    = 0,
            Sneak      = 1,
            Sprint     = 3,
            Eating     = 4,
            InVisible  = 5,
            IsTempted  = 6,
            Love       = 7,
            Saddled    = 8,
            Baby       = 0xB,
            Named      = 0xE,
            Sitting    = 0x17,
            Angry      = 0x18,
            Tamed      = 0x1B,
            Sheared    = 0x1D,
            Gliding    = 0x1E,
            Chested    = 0x22,
            ShowBottom = 0x24,
        };

        enum class DataType : u8 {
            Byte     = 0,
            Short    = 1,
            Int      = 2,
            Float    = 3,
            String   = 4,
            BlockPos = 6,
            Int64    = 7,
            Vec3     = 8,
        };

        class DataTypeMap
        {
        public:
            template <typename T>
            static DataType typeFor();
        };

        class DataItemBase
        {
        public:
            DataItemBase(DataType type, short id) :
                mType(type),
                mId(id),
                mDirty(true)
            {
            }

            virtual ~DataItemBase() = default;

            DataType getType()
            {
                return mType;
            }

            short getId()
            {
                return mId;
            }

            bool isDirty()
            {
                return mDirty;
            }

            void setDirty()
            {
                mDirty = true;
            }

            void resetDirty()
            {
                mDirty = false;
            }

        private:
            DataType mType;    // +0x4
            short    mId;    // +0x6
            bool     mDirty;    // +0x8
        };

        template <typename T>
        class DataItem : public DataItemBase
        {
            USE_GAME_ALLOCATOR
        public:
            DataItem(DataType type, short id, const T &data) :
                DataItemBase(type, id), mData(data) {}

            DataItem(const DataItem &other) :
                DataItemBase(other.mType, other.mId), mData(other.mData) {}

            virtual ~DataItem() override = default;
            virtual void Unknown1()      = delete;

            virtual gstd::unique_ptr<DataItem> copy()
            {
                return gstd::make_unique<DataItem>(*this);
            }

            virtual void Unknown2() = delete;
            virtual void Unknown3() = delete;

            T mData;
        };

        SynchedEntityData();

        void          setDirty(DataItemBase &item);
        void          resetDirty();
        DataItemBase *_find(short id) const;
        DataItemBase *_get(short id) const;

        template <typename T>
        void set(short id, const T &data)
        {
            DataItemBase *item = _get(id);
            if (!item)
            {
                LOG_V(0x40000000, LogLevel::Error, "DataItem not found!\n");
            }
            else if (item->getType() == DataTypeMap::typeFor<T>())
            {
                DataItem<T> *target = reinterpret_cast<DataItem<T> *>(item);
                if (target->mData != data)
                {
                    target->mData = data;
                    target->setDirty();

                    short _id = target->getId();

                    if (mMinDirty >= _id)
                    {
                        mMinDirty = _id;
                    }
                    if (mMaxDirty <= _id)
                    {
                        mMaxDirty = _id;
                    }
                }
            }
            else
            {
                LOG(validType, "Wrong value type for this ID!");
            }
        }

        char          getByte(short id) const;
        short         getShort(short id) const;
        int           getInt(short id) const;
        float         getFloat(short id) const;
        gstd::string &getString(short id) const;
        s64           getInt64(short id) const;

        template <typename T>
        bool getFlag(short id, int flag)
        {
            DataItemBase *item = _find(id);

            if (!item)
                return false;

            ASSERT(_find(id)->getType() == DataTypeMap::typeFor<T>(), "Wrong value type for this ID!");
            return reinterpret_cast<DataItem<T> *>(item)->mData & (1 << flag);
        }

        template <typename T>
        void setFlag(short id, int flag)
        {
            ASSERT(_find(id)->getType() == DataTypeMap::typeFor<T>(), "Wrong value type for this ID!");

            DataItem<T> *item     = reinterpret_cast<DataItem<T> *>(_get(id));
            bool         prevFlag = item->mData & flag;
            item->mData |= (1 << flag);

            if ((item->mData & flag) != prevFlag)
                item->setDirty();
        }

        template <typename T>
        void clearFlag(short id, int flag)
        {
            ASSERT(_find(id)->getType() == DataTypeMap::typeFor<T>(), "Wrong value type for this ID!");

            DataItem<T> *item     = reinterpret_cast<DataItem<T> *>(_get(id));
            bool         prevFlag = item->mData & flag;
            item->mData &= ~(1 << flag);

            if ((item->mData & flag) != prevFlag)
                item->setDirty();
        }

    private:
        gstd::vector<gstd::unique_ptr<DataItemBase>> mDataItems;
        short                                        mMinDirty;
        short                                        mMaxDirty;
    };

#define MAPPING(type, enum)                                                            \
    template <>                                                                        \
    inline SynchedEntityData::DataType SynchedEntityData::DataTypeMap::typeFor<type>() \
    {                                                                                  \
        return enum;                                                                   \
    }

    MAPPING(char, SynchedEntityData::DataType::Byte)
    MAPPING(short, SynchedEntityData::DataType::Short)
    MAPPING(int, SynchedEntityData::DataType::Int)
    MAPPING(float, SynchedEntityData::DataType::Float)
    MAPPING(gstd::string, SynchedEntityData::DataType::String)
    MAPPING(BlockPos, SynchedEntityData::DataType::BlockPos)
    MAPPING(s64, SynchedEntityData::DataType::Int64)
    MAPPING(Vec3<float>, SynchedEntityData::DataType::Vec3)

}    // namespace MC3DSPluginFramework