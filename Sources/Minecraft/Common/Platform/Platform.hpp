#pragma once

namespace MC3DSPluginFramework
{
    // maybe
    class Platform
    {
    public:
        static Platform &getInstance()
        {
            return **(Platform **)0xA30CCC;
        }

        int FUN_0018a8d0()
        {
            return reinterpret_cast<int (*)(Platform *)>(0x18A8D0)(this);
        }

        int FUN_0018a510()
        {
            return reinterpret_cast<int (*)(Platform *)>(0x18A510)(this);
        }

    private:
        // 0xA30CCC singleton
        // size 0x258
    };
}    // namespace MC3DSPluginFramework