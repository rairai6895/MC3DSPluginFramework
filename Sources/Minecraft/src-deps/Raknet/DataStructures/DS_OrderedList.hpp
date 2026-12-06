#pragma once

#include "DS_List.hpp"

namespace MC3DSPluginFramework::RakNet::DataStructures
{
    template <class key_type, class data_type, int (*default_comparison_function)(const key_type &, const data_type &)>
    class OrderedList
    {
    public:
    private:
        List<data_type> orderedList;
    };
}    // namespace MC3DSPluginFramework::RakNet::DataStructures