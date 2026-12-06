#pragma once

#include <types.h>

namespace MC3DSPluginFramework
{
    class UniqueID
    {
    public:
        s64 raw;

        UniqueID() :
            raw(-1)
        {
        }

        explicit UniqueID(s64 id) :
            raw(id)
        {
        }

        UniqueID(const UniqueID &other) :
            raw(other.raw)
        {
        }

        explicit operator bool() const
        {
            return raw != -1;
        }

        bool operator==(const UniqueID &rhs) const
        {
            return raw == rhs.raw;
        }

        bool operator<(const UniqueID &rhs) const
        {
            return raw < rhs.raw;
        }

        UniqueID &operator=(const UniqueID &other)
        {
            raw = other.raw;
            return *this;
        }

        UniqueID &operator++()
        {
            ++raw;
            return *this;
        }
    };

    class RuntimeID
    {
    public:
        u64 raw;

        RuntimeID() :
            raw(-1)
        {
        }

        explicit RuntimeID(u64 id) :
            raw(id)
        {
        }

        RuntimeID(const RuntimeID &other) :
            raw(other.raw)
        {
        }

        explicit operator bool() const
        {
            return raw != 0;
        }

        bool operator==(const RuntimeID &rhs) const
        {
            return raw == rhs.raw;
        }

        bool operator<(const RuntimeID &rhs) const
        {
            return raw < rhs.raw;
        }

        RuntimeID &operator=(const RuntimeID &other)
        {
            raw = other.raw;
            return *this;
        }

        RuntimeID &operator++()
        {
            ++raw;
            return *this;
        }
    };
}    // namespace MC3DSPluginFramework