#include "SubChunk.hpp"

namespace MC3DSPluginFramework
{
    // FUN_0x661CDC
    SubChunk::SubChunk(int p1, int p2)
    {
        // BlockIDのデフォルトコンストラクタで0初期化をしていないから__aeabi_memclrを呼ぶことで二度手間になっている。
        // Runtime::__construct_array(mBlocks, [](void *d) { new (d) BlockID(); }, 1, CHUNK_SIZE); // 0x661CF4

        Runtime::__aeabi_memclr(mBlocks, sizeof(mBlocks));
        Runtime::__aeabi_memclr(&mData, sizeof(mData));

        reinterpret_cast<void (*)(SubChunk *, int, int)>(0x661914)(this, p1, p2);
    }

    void *SubChunk::operator new(size_t s)
    {
        return reinterpret_cast<void *(*)(size_t)>(0x661D80)(s);
    }

    void SubChunk::operator delete(void *m)
    {
        reinterpret_cast<void (*)(void *)>(0x661D70)(m);
    }
}    // namespace MC3DSPluginFramework