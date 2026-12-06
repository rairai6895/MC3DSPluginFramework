#pragma once

#include "../RakMemoryOverride.hpp"
#include <types.h>

namespace MC3DSPluginFramework::RakNet::DataStructures
{
    template <typename MemoryBlockType>
    class MemoryPool
    {
    public:
        struct Page;
        struct MemoryWithPage
        {
            MemoryBlockType userMemory;
            Page           *parentPage;
        };

        struct Page
        {
            MemoryWithPage **availableStack;
            int              availableStackSize;
            MemoryWithPage  *block;
            Page            *next, *prev;
        };

        bool InitPage(Page *page, Page *prev, const char *file, unsigned int line)
        {
            page->block = reinterpret_cast<MemoryWithPage *>(rakMalloc(memoryPoolPageSize, file, line));

            if (!page->block)
                return false;

            int count            = memoryPoolPageSize / sizeof(MemoryWithPage);
            page->availableStack = reinterpret_cast<MemoryWithPage **>(rakMalloc(sizeof(MemoryWithPage *) * count, file, line));

            if (!page->availableStack)
            {
                rakFree(page->block, file, line);
                return false;
            }

            for (int i = 0; i < count; ++i)
            {
                page->block[i].parentPage = page;
                page->availableStack[i]   = &page->block[i];
            }

            page->availableStackSize = count;
            page->next               = availablePages;
            page->prev               = prev;
            return true;
        }

        int BlocksPerPage() const
        {
            return memoryPoolPageSize / sizeof(MemoryWithPage);
        }

        MemoryBlockType *Allocate(const char *file, unsigned int line)
        {
            if (availablePagesSize > 0)
            {
                Page           *cur = availablePages;
                MemoryWithPage *ret = cur->availableStack[--(cur->availableStackSize)];

                if (cur->availableStackSize == 0)
                {
                    --availablePagesSize;
                    availablePages  = cur->next;
                    cur->next->prev = cur->prev;
                    cur->prev->next = cur->next;

                    if (unavailablePagesSize++ == 0)
                    {
                        unavailablePages = cur;
                        cur->next        = cur;
                        cur->prev        = cur;
                    }
                    else
                    {
                        cur->next                    = unavailablePages;
                        cur->prev                    = unavailablePages->prev;
                        unavailablePages->prev->next = cur;
                        unavailablePages->prev       = cur;
                    }
                }
                return &ret->userMemory;
            }

            availablePages = reinterpret_cast<Page *>(rakMalloc(sizeof(Page), file, line));

            if (!availablePages)
                return 0;

            availablePagesSize = 1;

            if (!InitPage(availablePages, availablePages, file, line))
                return 0;

            return &availablePages->availableStack[--availablePages->availableStackSize]->userMemory;
        }

        void Release(MemoryBlockType *m, const char *file, unsigned int line)
        {
            MemoryWithPage *mwp = reinterpret_cast<MemoryWithPage *>(m);
            Page           *cur = mwp->parentPage;

            if (cur->availableStackSize == 0)
            {
                // 満杯だったページに空きができたので unavailable から available へ戻す
                cur->availableStack[cur->availableStackSize++] = mwp;
                unavailablePagesSize--;

                cur->next->prev = cur->prev;
                cur->prev->next = cur->next;

                if (unavailablePagesSize > 0 && cur == unavailablePages)
                    unavailablePages = unavailablePages->next;

                if (availablePagesSize++ == 0)
                {
                    availablePages = cur;
                    cur->next      = cur;
                    cur->prev      = cur;
                }
                else
                {
                    cur->next                  = availablePages;
                    cur->prev                  = availablePages->prev;
                    availablePages->prev->next = cur;
                    availablePages->prev       = cur;
                }
            }
            else
            {
                cur->availableStack[cur->availableStackSize++] = mwp;

                if (cur->availableStackSize == BlocksPerPage() && availablePagesSize >= 4)
                {
                    if (cur == availablePages)
                        availablePages = cur->next;

                    cur->prev->next = cur->next;
                    cur->next->prev = cur->prev;
                    availablePagesSize--;

                    rakFree(cur->availableStack, file, line);
                    rakFree(cur->block, file, line);
                    rakFree(cur, file, line);
                }
            }
        }

    private:
        Page  *availablePages;
        Page  *unavailablePages;
        size_t availablePagesSize;
        size_t unavailablePagesSize;
        size_t memoryPoolPageSize;
    };
}    // namespace MC3DSPluginFramework::RakNet::DataStructures