#pragma once

#include "gstd_node.hpp"

namespace MC3DSPluginFramework::gstd
{
    struct _List_node_base
    {
        _List_node_base *_M_next;    // +0x0
        _List_node_base *_M_prev;    // +0x4
    };

    template <typename _Tp, typename _Alloc>
    struct _List_node : public _List_node_base
    {
        _Tp _M_value_field;    // +0x8

        static _List_node_base *&link(_List_node *n)
        {
            return n->_M_next;
        }
    };

    template <typename _Tp, typename _Alloc>
    struct _List_node_header : public _List_node<_Tp, _Alloc>
    {
        _List_node_header()
        {
            _M_reset();
        }

        void _M_reset() noexcept
        {
            _List_node_base::_M_next = this;
            _List_node_base::_M_prev = this;
        }
    };

    template <typename _Tp, typename _Alloc>
    class _List_base
    {

    public:
        using value_type = _Tp;
        using node       = _List_node<value_type, _Alloc>;
        using header     = _List_node_header<value_type, _Alloc>;
        using pool       = _Node_pool<node, header, _Alloc>;

    private:
        template <typename _NodeTp>
        struct _Iterator_base
        {
            _NodeTp *_M_node;

            value_type &operator*() const { return _M_node->_M_value_field; }
            _NodeTp    *operator->() const { return &_M_node->_M_value_field; }

            _Iterator_base &operator++()
            {
                _M_node = _M_node->_M_next;
                return *this;
            }

            _Iterator_base &operator--()
            {
                _M_node = _M_node->_M_prev;
                return *this;
            }

            bool operator==(const _Iterator_base &o) const { return _M_node == o._M_node; }
            bool operator!=(const _Iterator_base &o) const { return _M_node != o._M_node; }
        };

    public:
        using iterator       = _Iterator_base<node>;
        using const_iterator = _Iterator_base<const node>;

    private:
        pool   _M_pool;    // +0x0
        size_t _M_size;    // +0x14

    public:
        _List_base() :
            _M_pool(1),
            _M_size(0)
        {
        }

        ~_List_base()
        {
            erase(begin(), end());
        }

        iterator begin()
        {
            return iterator(static_cast<node *>(_M_pool._M_header->_M_next));
        }

        iterator end()
        {
            return iterator(_M_pool._M_header);
        }

        const_iterator begin() const
        {
            return const_iterator(static_cast<const node *>(_M_pool._M_header->_M_next));
        }

        const_iterator end() const
        {
            return const_iterator(_M_pool._M_header);
        }

        value_type &back()
        {
            return *(end() - 1);
        }

        template <typename... Args>
        iterator emplace(iterator pos, Args &&...args)
        {
            node *n = _M_pool.get();

            ::new (static_cast<void *>(&n->_M_value_field)) value_type(std::forward<Args>(args)...);

            node *next    = pos._M_node;
            node *prev    = static_cast<node *>(next->_M_prev);
            n->_M_next    = next;
            n->_M_prev    = prev;
            prev->_M_next = n;
            next->_M_prev = n;

            ++_M_size;

            return iterator(n);
        }

        template <typename... Args>
        value_type &emplace_back(Args &&...args)
        {
            return *emplace(end(), std::forward<Args>(args)...);
        }

        iterator erase(iterator pos)
        {
            node *n = pos._M_node;
            if (n == _M_pool._M_header)
                return pos;

            node *next    = static_cast<node *>(n->_M_next);
            node *prev    = static_cast<node *>(n->_M_prev);
            prev->_M_next = next;
            next->_M_prev = prev;

            --_M_size;

            n->_M_value_field.~value_type();
            _M_pool.push(n);

            return iterator(next);
        }

        iterator erase(iterator first, iterator last)
        {
            while (first != last)
                first = erase(first);

            return last;
        }

        void clear()
        {
            erase(begin(), end());
        }
    };

    template <typename _Tp, typename _Alloc = test_allocator>
    class list : protected _List_base<_Tp, _Alloc>
    {
        using _Base = _List_base<_Tp, _Alloc>;

    public:
        using value_type     = _Base::value_type;
        using iterator       = _Base::iterator;
        using const_iterator = _Base::const_iterator;

    public:
        list()  = default;
        ~list() = default;

        iterator begin()
        {
            return _Base::begin();
        }

        iterator end()
        {
            return _Base::end();
        }

        const_iterator begin() const
        {
            return _Base::begin();
        }

        const_iterator end() const
        {
            return _Base::end();
        }

        value_type &back()
        {
            return _Base::back();
        }

        template <typename... Args>
        value_type &emplace_back(Args &&...args)
        {
            return _Base::emplace_back(std::forward<Args>(args)...);
        }

        iterator erase(iterator pos)
        {
            return _Base::erase(pos);
        }

        iterator erase(iterator first, iterator last)
        {
            return _Base::erase(first, last);
        }

        void clear()
        {
            _Base::clear();
        }

    private:
    };
}    // namespace MC3DSPluginFramework::gstd