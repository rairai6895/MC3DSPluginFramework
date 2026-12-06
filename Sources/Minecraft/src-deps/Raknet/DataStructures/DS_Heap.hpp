#pragma once

#include "DS_List.hpp"

namespace MC3DSPluginFramework::RakNet::DataStructures
{
    template <class weight_type, class data_type, bool isMaxHeap>
    class Heap
    {
    public:
        struct HeapNode
        {
            HeapNode()
            {
            }

            HeapNode(const weight_type &w, const data_type &d) :
                weight(w), data(d)
            {
            }

            weight_type weight;
            data_type   data;
        };

    private:
        List<HeapNode> heap;
        bool           optimizeNextSeriesPush;
    };
}    // namespace MC3DSPluginFramework::RakNet::DataStructures