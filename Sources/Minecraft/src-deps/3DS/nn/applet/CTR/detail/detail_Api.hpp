#pragma once

#include "applet_APPLET.hpp"

namespace nn::applet::CTR::detail
{
    Handle &s_Mutex = *(Handle *)0xA35DF0;

    //_ZN2nn6applet3CTR6detail7ConnectEv
    inline void Connect()
    {
        reinterpret_cast<void (*)()>(0x10C64C)();
    }

    // FUN_0x11CB54
    inline void LockAndConnect()
    {
        if (s_Mutex.isValid())
        {
            Result result = nn::svc::WaitSynchronization1(s_Mutex, -1);
            if (result < 0)
            {
                nn::os::CTR::detail::HandleInternalError(result);
            }
        }
        Connect();
    }

    inline void DisconnectAndUnlock()
    {
        reinterpret_cast<void (*)()>(0x11CC44)();
    }

    inline Result SetApplicationCpuTimeLimit(u32 fixed, u32 percent)
    {
        LockAndConnect();
        Result res = APPLET::SetApplicationCpuTimeLimit(fixed, percent);
        DisconnectAndUnlock();
        return res;
    }

}    // namespace nn::applet::CTR::detail