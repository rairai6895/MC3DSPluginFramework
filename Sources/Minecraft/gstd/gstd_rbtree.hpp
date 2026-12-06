#pragma once

// このファイルには libstdc++ (GNU LGPL v3) の std::_Rb_tree を参考にして作成されたクラス, 構造体, 関数が含まれます。
// 元の実装を改変したものには "base by libstdc++" とコメントを記述してあります。
// 改変部分も含め、ライセンス条件に従って使用してください。
// 詳細: https://www.gnu.org/software/libstdc++/

#include "gstd_alloc.hpp"
#include "gstd_node.hpp"
#include <bits/stl_tree.h>
#include <initializer_list>
#include <tuple>

namespace MC3DSPluginFramework::gstd
{
    // base by libstdc++
    template <typename _Val>
    struct _Rb_tree_node : public std::_Rb_tree_node_base
    {
        // C++11の実装と同じ

        _Val _M_value_field;

        _Val *_M_valptr()
        {
            return std::__addressof(_M_value_field);
        }

        const _Val *_M_valptr() const
        {
            return std::__addressof(_M_value_field);
        }

        static std::_Rb_tree_node_base *&link(_Rb_tree_node *n)
        {
            return n->_M_right;
        }
    };

    template <typename _Val>
    struct _Rb_tree_header : public _Rb_tree_node<_Val>
    {
        _Rb_tree_header() noexcept
        {
            std::_Rb_tree_node_base::_M_color = std::_Rb_tree_color::_S_red;
            _M_reset();
        }

        void _M_reset() noexcept
        {
            std::_Rb_tree_node_base::_M_parent = nullptr;
            std::_Rb_tree_node_base::_M_left   = this;
            std::_Rb_tree_node_base::_M_right  = this;
        }
    };

    template <typename _Key, typename _Tp, typename _KeyOfValue, typename _Alloc>
    class _Rb_tree
    {
    public:
        using key_type       = _Key;
        using value_type     = _Tp;
        using iterator       = std::_Rb_tree_iterator<value_type>;
        using const_iterator = std::_Rb_tree_const_iterator<value_type>;
        using _Base_ptr      = iterator::_Base_ptr;
        using node           = _Rb_tree_node<value_type>;
        using header         = _Rb_tree_header<value_type>;
        using pool           = _Node_pool<node, header, _Alloc>;
        using insert_result  = std::pair<iterator, bool>;

        static const key_type &_S_key(std::_Rb_tree_node_base::_Const_Base_ptr __x)
        {
            return _KeyOfValue()(static_cast<const node *>(__x)->_M_value_field);
        }

        _Rb_tree(bool multi) :
            _M_pool(1)
        {
            _M_construct_member(multi);
        }

        _Rb_tree(bool multi, const value_type &item) :
            _M_pool(2)
        {
            _M_construct_member();
            insert(item);
        }

        _Rb_tree(bool multi, value_type &&item) :
            _M_pool(2)
        {
            _M_construct_member(multi);
            insert(std::move(item));
        }

        _Rb_tree(bool multi, std::initializer_list<value_type> list) :
            _M_pool(list.size() + 1)
        {
            _M_construct_member(multi);
            insert(std::move(list));
        }

        _Rb_tree(_Rb_tree &&other)
        {
            _M_pool  = std::move(other._M_pool);
            _M_size  = std::move(other._M_size);
            _M_multi = std::move(other._M_multi);
            m0x19    = std::move(other.m0x19);
        }

        _Rb_tree(const _Rb_tree &__x) :
            _Rb_tree(__x._M_multi)
        {
            if (__x._M_pool._M_header->_M_parent)
                _M_pool._M_header->_M_parent = _M_copy<false>(__x);
        }

        _Rb_tree &operator=(const _Rb_tree &__x)
        {
            if (this != &__x)
            {
                _Reuse_or_alloc_node __roan(*this);
                _M_pool._M_header->_M_reset();
                if (__x._M_pool._M_header->_M_parent)
                    _M_pool._M_header->_M_parent = _M_copy<false>(__x, __roan);
            }

            return *this;
        }

        _Rb_tree &operator=(_Rb_tree &&other)
        {
            if (this != &other)
            {
                _M_pool  = std::move(other._M_pool);
                _M_size  = std::move(other._M_size);
                _M_multi = std::move(other._M_multi);
                m0x19    = std::move(other.m0x19);
            }

            return *this;
        }

        ~_Rb_tree()
        {
            _M_erase(_M_begin());
        }

        node *_M_begin()
        {
            return static_cast<node *>(_M_pool._M_header->_M_parent);
        }

        iterator begin()
        {
            return iterator(_M_pool._M_header->_M_left);
        }

        node *_M_end()
        {
            return static_cast<node *>(_M_pool._M_header);
        }

        iterator end()
        {
            return iterator(_M_pool._M_header);
        }

        const_iterator begin() const
        {
            return const_iterator(_M_pool._M_header->_M_left);
        }

        const_iterator end() const
        {
            return const_iterator(_M_pool._M_header);
        }

        size_t size() const
        {
            return _M_size;
        }

        bool empty() const
        {
            return size() == 0;
        }

        iterator lower_bound(const key_type &key)
        {
            node     *end = this->_M_pool._M_header;
            _Base_ptr cur = end->_M_parent;
            iterator  last(static_cast<_Base_ptr>(end));

            while (cur)
            {
                if (_S_key(cur) < key)
                    cur = cur->_M_right;
                else
                {
                    last = iterator(cur);
                    cur  = cur->_M_left;
                }
            }

            return last;
        }

        const_iterator lower_bound(const key_type &key) const
        {
            node          *end = this->_M_pool._M_header;
            _Base_ptr      cur = end->_M_parent;
            const_iterator last(static_cast<_Base_ptr>(end));

            while (cur)
            {
                if (_S_key(cur) < key)
                    cur = cur->_M_right;
                else
                {
                    last = const_iterator(cur);
                    cur  = cur->_M_left;
                }
            }

            return last;
        }

        iterator erase(iterator pos)
        {
            iterator res = pos;
            ++res;

            _M_destroy_node(static_cast<node *>(std::_Rb_tree_rebalance_for_erase(pos._M_node, *(_M_pool._M_header))));
            --_M_size;

            return res;
        }

        iterator find(const key_type &key)
        {
            iterator it = lower_bound(key);
            return (it == end() || key < _S_key(it._M_node)) ? end() : it;
        }

        const_iterator find(const key_type &key) const
        {
            const_iterator it = lower_bound(key);
            return (it == end() || key < _S_key(it._M_node)) ? end() : it;
        }

        void _M_reset()
        {
            _M_pool._M_header->_M_reset();
            _M_size = 0;
        }

        void clear()
        {
            _M_erase(_M_begin());
            _M_reset();
        }

        void _M_construct_member(bool multi)
        {
            _M_size  = 0;
            _M_multi = multi;
            m0x19    = multi;
        }

        template <class... Args>
        void _M_construct_node(node *node, Args &&...args)
        {
            node->_M_color  = std::_Rb_tree_color::_S_red;
            node->_M_parent = nullptr;
            node->_M_left   = nullptr;
            node->_M_right  = nullptr;

            new ((void *)&node->_M_value_field) value_type(std::forward<Args>(args)...);
        }

        using insert_pos = std::pair<_Base_ptr, _Base_ptr>;

        // base by libstdc++
        insert_pos _M_get_insert_hint_equal_pos(const_iterator __position, const key_type &__k)
        {
            iterator __pos = __position._M_const_cast();

            if (__pos._M_node == _M_end())
            {
                if (size() > 0 && !(__k < _S_key(_M_pool._M_header->_M_right)))
                    return insert_pos(0, _M_pool._M_header->_M_right);
                else
                    return _M_get_insert_pos(__k);
            }
            else if (!(_S_key(__pos._M_node) < __k))
            {
                iterator __before = __pos;
                if (__pos._M_node == _M_pool._M_header->_M_left)
                    return insert_pos(_M_pool._M_header->_M_left, _M_pool._M_header->_M_left);
                else if (!(__k < _S_key((--__before)._M_node)))
                {
                    if (__before._M_node->_M_right == 0)
                        return insert_pos(0, __before._M_node);
                    else
                        return insert_pos(__pos._M_node, __pos._M_node);
                }
                else
                    return _M_get_insert_pos(__k);
            }
            else
            {
                iterator __after = __pos;
                if (__pos._M_node == _M_pool._M_header->_M_right)
                    return insert_pos(0, _M_pool._M_header->_M_right);
                else if (!(_S_key((++__after)._M_node) < __k))
                {
                    if (__pos._M_node->_M_right == 0)
                        return insert_pos(0, __pos._M_node);
                    else
                        return insert_pos(__after._M_node, __after._M_node);
                }
                else
                    return insert_pos(0, 0);
            }
        }

        // base by libstdc++
        insert_pos _M_get_insert_hint_unique_pos(const_iterator __position, const key_type &__k)
        {
            iterator __pos = __position._M_const_cast();

            if (__pos._M_node == _M_end())
            {
                if (size() > 0 && _S_key(_M_pool._M_header->_M_right) < __k)
                    return insert_pos(0, _M_pool._M_header->_M_right);
                else
                    return _M_get_insert_pos(__k);
            }
            else if (__k < _S_key(__pos._M_node))
            {
                iterator __before = __pos;
                if (__pos._M_node == _M_pool._M_header->_M_left)
                    return insert_pos(_M_pool._M_header->_M_left, _M_pool._M_header->_M_left);
                else if (_S_key((--__before)._M_node) < __k)
                {
                    if (__before._M_node->_M_right == 0)
                        return insert_pos(0, __before._M_node);
                    else
                        return insert_pos(__pos._M_node, __pos._M_node);
                }
                else
                    return _M_get_insert_pos(__k);
            }

            else if (_S_key(__pos._M_node) < __k)
            {
                iterator __after = __pos;
                if (__pos._M_node == _M_pool._M_header->_M_right)
                    return insert_pos(0, _M_pool._M_header->_M_right);

                else if (__k < _S_key((++__after)._M_node))
                {
                    if (__pos._M_node->_M_right == 0)
                        return insert_pos(0, __pos._M_node);
                    else
                        return insert_pos(__after._M_node, __after._M_node);
                }
                else
                    return _M_get_insert_pos(__k);
            }
            else
                return insert_pos(__pos._M_node, 0);
        }

        // base by libstdc++
        template <typename _Arg>
        iterator _M_insert_(_Base_ptr __x, _Base_ptr __p, _Arg &&__v)
        {
            bool __insert_left = (__x || __p == _M_pool._M_header || _KeyOfValue()(__v) < _S_key(__p));

            node *__z = _M_create_node(std::move(__v));

            std::_Rb_tree_insert_and_rebalance(__insert_left, __z, __p, *(_M_pool._M_header));
            ++_M_size;
            return iterator(__z);
        }

        // base by libstdc++
        iterator _M_insert_node(_Base_ptr __x, _Base_ptr __p, node *__z)
        {
            bool __insert_left = (__x || __p == _M_pool._M_header || _S_key(__z) < _S_key(__p));

            std::_Rb_tree_insert_and_rebalance(__insert_left, __z, __p, *(_M_pool._M_header));
            ++_M_size;
            return iterator(__z);
        }

        insert_pos _M_get_insert_pos(const _Key &__k)
        {
            _Base_ptr __x = _M_pool._M_header->_M_parent;
            _Base_ptr __y = _M_pool._M_header;
            bool      cmp = true;

            while (__x)
            {
                __y = __x;
                cmp = __k < _S_key(__x);
                __x = cmp ? __x->_M_left : __x->_M_right;
            }

            if (_M_multi)
                return insert_pos(__x, __y);

            iterator j = iterator(__y);

            if (cmp)
            {
                if (j == begin())
                    return insert_pos(__x, __y);
                else
                    --j;
            }
            if (_S_key(j._M_node) < __k)
                return insert_pos(__x, __y);

            return insert_pos(j._M_node, nullptr);
        }

        template <typename _Arg>
        insert_result _M_insert_unique_or_equal(_Arg &&__v)
        {
            insert_pos __res = _M_get_insert_pos(_KeyOfValue()(__v));

            if (__res.second)
                return insert_result(_M_insert_(__res.first, __res.second, std::forward<_Arg>(__v)), true);

            return insert_result(iterator(__res.first), false);
        }

        // base by libstdc++
        struct _Auto_node
        {
            template <typename... _Args>
            _Auto_node(_Rb_tree &__t, _Args &&...__args) :
                _M_t(__t),
                _M_node(__t._M_create_node(std::forward<_Args>(__args)...))
            {
            }

            ~_Auto_node()
            {
                if (_M_node)
                    _M_t._M_destroy_node(_M_node);
            }

            _Auto_node(_Auto_node &&__n) :
                _M_t(__n._M_t), _M_node(__n._M_node)
            {
                __n._M_node = nullptr;
            }

            const _Key &_M_key() const
            {
                return _S_key(_M_node);
            }

            iterator _M_insert(insert_pos __p)
            {
                auto __it = _M_t._M_insert_node(__p.first, __p.second, _M_node);
                _M_node   = nullptr;
                return __it;
            }

            /*
            iterator _M_insert_equal_lower()
            {
                auto __it = _M_t._M_insert_equal_lower_node(_M_node);
                _M_node   = nullptr;
                return __it;
            }
            */

            _Rb_tree &_M_t;
            node     *_M_node;
        };

        // base by libstdc++
        template <typename... _Args>
        iterator _M_emplace_hint_unique(const_iterator __pos, _Args &&...__args)
        {
            _Auto_node                      __z(*this, std::forward<_Args>(__args)...);
            std::pair<_Base_ptr, _Base_ptr> __res = _M_get_insert_hint_unique_pos(__pos, __z._M_key());
            if (__res.second)
                return __z._M_insert(__res);
            return iterator(__res.first);
        }

        // base by libstdc++
        template <typename... _Args>
        iterator _M_emplace_hint_equal(const_iterator __pos, _Args &&...__args)
        {
            _Auto_node                      __z(*this, std::forward<_Args>(__args)...);
            std::pair<_Base_ptr, _Base_ptr> __res = _M_get_insert_hint_equal_pos(__pos, __z._M_key());
            if (__res.second)
                return __z._M_insert(__res);
            return iterator(__res.first);
        }

        template <typename... _Args>
        insert_result _M_emplace(_Args &&...__args)
        {
            _Auto_node __z(*this, std::forward<_Args>(__args)...);
            insert_pos __res = _M_get_insert_pos(__z._M_key());
            if (__res.second)
                return { __z._M_insert(__res), true };
            return { iterator(__res.first), false };
        }

        void _M_destroy_node(node *n)
        {
            n->_M_value_field.~value_type();
            _M_pool.push(n);
        }

        node *_M_create_node(const value_type &val)
        {
            node *res = _M_pool.get();
            _M_construct_node(res, std::piecewise_construct, std::forward_as_tuple(val.first), std::forward_as_tuple(val.second));
            return res;
        }

        node *_M_create_node(value_type &&val)
        {
            node *res = _M_pool.get();
            _M_construct_node(res, std::piecewise_construct, std::forward_as_tuple(std::move(val.first)), std::forward_as_tuple(std::move(val.second)));
            return res;
        }

        template <typename... _Args>
        node *_M_create_node(_Args &&...__args)
        {
            node *__tmp = _M_pool.get();
            _M_construct_node(__tmp, std::forward<_Args>(__args)...);
            return __tmp;
        }

        // base by libstdc++
        struct _Reuse_or_alloc_node
        {
            _Reuse_or_alloc_node(_Rb_tree &__t) :
                _M_root(__t._M_pool._M_header->_M_parent), _M_nodes(__t._M_pool._M_header->_M_right), _M_t(__t)
            {
                if (_M_root)
                {
                    _M_root->_M_parent = 0;

                    if (_M_nodes->_M_left)
                        _M_nodes = _M_nodes->_M_left;
                }
                else
                    _M_nodes = 0;
            }

            _Reuse_or_alloc_node(const _Reuse_or_alloc_node &) = delete;

            ~_Reuse_or_alloc_node()
            {
                _M_t._M_erase(static_cast<node *>(_M_root));
            }

            template <typename _Arg>
            node *operator()(_Arg &&__arg)
            {
                node *__node = static_cast<node *>(_M_extract());

                if (__node)
                {
                    _M_t._M_destroy_node(__node);
                    _M_t._M_construct_node(__node, std::forward<_Arg>(__arg));
                    return __node;
                }

                return _M_t._M_create_node(std::forward<_Arg>(__arg));
            }

        private:
            _Base_ptr _M_extract()
            {
                if (!_M_nodes)
                    return _M_nodes;

                _Base_ptr __node = _M_nodes;
                _M_nodes         = _M_nodes->_M_parent;
                if (_M_nodes)
                {
                    if (_M_nodes->_M_right == __node)
                    {
                        _M_nodes->_M_right = 0;

                        if (_M_nodes->_M_left)
                        {
                            _M_nodes = _M_nodes->_M_left;

                            while (_M_nodes->_M_right)
                                _M_nodes = _M_nodes->_M_right;

                            if (_M_nodes->_M_left)
                                _M_nodes = _M_nodes->_M_left;
                        }
                    }
                    else
                        _M_nodes->_M_left = 0;
                }
                else
                    _M_root = 0;

                return __node;
            }

            _Base_ptr _M_root;
            _Base_ptr _M_nodes;
            _Rb_tree &_M_t;
        };

        // base by libstdc++
        template <bool _MoveValue, typename _NodeGen>
        node *_M_clone_node(node *__x, _NodeGen &__node_gen)
        {
            using _Vp = std::__conditional_t<_MoveValue, value_type &&, const value_type &>;

            node *__tmp     = __node_gen(std::forward<_Vp>(*__x->_M_valptr()));
            __tmp->_M_color = __x->_M_color;
            __tmp->_M_left  = 0;
            __tmp->_M_right = 0;
            return __tmp;
        }

        struct _Alloc_node
        {
            _Alloc_node(_Rb_tree &__t) :
                _M_t(__t) {}

            template <typename _Arg>
            node *operator()(_Arg &&__arg) const
            {
                return _M_t._M_create_node(std::forward<_Arg>(__arg));
            }

        private:
            _Rb_tree &_M_t;
        };

        template <bool _MoveValues>
        node *_M_copy(const _Rb_tree &__x)
        {
            _Alloc_node __an(*this);
            return _M_copy<false>(__x, __an);
        }

        // base by libstdc++
        template <bool _MoveValues, typename _NodeGen>
        node *_M_copy(const _Rb_tree &__x, _NodeGen &__gen)
        {
            node *__root                = _M_copy<_MoveValues>(static_cast<node *>(__x._M_pool._M_header->_M_parent), _M_pool._M_header, __gen);
            _M_pool._M_header->_M_left  = std::_Rb_tree_node_base::_S_minimum(__root);
            _M_pool._M_header->_M_right = std::_Rb_tree_node_base::_S_maximum(__root);
            _M_size                     = __x._M_size;
            return __root;
        }

        // base by libstdc++
        template <bool _MoveValues, typename _NodeGen>
        node *_M_copy(node *__x, _Base_ptr __p, _NodeGen &__node_gen)
        {
            node *__top      = _M_clone_node<_MoveValues>(__x, __node_gen);
            __top->_M_parent = __p;

            __try
            {
                if (__x->_M_right)
                    __top->_M_right = _M_copy<_MoveValues>(static_cast<node *>(__x->_M_right), __top, __node_gen);
                __p = __top;
                __x = static_cast<node *>(__x->_M_left);

                while (__x != 0)
                {
                    node *__y      = _M_clone_node<_MoveValues>(__x, __node_gen);
                    __p->_M_left   = __y;
                    __y->_M_parent = __p;
                    if (__x->_M_right)
                        __y->_M_right = _M_copy<_MoveValues>(static_cast<node *>(__x->_M_right), __y, __node_gen);
                    __p = __y;
                    __x = static_cast<node *>(__x->_M_left);
                }
            }
            __catch(...)
            {
                _M_erase(__top);
                __throw_exception_again;
            }
            return __top;
        }

        // base by libstdc++
        void _M_erase(node *__x)
        {
            while (__x != 0)
            {
                _M_erase(static_cast<node *>(__x->_M_right));
                node *__y = static_cast<node *>(__x->_M_left);
                _M_destroy_node(__x);
                __x = __y;
            }
        }

    private:
        pool   _M_pool;    // +0x0
        size_t _M_size;    // +0x14
        bool   _M_multi;    // +0x18
        bool   m0x19;    // +0x19 ゴミ値が入ってたりするため多分unused?
    };
}    // namespace MC3DSPluginFramework::gstd