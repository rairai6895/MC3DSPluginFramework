#pragma once

#include "../SimpleMutex.hpp"
#include "DS_MemoryPool.hpp"
#include "DS_Queue.hpp"

namespace MC3DSPluginFramework::RakNet::DataStructures
{
    template <typename structureType>
    class ThreadsafeAllocatingQueue
    {
    public:
        structureType *Allocate(const char *file, unsigned int line)
        {
            structureType *s;
            memoryPoolMutex.Lock();
            s = memoryPool.Allocate(file, line);
            memoryPoolMutex.Unlock();

            s = new ((void *)s) structureType;

            return s;
        }

        void Deallocate(structureType *s, const char *file, unsigned int line)
        {
            s->~structureType();

            memoryPoolMutex.Lock();
            memoryPool.Release(s, file, line);
            memoryPoolMutex.Unlock();
        }

        void Push(structureType *s)
        {
            queueMutex.Lock();
            queue.Push(s, __FILE__, __LINE__);
            queueMutex.Unlock();
        }

    protected:
        MemoryPool<structureType> memoryPool;
        RakNet::SimpleMutex       memoryPoolMutex;
        Queue<structureType *>    queue;
        RakNet::SimpleMutex       queueMutex;
    };
}    // namespace MC3DSPluginFramework::RakNet::DataStructures