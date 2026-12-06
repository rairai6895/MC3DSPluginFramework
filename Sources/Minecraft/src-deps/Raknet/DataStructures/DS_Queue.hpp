#pragma once

#include <types.h>

namespace MC3DSPluginFramework::RakNet::DataStructures
{
    template <typename queue_type>
    class Queue
    {
    public:
        void Push(const queue_type &input, const char *file, unsigned int line)
        {
            if (allocation_size == 0)
            {
                array           = new queue_type[16];    // 0x40 バイト
                head            = 0;
                tail            = 1;
                array[0]        = input;
                allocation_size = 16;
                return;
            }

            array[tail++] = input;

            if (tail == allocation_size)
                tail = 0;

            if (tail == head)
            {
                queue_type *newArray = new queue_type[allocation_size * 2];

                if (!newArray)
                    return;

                for (int i = 0; i < allocation_size; ++i)
                    newArray[i] = array[(head + i) % allocation_size];

                head = 0;
                tail = allocation_size;
                allocation_size *= 2;
                delete[] array;
                array = newArray;
            }
        }

        queue_type Pop()
        {
            if (++head == allocation_size)
                head = 0;

            if (head == 0)
                return (queue_type)array[allocation_size - 1];

            return (queue_type)array[head - 1];
        }

        bool IsEmpty() const
        {
            return head == tail;
        }

        size_t Size() const
        {
            return (head <= tail) ? tail - head : allocation_size - head + tail;
        }

        queue_type &operator[](size_t position) const
        {
            if (head + position >= allocation_size)
                return array[head + position - allocation_size];
            else
                return array[head + position];
        }

    private:
        queue_type *array;
        size_t      head;
        size_t      tail;
        size_t      allocation_size;
    };
}    // namespace MC3DSPluginFramework::RakNet::DataStructures