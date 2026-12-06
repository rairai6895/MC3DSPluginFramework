#pragma once

#include "../svc/svc_Api.hpp"
#include "CTR/detail/detail_Api.hpp"
#include "os_HandleObject.hpp"

namespace nn::os
{
    class Mutex : public HandleObject
    {
    public:
        void Initialize(bool initialLocked)
        {
            mHandle    = Handle();
            Result res = Result(0xE0A0183B);

            if (!mHandle.isValid())
            {
                Handle handle;
                if (res = svc::CreateMutex(&handle, initialLocked); res > -1)
                {
                    mHandle = handle;
                    res     = Result();
                }
            }
            if (res < 0)
            {
                CTR::detail::HandleInternalError(res);
            }
        }

        void Finalize()
        {
            Close();
        }

        void Lock()
        {
            Result result = nn::svc::WaitSynchronization1(mHandle, -1);

            if (result < 0)
                CTR::detail::HandleInternalError(result);
        }

    private:
    };
}    // namespace nn::os