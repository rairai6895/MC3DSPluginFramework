#pragma once

namespace nn::util::ADLFireWall
{
    template <typename T0>
    class NonCopyable
    {
    protected:
        NonCopyable() {}

    private:
        NonCopyable(const NonCopyable &other);
        NonCopyable &operator=(const NonCopyable &other);
    };
}    // namespace nn::util::ADLFireWall