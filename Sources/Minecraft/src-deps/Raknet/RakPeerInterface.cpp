#include "RakPeerInterface.hpp"
#include "RakPeer.hpp"

namespace MC3DSPluginFramework::RakNet
{
    // FUN_0x609E64
    RakPeerInterface *RakPeerInterface::GetInstance()
    {
        return new RakPeer();
    }
}    // namespace MC3DSPluginFramework::RakNet