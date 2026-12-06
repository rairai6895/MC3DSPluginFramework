#pragma once

#include "DS_OrderedList.hpp"

namespace MC3DSPluginFramework::RakNet::DataStructures
{
    template <class range_type>
    struct RangeNode
    {
        RangeNode() {}
        ~RangeNode() {}
        RangeNode(range_type min, range_type max)
        {
            minIndex = min;
            maxIndex = max;
        }
        range_type minIndex;
        range_type maxIndex;
    };

    template <class range_type>
    int RangeNodeComp(const range_type &a, const RangeNode<range_type> &b)
    {
        if (a < b.minIndex)
            return -1;
        if (a == b.minIndex)
            return 0;
        return 1;
    }

    template <class range_type>
    class RangeList
    {
    public:
    private:
        OrderedList<range_type, RangeNode<range_type>, RangeNodeComp<range_type>> ranges;
    };
}    // namespace MC3DSPluginFramework::RakNet::DataStructures