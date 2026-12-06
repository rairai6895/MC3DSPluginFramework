#pragma once

#include "gstd_rbtree.hpp"

namespace MC3DSPluginFramework::gstd
{
    template <typename _Key, typename _Tp, typename _Alloc = test_allocator>
    class multimap
    {
        using key_type    = _Key;
        using mapped_type = _Tp;
        using value_type  = std::pair<const key_type, mapped_type>;

        using _Rep_type = _Rb_tree<_Key, value_type, std::_Select1st<value_type>, _Alloc>;
        using node      = _Rep_type::node;

    public:
        using iterator       = _Rep_type::iterator;
        using const_iterator = _Rep_type::const_iterator;
        using insert_result  = std::pair<iterator, bool>;

    private:
        _Rep_type _M_t;

    public:
        multimap() :
            _M_t(true)
        {
        }

        multimap(const value_type &item) :
            _M_t(true, item)
        {
        }

        multimap(value_type &&item) :
            _M_t(true, std::move(item))
        {
        }

        multimap(std::initializer_list<value_type> list) :
            _M_t(true, list)
        {
        }

        multimap(multimap &&other) :
            _M_t(std::move(other._M_t))
        {
        }

        multimap(const multimap &)               = default;
        multimap &operator=(const multimap &rhs) = default;

        multimap &operator=(multimap &&other)
        {
            if (this != &other)
                _M_t = std::move(other._M_t);

            return *this;
        }

        ~multimap() = default;

        iterator begin()
        {
            return _M_t.begin();
        }

        iterator end()
        {
            return _M_t.end();
        }

        const_iterator begin() const
        {
            return _M_t.begin();
        }

        const_iterator end() const
        {
            return _M_t.end();
        }

        size_t size() const
        {
            return _M_t.size();
        }

        bool empty() const
        {
            return _M_t.empty();
        }

        iterator find(const key_type &key)
        {
            return _M_t.find(key);
        }

        const_iterator find(const key_type &key) const
        {
            return _M_t.find(key);
        }

        iterator lower_bound(const key_type &key)
        {
            return _M_t.lower_bound(key);
        }

        const_iterator lower_bound(const key_type &key) const
        {
            return _M_t.lower_bound(key);
        }

        insert_result insert(const value_type &__x)
        {
            return _M_t._M_insert_unique_or_equal(__x);
        }

        insert_result insert(value_type &&__x)
        {
            return _M_t._M_insert_unique_or_equal(std::move(__x));
        }

        void insert(std::initializer_list<value_type> __list)
        {
            for (auto it = __list.begin(); it < __list.end(); ++it)
                insert(std::move(*it));
        }

        iterator erase(iterator pos)
        {
            return _M_t.erase(pos);
        }

        void clear()
        {
            _M_t.clear();
        }

        mapped_type &operator[](const key_type &__k)
        {
            iterator it = lower_bound(__k);

            if (it == end() || __k < (*it).first)
            {
                insert_result res = insert(value_type(std::piecewise_construct, std::forward_as_tuple(__k), std::tuple<>()));
                it                = res.first;
            }

            return it->second;
        }

        mapped_type &operator[](key_type &&__k)
        {
            iterator it = lower_bound(__k);

            if (it == end() || __k < (*it).first)
            {
                insert_result res = insert(value_type(std::piecewise_construct, std::forward_as_tuple(std::move(__k)), std::tuple<>()));
                it                = res.first;
            }

            return it->second;
        }

        template <typename... _Args>
        iterator emplace(_Args &&...__args)
        {
            return _M_t._M_emplace(std::forward<_Args>(__args)...).first;
        }

        template <typename... _Args>
        iterator emplace_hint(const_iterator __pos, _Args &&...__args)
        {
            return _M_t._M_emplace_hint_equal(__pos, std::forward<_Args>(__args)...).first;
        }
    };
}    // namespace MC3DSPluginFramework::gstd