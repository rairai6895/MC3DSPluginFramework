#pragma once

#include "Minecraft/Common/Client/Gui/Screens/SystemMessagesScreen.hpp"
#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/gstd/gstd.hpp"
#include "Minecraft/gstd/gstd_multimap.hpp"

namespace MC3DSPluginFramework
{
    class GameRule
    {
        USE_GAME_ALLOCATOR
    public:
        enum class Type : u8 {
            Bool  = 1,
            Int   = 2,
            Float = 3,
        };

        static inline const gstd::string
            &commandblockoutput      = *(gstd::string *)0xA351C4,
            &dodaylightcycle         = *(gstd::string *)0xA351C8,
            &doentitydrops           = *(gstd::string *)0xA351CC,
            &dofiretick              = *(gstd::string *)0xA351D0,
            &domobloot               = *(gstd::string *)0xA351D4,
            &domobspawning           = *(gstd::string *)0xA351D8,
            &dotiledrops             = *(gstd::string *)0xA351DC,
            &doweathercycle          = *(gstd::string *)0xA351E0,
            &drowningdamage          = *(gstd::string *)0xA351E4,
            &falldamage              = *(gstd::string *)0xA351E8,
            &firedamage              = *(gstd::string *)0xA351EC,
            &keepinventory           = *(gstd::string *)0xA351F0,
            &movgriefing             = *(gstd::string *)0xA351F4,
            &pvp                     = *(gstd::string *)0xA351F8,
            &sendcommandfeedback     = *(gstd::string *)0xA351FC,
            &globalmute              = *(gstd::string *)0xA35200,
            &allowdestructiveobjects = *(gstd::string *)0xA35204,
            &allowmobs               = *(gstd::string *)0xA35208;

        Type getType()
        {
            return mType;
        }

        // FUN_0x732FA4
        bool getBool()
        {
            return mBool;
        }

        // FUN_0x732F24
        int getInt()
        {
            return mInt;
        }

        // FUN_0x733024
        float getFloat()
        {
            return mFloat;
        }

        // FUN_0x6511E8
        void setBool(bool b)
        {
            ASSERT(mType == Type::Bool, "Type Should be bool");
            mBool = b;
        }

        // FUN_0x651184
        void setInt(int i)
        {
            ASSERT(mType == Type::Int, "Type Should be Int");
            mInt = i;
        }

        // FUN_0x65124C
        void setFloat(float f)
        {
            ASSERT(mType == Type::Float, "Type Should be Float");
            mFloat = f;
        }

    private:
        u8   mUnk1;
        u8   mUnk2;
        Type mType;
        u8   mUnk3;
        union {
            bool  mBool;
            int   mInt;
            float mFloat;
        };
    };

    // 変更後のルールはおそらく全てセーブデータに保存される。

    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\world\\level\\storage\\GameRules.cpp"
    class GameRules
    {
    public:
        bool getBool(gstd::string rule) const
        {
            return reinterpret_cast<bool (*)(const GameRules *, gstd::string)>(0x73D1F8)(this, rule);
        }

        void setBool(gstd::string rule, bool set)
        {
            auto it = mRules.find(rule);

            if ((it != mRules.end()) && (it->second.getType() == GameRule::Type::Bool))
                it->second.setBool(set);
        }

    private:
        gstd::multimap<gstd::string, GameRule> mRules;
    };

}    // namespace MC3DSPluginFramework