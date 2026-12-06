#pragma once

#include <algorithm>
#include <stddef.h>

namespace MC3DSPluginFramework::gstd
{
    struct test_allocator
    {
        static void *allocate(size_t s)
        {
            return malloc(s);
        }

        static void deallocate(void *m)
        {
            free(m);
        }
    };

    template <typename _NodeTp, typename _Alloc>
    struct _Node_chunk
    {
        using node = _NodeTp;

        _Node_chunk(_Node_chunk *next, size_t n)
        {
            _M_next  = next;
            _M_size  = n;
            _M_nodes = reinterpret_cast<node *>(_Alloc::allocate(sizeof(node) * n));
        }

        _Node_chunk *_M_next;
        size_t       _M_size;
        node        *_M_nodes;
    };

    template <typename _NodeTp, typename _HeaderTp, typename _Alloc>
    class _Node_pool
    {
    public:
        using node   = _NodeTp;
        using chunk  = _Node_chunk<node, _Alloc>;
        using header = _HeaderTp;

        _Node_pool(size_t n)
        {
            _M_chunk  = nullptr;
            _M_free   = nullptr;
            _M_cur    = nullptr;
            _M_end    = nullptr;
            _M_header = nullptr;

            reserve(n);
            make_header();
        }

        ~_Node_pool()
        {
            node::link(_M_header) = _M_cur;
            _M_cur                = _M_header;

            chunk *cur = _M_chunk;
            while (cur)
            {
                _M_chunk = cur->_M_next;
                _Alloc::deallocate(cur->_M_nodes);
                _Alloc::deallocate(cur);
                cur = _M_chunk;
            }
        }

        _Node_pool(const _Node_pool &rhs) = delete;

        _Node_pool(_Node_pool &&rhs)
        {
            this->_M_node_chunk = std::move(rhs._M_chunk);
            this->_M_free       = std::move(rhs._M_free);
            this->_M_cur        = std::move(rhs._M_cur);
            this->_M_end        = std::move(rhs._M_end);
            this->_M_header     = std::move(rhs._M_header);
        }

        _Node_pool &operator=(const _Node_pool &rhs) = delete;

        _Node_pool &operator=(_Node_pool &&rhs)
        {
            this->_M_node_chunk = std::move(rhs._M_chunk);
            this->_M_free       = std::move(rhs._M_free);
            this->_M_cur        = std::move(rhs._M_cur);
            this->_M_end        = std::move(rhs._M_end);
            this->_M_header     = std::move(rhs._M_header);
        }

        void push(node *n)
        {
            node::link(n) = _M_free;
            _M_free       = n;
        }

        node *pop()
        {
            node *n = _M_free;

            if (n)
                _M_free = reinterpret_cast<node *>(node::link(n));

            return n;
        }

        void reserve(size_t n)
        {
            if (_M_chunk)
                return;

            _M_chunk = alloc(n);

            node *begin = _M_chunk->_M_nodes;
            _M_cur      = begin;
            _M_end      = begin + n;
        }

        chunk *alloc(size_t n)
        {
            return new (_Alloc::allocate(sizeof(chunk))) chunk(_M_chunk, n);
        }

        node *get()
        {
            // フリーリストから確保
            if (node *n = pop())
                return n;

            // 残ってるノードから確保
            if (_M_cur != _M_end)
                return _M_cur++;

            size_t count = 0;

            // 初回は1ノードだけ
            if (!_M_chunk)
                count = 1;

            // 2回目以降は一度に複数確保
            else
            {
                size_t size = _M_chunk->_M_size;
                size_t grow = size + (size >> 1) + (size >> 3);
                count       = std::max(size + 1, grow);
            }

            _M_chunk = alloc(count);

            node *begin = _M_chunk->_M_nodes;
            _M_cur      = begin + 1;
            _M_end      = begin + count;

            return begin;
        }

        void make_header()
        {
            if (_M_header)
                return;

            _M_header = new (reinterpret_cast<void *>(get())) header();
        }

        chunk  *_M_chunk;    // +0x0
        node   *_M_free;    // +0x4
        node   *_M_cur;    // +0x8
        node   *_M_end;    // +0xC
        header *_M_header;    // +0x10
    };
}    // namespace MC3DSPluginFramework::gstd