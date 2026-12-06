#include "Minecraft/gstd/gstd_string.hpp"

namespace MC3DSPluginFramework::gstd
{

    const string string::null("");

    int string::compare(const string &__str) const
    {
        if (int r = memcmp(mStr, __str.mStr, std::min(this->size(), __str.size())))
            return r;

        if (this->size() < __str.size())
            return -1;

        if (this->size() > __str.size())
            return 1;

        return 0;
    }

    bool string::operator==(const string &__str) const
    {
        return this->compare(__str) == 0 && this->length() == __str.length();
    }

    bool string::operator==(const char *__s) const
    {
        // return (strcmp(mStr, __s) == 0);

        size_t len1 = this->length();
        size_t len2 = strlen(__s);
        return (memcmp(mStr, __s, std::min(len1, len2)) == 0) && (len1 == len2);
    }

    bool string::operator<(const string &__s) const
    {
        return this->compare(__s) < 0;
    }

    string string::operator+(const char *__s) const
    {
        return reinterpret_cast<string (*)(const string *, const char *)>(0x10F154)(this, __s);
    }

    // FUN_0x121538
    string string::operator+(const string &__str) const
    {
        string res(*this);
        return reinterpret_cast<string &(*)(string *, const string &)>(0x11839C)(&res, __str);
    }

    string &string::operator+=(const string &__str)
    {
        // assignedが足りない場合はデストラクタを呼び、再確保する
        // どこも参照してなければ再確保せず、既存のメモリにcharを追加する
        return reinterpret_cast<string &(*)(string *, const string &)>(0x11839C)(this, __str);
    }

    // FUN_0x2FF258
    string string::operator=(const string &__str) const
    {
        return string(__str);
    }

    // FUN_0x2FFFD8
    string &string::operator=(const string &__str)
    {
        header &__h = __str._M_get_header();

        if (__h.mRefcount == -1)
        {
            if (this != &__str)
                assign(__str.mStr);
        }
        else
        {
            __h.reference();
            this->_M_release();
            this->mStr = __str.mStr;
        }

        return *this;
    }

    // FUN_0x100AA0
    string &string::operator=(const char *__s)
    {
        if (strlen(__s) != 0)
            return assign(__s);

        header &__h = _M_get_header();

        if (!__h.unique())
            return this->_M_release();

        __h.mLength      = 0;
        *__h.getBuffer() = '\0';

        return *this;
    }

}    // namespace MC3DSPluginFramework::gstd