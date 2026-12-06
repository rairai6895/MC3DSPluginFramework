#pragma once

#include "SimpleMutex.hpp"

namespace MC3DSPluginFramework::RakNet
{
    class SignaledEvent
    {
    public:
    private:
        SimpleMutex isSignaledMutex;
        bool        isSignaled;
    };
}    // namespace MC3DSPluginFramework::RakNet