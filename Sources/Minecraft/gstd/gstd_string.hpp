#pragma once

#include "gstd_alloc.hpp"
#include "gstd_cstring.hpp"

namespace MC3DSPluginFramework::gstd
{

    // 気が向いたら整理する

    class string
    {
    private:
        class header
        {
        public:
            // FUN_0x2FF520
            void reference()
            {
                if (this != null)
                    mRefcount++;
            }

            bool release()
            {
                if (this != null)
                    mRefcount--;

                return mRefcount == -1;
            }

            char *getBuffer()
            {
                return (char *)((u32)this + 0xC);
            }

            bool unique() const
            {
                return mRefcount == 0;
            }

            bool discarded() const
            {
                return mRefcount == -1;
            }

            static inline header *null = (header *)0xB3EB04;

            int    mRefcount;
            size_t mCapacity;
            size_t mLength;
        };

        static inline header *null_header = (header *)0xB3EB04;

        header *allocate(int capacity, int size)
        {
            // thisは使われていない
            return reinterpret_cast<header *(*)(string *, int, int)>(0x2FEB28 | 1)(this, capacity, size);
        }

        // FUN_0x100A6C
        char *newBuffer(int needCapacity, int capacity, int size)
        {
            int newCapacity         = (needCapacity * 1.625);
            newCapacity             = std::max(newCapacity, needCapacity + 32);
            newCapacity             = std::max(newCapacity, capacity);
            header *newStringHeader = this->allocate(newCapacity, size);

            return newStringHeader->getBuffer();
        }

        header &_M_get_header() const
        {
            return *(header *)((u32)mStr - 0xC);
        }

        // FUN_0x2FF220
        string &_M_init(const char *__s)
        {
            int   __len  = strlen(__s);
            char *__dest = null_header->getBuffer();

            if (__len)
                __dest = this->newBuffer(0, __len, __len);

            this->mStr = __dest;
            strncpy(__dest, __s, __len);

            return *this;
        }

        string &_M_release()
        {
            if (this->mStr != null_header->getBuffer())
            {
                header &__h = this->_M_get_header();

                if (__h.discarded() || __h.release())
                    free(&__h);
            }

            mStr = null_header->getBuffer();

            return *this;
        }

        char *replace_cstr_range(int __pos1, int __n1, const char *__s, int __n2, int __pos2, int __n3)
        {
            return reinterpret_cast<char *(*)(string *, int, int, const char *, int, int, int)>(0x101120 | 1)(this, __pos1, __n1, __s, __n2, __pos2, __n3);
        }

        // FUN_0x2FF534
        string &_M_replace(int __pos, int __len1, const char *__s, int __len2)
        {
            replace_cstr_range(__pos, __len1, __s, __len2, 0, __len2);
            return *this;
        }

        string &assign(const char *__s)
        {
            return _M_replace(0, this->size(), __s, strlen(__s));
        }

    public:
        static const string     null;
        static constexpr size_t npos = -1;

        string()
        {
            this->_M_init("");
        }

        string(std::nullptr_t) :
            string() {}

        string(const char *__s)
        {
            this->_M_init(__s);
        }

        // FUN_0x2FF260
        string(const string &__str)
        {
            char   *__s = __str.mStr;
            header &__h = __str._M_get_header();

            if (!__h.discarded())
            {
                __h.reference();
                this->mStr = __s;
                return;
            }

            int     __nlen = __h.mLength;
            header *__nh   = this->allocate(__nlen, __nlen);
            this->mStr     = __nh->getBuffer();
            strncpy(this->mStr, __s, __nlen);
        }

        string(const string &__str, size_t __pos, size_t __n)
        {
            if (__n == 0)
            {
                this->mStr = null_header->getBuffer();
                return;
            }

            __pos      = std::min(__str.size(), __pos);
            __n        = std::min(__str.size(), __n);
            this->mStr = this->allocate(__n, __n)->getBuffer();
            strncpy(this->mStr, __str.c_str() + __pos, __n);
        }

        string(string &&__str)
        {
            this->mStr = __str.mStr;
            __str.mStr = null_header->getBuffer();
        }

        // FUN_0x2FEBBC
        ~string()
        {
            this->_M_release();
        }

        const char *c_str() const
        {
            return mStr;
        }

        u32 refcount() const
        {
            return this->_M_get_header().mRefcount;
        }

        size_t assigned() const
        {
            return this->_M_get_header().mCapacity;
        }

        size_t size() const
        {
            return this->_M_get_header().mLength;
        }

        // ゲーム内ではlengthが使われている
        size_t length() const
        {
            return this->size();
        }

        bool empty() const
        {
            return !this->size();
        }

        void clear()
        {
            replace_cstr_range(0, size(), "", 0, 0, 0);
        }

        // 危険なので削除
        // operator const char *() const { return mStr; }

        operator std::string() const
        {
            return mStr;
        }

        int  compare(const string &__str) const;
        bool operator==(const string &__str) const;
        bool operator==(const char *__s) const;
        bool operator<(const string &__str) const;

        string  operator+(const char *__s) const;
        string  operator+(const string &__str) const;
        string &operator+=(const string &__str);
        string  operator=(const string &__str) const;
        string &operator=(const string &__str);
        string &operator=(const char *__s);

        using iterator       = char *;
        using const_iterator = const char *;

        iterator begin()
        {
            return mStr;
        }

        const_iterator begin() const
        {
            return mStr;
        }

        iterator end()
        {
            return mStr + this->size();
        }

        const_iterator end() const
        {
            return mStr + this->size();
        }

        char &front() const
        {
            return mStr[0];
        }

        char &back() const
        {
            return mStr[this->size()];
        }

        char &operator[](size_t index) const
        {
            return mStr[index];
        }

        void append(const char *__s, size_t __n)
        {
            replace_cstr_range(size(), 0, __s, __n, 0, __n);
        }

    private:
        char *mStr;
    };

    inline string operator+(const char *__lhs, const string &__rhs)
    {
        return reinterpret_cast<string (*)(const char *, const string &)>(0x917B28)(__lhs, __rhs);
    }

    inline string to_string(long long __val)
    {
        return reinterpret_cast<string (*)(long long)>(0x58278C)(__val);
    }

    inline string to_string(float __val)
    {
        return reinterpret_cast<string (*)(float)>(0x11DA74)(__val);
    }
}    // namespace MC3DSPluginFramework::gstd