#pragma once

#include "../../Network/Connector.hpp"

namespace MC3DSPluginFramework
{
    class Level;

    namespace Social
    {
        // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src\\common\\client\\social\\Multiplayer.cpp
        class Multiplayer : public Connector::ConnectionStateListener
        {
        public:
            void onEnterLevel(Level *level)
            {
                reinterpret_cast<void (*)(Multiplayer *, Level *)>(0x6233E4)(this, level);
            }

        private:
            // 0x9DAE2C
            // 0x9DAE40
        };
    }    // namespace Social

}    // namespace MC3DSPluginFramework