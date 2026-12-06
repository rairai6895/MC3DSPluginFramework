#pragma once

#include "../svc/svc_Api.hpp"
#include "../util/ADLFireWall/util_NonCopyable.hpp"

namespace nn::os
{
    class HandleObject : public util::ADLFireWall::NonCopyable<HandleObject>
    {
    public:
        HandleObject() = default;

        ~HandleObject()
        {
            Close();
        }

        Handle GetHandle() const
        {
            return mHandle;
        }

        void Close()
        {
            if (mHandle.isValid())
            {
                nn::svc::CloseHandle(mHandle);
                mHandle = nn::Handle();
            }
        }

    protected:
        Handle mHandle;
    };
}    // namespace nn::os