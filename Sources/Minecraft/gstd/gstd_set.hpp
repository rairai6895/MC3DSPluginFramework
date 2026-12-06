#pragma once

#include "gstd_rbtree.hpp"

namespace MC3DSPluginFramework::gstd
{
    template <typename _Key, typename _Alloc = test_allocator>
    class set
    {
    public:
        using key_type       = _Key;
        using value_type     = key_type;
        using _Rep_type      = _Rb_tree<key_type, value_type, std::_Identity<value_type>, _Alloc>;
        using iterator       = _Rep_type::iterator;
        using const_iterator = _Rep_type::const_iterator;
        using insert_result  = std::pair<iterator, bool>;

    private:
        _Rep_type _M_t;

    public:
        set() :
            _M_t(false)
        {
        }

        set(const value_type &item) :
            _M_t(false, item)
        {
        }

        set(value_type &&item) :
            _M_t(false, std::move(item))
        {
        }

        set(std::initializer_list<value_type> list) :
            _M_t(false, list)
        {
        }

        set(set &&other) :
            _M_t(std::move(other._M_t))
        {
        }

        set(const set &)            = default;
        set &operator=(const set &) = default;

        set &operator=(set &&other)
        {
            if (this != &other)
                _M_t = std::move(other._M_t);

            return *this;
        }

        ~set() = default;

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

        iterator lower_bound(const key_type &key)
        {
            return _M_t.lower_bound(key);
        }

        const_iterator lower_bound(const key_type &key) const
        {
            return _M_t.lower_bound(key);
        }

        insert_result insert(const value_type &item)
        {
            return _M_t._M_insert_unique_or_equal(item);
        }

        insert_result insert(value_type &&item)
        {
            return _M_t._M_insert_unique_or_equal(std::move(item));
        }

        void insert(std::initializer_list<value_type> list)
        {
            _M_t._M_insert_unique_or_equal(list);
        }

        iterator erase(iterator pos)
        {
            return _M_t.erase(pos);
        }

        iterator find(const key_type &key)
        {
            return _M_t.find(key);
        }

        const_iterator find(const key_type &key) const
        {
            return _M_t.find(key);
        }
    };
}    // namespace MC3DSPluginFramework::gstd