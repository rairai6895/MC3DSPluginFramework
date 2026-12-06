#pragma once

#include "Minecraft/gstd/gstd_alloc.hpp"
#include <types.h>

namespace MC3DSPluginFramework::RakNet::DataStructures
{
    template <class list_type>
    struct List
    {
        list_type *listArray;
        size_t     list_size;
        size_t     allocation_size;

        void destructItem(list_type &item)
        {
            item.~T();
        }

        void clear()
        {
            for (int i = 0; i < list_size; ++i)
            {
                destructItem(listArray[i]);
            }

            if (allocation_size)
            {
                gstd::free(listArray);
                listArray       = nullptr;
                list_size       = 0;
                allocation_size = 0;
            }
        }

        list_type &operator[](size_t position) const
        {
            return listArray[position];
        }

        size_t Size() const
        {
            return list_size;
        }
    };
}    // namespace MC3DSPluginFramework::RakNet::DataStructures