#pragma once

#include "gstd_alloc.hpp"
#include "gstd_allocator.hpp"
#include <deque>

namespace MC3DSPluginFramework::gstd
{
    template <typename _Tp, typename _Alloc>
    class _Deque_base
    {
    public:
        using _Tp_alloc_type = __gnu_cxx::__alloc_traits<_Alloc>::template rebind<_Tp>::other;
        using _Alloc_traits  = __gnu_cxx::__alloc_traits<_Tp_alloc_type>;

        using _Ptr       = _Alloc_traits::pointer;
        using _Ptr_const = _Alloc_traits::const_pointer;

        using _Map_alloc_type   = _Alloc_traits::template rebind<_Ptr>::other;
        using _Map_alloc_traits = __gnu_cxx::__alloc_traits<_Map_alloc_type>;

        using iterator       = std::_Deque_iterator<_Tp, _Tp &, _Ptr>;
        using const_iterator = std::_Deque_iterator<_Tp, const _Tp &, _Ptr_const>;

        using _Map_pointer = iterator::_Map_pointer;

        struct _Deque_impl_data
        {
            iterator     _M_start;    // +0x0
            iterator     _M_finish;    // +0x10
            size_t       _M_size;    // +0x20
            _Map_pointer _M_map;    // +0x24
            size_t       _M_capacity;    // +0x28

            _Deque_impl_data() :
                _M_start(), _M_finish(), _M_size(), _M_map(), _M_capacity() {}

            _Deque_impl_data(const _Deque_impl_data &)            = default;
            _Deque_impl_data &operator=(const _Deque_impl_data &) = default;

            _Deque_impl_data(_Deque_impl_data &&__x) noexcept :
                _Deque_impl_data(__x)
            {
                __x = _Deque_impl_data();
            }

            void _M_swap_data(_Deque_impl_data &__x)
            {
                std::swap(*this, __x);
            }
        };

        struct _Deque_impl : public _Tp_alloc_type, public _Deque_impl_data
        {
            _Deque_impl() noexcept(std::is_nothrow_default_constructible<_Tp_alloc_type>::value) :
                _Tp_alloc_type() {}

            _Deque_impl(const _Tp_alloc_type &__a) noexcept :
                _Tp_alloc_type(__a) {}

            _Deque_impl(_Deque_impl &&) = default;

            _Deque_impl(_Tp_alloc_type &&__a) noexcept :
                _Tp_alloc_type(std::move(__a)) {}

            _Deque_impl(_Deque_impl &&__d, _Tp_alloc_type &&__a) :
                _Tp_alloc_type(std::move(__a)), _Deque_impl_data(std::move(__d)) {}
        };

        _Deque_impl _M_impl;

        _Tp_alloc_type &_M_get_Tp_allocator()
        {
            return this->_M_impl;
        }

        const _Tp_alloc_type &_M_get_Tp_allocator() const
        {
            return this->_M_impl;
        }

        _Map_alloc_type _M_get_map_allocator() const
        {
            return _Map_alloc_type(_M_get_Tp_allocator());
        }

        _Ptr _M_allocate_node()
        {
            return _Alloc_traits::allocate(_M_impl, 1);
        }

        void _M_deallocate_node(_Ptr __p) noexcept
        {
            _Alloc_traits::deallocate(_M_impl, __p, 1);
        }

        _Map_pointer _M_allocate_map(size_t __n)
        {
            _Map_alloc_type __map_alloc = _M_get_map_allocator();
            return _Map_alloc_traits::allocate(__map_alloc, __n);
        }

        void _M_deallocate_map(_Map_pointer __p, size_t __n) noexcept
        {
            _Map_alloc_type __map_alloc = _M_get_map_allocator();
            _Map_alloc_traits::deallocate(__map_alloc, __p, __n);
        }
    };

    template <typename _Tp, typename _Alloc = gstd::allocator<_Tp>>
    class deque : protected _Deque_base<_Tp, _Alloc>
    {
    public:
        using _Base          = _Deque_base<_Tp, _Alloc>;
        using _Map_pointer   = _Base::_Map_pointer;
        using iterator       = _Base::iterator;
        using const_iterator = _Base::const_iterator;

        using value_type = _Tp;
        using pointer    = _Base::_Ptr;

    public:
        deque() = default;

        ~deque()
        {
            while (true)
            {
                if (!this->_M_impl._M_size)
                    return;

                pointer &cur = this->_M_impl._M_start._M_cur;

                do
                {
                    cur->~_Tp();

                    if (!--this->_M_impl._M_size)
                        break;

                } while (++cur != this->_M_impl._M_start._M_last);

                this->_M_deallocate_node(*(this->_M_impl._M_start._M_node++));

                if (!this->_M_impl._M_size)
                {
                    this->_M_impl._M_finish._M_cur   = nullptr;
                    this->_M_impl._M_finish._M_first = nullptr;
                    this->_M_impl._M_finish._M_last  = nullptr;
                    this->_M_impl._M_finish._M_node  = nullptr;
                    this->_M_impl._M_start._M_cur    = nullptr;
                    this->_M_impl._M_start._M_first  = nullptr;
                    this->_M_impl._M_start._M_last   = nullptr;
                    this->_M_impl._M_start._M_node   = nullptr;
                    this->_M_deallocate_map(this->_M_impl._M_map, this->_M_impl._M_capacity + 1);
                }
                else
                {
                    if (!this->_M_impl._M_start._M_node)
                        this->_M_impl._M_start._M_first = this->_M_impl._M_start._M_last = nullptr;
                    else
                        this->_M_impl._M_start._M_last = (this->_M_impl._M_start._M_first = *this->_M_impl._M_start._M_node) + 1;

                    this->_M_impl._M_start._M_cur = *this->_M_impl._M_start._M_node;
                }
            }
        }

        size_t size() const
        {
            return this->_M_impl._M_size;
        }

        bool empty() const
        {
            return !size();
        }

        iterator begin()
        {
            return this->_M_impl._M_start;
        }

        iterator end()
        {
            return this->_M_impl._M_finish;
        }

        value_type &operator[](size_t i)
        {
            return this->_M_impl._M_start[i];
        }

        value_type &front()
        {
            return *begin();
        }

        void push_back(const value_type &item)
        {
            emplace_back(item);
        }

        void push_back(value_type &&item)
        {
            emplace_back(std::move(item));
        }

        template <typename... Args>
        void emplace_back(Args &&...args)
        {
            if (this->_M_impl._M_size == 0 || this->_M_impl._M_finish._M_cur == this->_M_impl._M_finish._M_last)
            {
                pointer newItem = this->_M_allocate_node();
                if (this->_M_impl._M_size == 0)
                {
                    this->_M_impl._M_map             = this->_M_allocate_map(2);
                    this->_M_impl._M_capacity        = 1;
                    this->_M_impl._M_map[0]          = newItem;
                    this->_M_impl._M_start._M_cur    = newItem;
                    this->_M_impl._M_start._M_first  = newItem;
                    this->_M_impl._M_start._M_last   = newItem + 1;
                    this->_M_impl._M_start._M_node   = this->_M_impl._M_map;
                    this->_M_impl._M_finish._M_cur   = this->_M_impl._M_start._M_cur;
                    this->_M_impl._M_finish._M_first = this->_M_impl._M_start._M_first;
                    this->_M_impl._M_finish._M_last  = this->_M_impl._M_start._M_last;
                    this->_M_impl._M_finish._M_node  = this->_M_impl._M_map;
                    this->_M_impl._M_map[1]          = nullptr;
                }
                else
                {
                    _Map_pointer end = this->_M_impl._M_map + this->_M_impl._M_capacity - 1;
                    if (end == this->_M_impl._M_finish._M_node)
                    {
                        int elm_count    = this->_M_impl._M_finish._M_node - this->_M_impl._M_start._M_node;
                        int new_capa     = elm_count * 2 + 2;
                        int offset_index = new_capa / 4;

                        _Map_pointer newList = this->_M_allocate_map(new_capa + 1);

                        _Map_pointer newList_cur = newList + offset_index;

                        for (auto cur = this->_M_impl._M_start._M_node; cur != this->_M_impl._M_finish._M_node + 1; ++cur)
                        {
                            *newList_cur = *cur;
                            ++newList_cur;
                        }

                        this->_M_deallocate_map(this->_M_impl._M_map, this->_M_impl._M_capacity + 1);
                        this->_M_impl._M_map = newList;

                        this->_M_impl._M_map[elm_count + (offset_index) + 1] = newItem;

                        _Map_pointer start = this->_M_impl._M_map + offset_index;

                        this->_M_impl._M_start._M_last = (this->_M_impl._M_start._M_first = *start) + 1;
                        this->_M_impl._M_start._M_node = start;
                        this->_M_impl._M_finish._M_cur = newItem;

                        _Map_pointer last = this->_M_impl._M_map + offset_index + elm_count + 1;

                        this->_M_impl._M_finish._M_last = (this->_M_impl._M_finish._M_first = *last) + 1;
                        this->_M_impl._M_finish._M_node = last;
                        last[1]                         = 0;
                        this->_M_impl._M_capacity       = new_capa;
                    }
                    else
                    {
                        this->_M_impl._M_finish._M_node[1] = newItem;
                        ++this->_M_impl._M_finish._M_node;
                        this->_M_impl._M_finish._M_first   = *this->_M_impl._M_finish._M_node;
                        this->_M_impl._M_finish._M_last    = (*this->_M_impl._M_finish._M_node) + 1;
                        this->_M_impl._M_finish._M_cur     = newItem;
                        this->_M_impl._M_finish._M_node[1] = 0;
                    }
                }
            }

            new (this->_M_impl._M_finish._M_cur) _Tp(std::forward<Args>(args)...);
            ++this->_M_impl._M_finish._M_cur;

            ++this->_M_impl._M_size;
        }

        void pop_front()
        {
            pointer target_elem           = this->_M_impl._M_start._M_cur;
            this->_M_impl._M_start._M_cur = target_elem + 1;
            --this->_M_impl._M_size;

            target_elem->~value_type();

            if (this->_M_impl._M_size == 0 || (this->_M_impl._M_start._M_cur == this->_M_impl._M_start._M_last))
            {
                this->_M_deallocate_node(*(this->_M_impl._M_start._M_node++));

                if (this->_M_impl._M_size == 0)
                {
                    this->_M_impl._M_finish._M_cur   = nullptr;
                    this->_M_impl._M_finish._M_first = nullptr;
                    this->_M_impl._M_finish._M_last  = nullptr;
                    this->_M_impl._M_finish._M_node  = nullptr;
                    this->_M_impl._M_start._M_cur    = nullptr;
                    this->_M_impl._M_start._M_first  = nullptr;
                    this->_M_impl._M_start._M_last   = nullptr;
                    this->_M_impl._M_start._M_node   = nullptr;
                    this->_M_deallocate_map(this->_M_impl._M_map, this->_M_impl._M_capacity + 1);
                }
                else
                {
                    this->_M_impl._M_start._M_cur = *this->_M_impl._M_start._M_node;
                    if (this->_M_impl._M_start._M_node == nullptr)
                    {
                        this->_M_impl._M_start._M_first = nullptr;
                        this->_M_impl._M_start._M_last  = nullptr;
                    }
                    else
                    {
                        this->_M_impl._M_start._M_first = this->_M_impl._M_start._M_cur;
                        this->_M_impl._M_start._M_last  = this->_M_impl._M_start._M_cur + 1;
                    }
                }
            }
        }

        void pop_back()
        {
            --this->_M_impl._M_size;

            pointer target_elem            = this->_M_impl._M_finish._M_cur - 1;
            this->_M_impl._M_finish._M_cur = target_elem;

            target_elem->~value_type();

            if (this->_M_impl._M_size == 0 || this->_M_impl._M_finish._M_cur == this->_M_impl._M_finish._M_first)
            {
                this->_M_deallocate_node(*(this->_M_impl._M_finish._M_node--));

                if (this->_M_impl._M_size == 0)
                {
                    this->_M_impl._M_finish._M_cur   = nullptr;
                    this->_M_impl._M_finish._M_first = nullptr;
                    this->_M_impl._M_finish._M_last  = nullptr;
                    this->_M_impl._M_finish._M_node  = nullptr;
                    this->_M_impl._M_start._M_cur    = nullptr;
                    this->_M_impl._M_start._M_first  = nullptr;
                    this->_M_impl._M_start._M_last   = nullptr;
                    this->_M_impl._M_start._M_node   = nullptr;
                    this->_M_deallocate_map(this->_M_impl._M_map, this->_M_impl._M_capacity + 1);
                }
                else
                {
                    if (this->_M_impl._M_finish._M_node == nullptr)
                    {
                        this->_M_impl._M_finish._M_cur   = nullptr;
                        this->_M_impl._M_finish._M_last  = nullptr;
                        this->_M_impl._M_finish._M_first = nullptr;
                    }
                    else
                    {
                        this->_M_impl._M_finish._M_first = *this->_M_impl._M_finish._M_node;
                        this->_M_impl._M_finish._M_cur   = this->_M_impl._M_finish._M_first + 1;
                        this->_M_impl._M_finish._M_last  = this->_M_impl._M_finish._M_first + 1;
                    }
                }
            }
        }

        iterator erase(iterator start, iterator finish)
        {
            int count;
            int elems_before;
            int elems_after;

            if (finish._M_node == start._M_node)
                count = finish._M_cur - start._M_cur;
            else
                count = (finish._M_node - start._M_node) - 1 + (finish._M_cur - finish._M_first) + (start._M_last - start._M_cur);

            if (this->_M_impl._M_finish._M_node == finish._M_node)
                elems_after = this->_M_impl._M_finish._M_cur - finish._M_cur;
            else
                elems_after = (this->_M_impl._M_finish._M_node - finish._M_node) - 1 + (this->_M_impl._M_finish._M_cur - this->_M_impl._M_finish._M_first) + (finish._M_last - finish._M_cur);

            if (start._M_node == this->_M_impl._M_start._M_node)
                elems_before = start._M_cur - this->_M_impl._M_start._M_cur;
            else
                elems_before = (start._M_node - this->_M_impl._M_start._M_node) - 1 + (start._M_cur - start._M_first) + (this->_M_impl._M_start._M_last - this->_M_impl._M_start._M_cur);

            if (elems_before < elems_after)
            {
                std::move_backward(this->_M_impl._M_start, start, finish);

                while (count > 0)
                {
                    --count;
                    pop_front();
                }
                return finish;
            }
            else
            {
                std::move(finish, this->_M_impl._M_finish, start);

                while (count > 0)
                {
                    --count;
                    pop_back();
                }
                return start;
            }
        }
    };
}    // namespace MC3DSPluginFramework::gstd