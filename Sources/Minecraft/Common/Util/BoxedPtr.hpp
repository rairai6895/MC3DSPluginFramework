#pragma once

#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/Common/Util/ControllBlock.hpp"
#include "Minecraft/gstd/gstd.hpp"

namespace MC3DSPluginFramework::BoxedPtr
{
    template <typename T>
    class Weak;

    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\project\\3DS\\..\\..\\src\\common\\util/BoxedPtr.h
    template <typename T>
    class Shared
    {
    public:
        using element_type = T;

    private:
        static void _strongRelease(ControllBlock *base, element_type *ptr)
        {
            if (base)
            {
                base->lock();

                if (base->strongRelease() && ptr)
                    delete ptr;

                base->unlock();
            }
        }

        void _strongReference(ControllBlock *base, element_type *ptr)
        {
            if (base)
            {
                base->lock();

                if (base->isAlloced())
                {
                    this->mBase = base;
                    this->mPtr  = ptr;
                    base->strongReference();
                }

                base->unlock();
            }
        }

        void init(ControllBlock *base, element_type *ptr)
        {
            element_type  *old_ptr  = this->mPtr;
            ControllBlock *old_base = this->mBase;
            this->mPtr              = nullptr;
            this->mBase             = nullptr;
            _strongReference(base, ptr);
            _strongRelease(old_base, old_ptr);
        }

    public:
        friend Weak<element_type>;

        template <typename O>
        friend class Shared;

        Shared() noexcept
        {
            mPtr  = nullptr;
            mBase = nullptr;
        }

        Shared(std::nullptr_t) noexcept :
            Shared() {}

        explicit Shared(element_type *ptr) :
            Shared()
        {
            _strongReference(ControllBlock::alloc(), ptr);
        }

        template <typename O, typename = std::enable_if_t<std::is_convertible_v<O *, element_type *>>>
        Shared(gstd::unique_ptr<O> unique) :
            Shared()
        {
            _strongReference(ControllBlock::alloc(), unique.release());
        }

        template <typename O, typename = std::enable_if_t<std::is_convertible_v<O *, element_type *>>>
        Shared(const Shared<O> &other) :
            Shared()
        {
            _strongReference(other.mBase, other.mPtr);
        }

        Shared(const Shared &other) :
            Shared()
        {
            _strongReference(other.mBase, other.mPtr);
        }

        template <typename O, typename = std::enable_if_t<std::is_convertible_v<O *, element_type *>>>
        Shared(Shared<O> &&other)
        {
            mPtr        = other.mPtr;
            mBase       = other.mBase;
            other.mPtr  = nullptr;
            other.mBase = nullptr;
        }

        Shared(const Weak<element_type> &weak) :
            Shared()
        {
            if (weak.mBase && weak.mBase->isValid())
                _strongReference(weak.mBase, weak.mPtr);
        }

        template <typename _Yp>
        Shared(const Shared<_Yp> &other, element_type *ptr) :
            Shared()
        {
            _strongReference(other.mBase, ptr);
        }

        ~Shared()
        {
            element_type  *ptr  = mPtr;
            ControllBlock *base = mBase;
            mPtr                = nullptr;
            mBase               = nullptr;
            _strongRelease(base, ptr);
        }

        bool unique() const noexcept
        {
            return mBase->unique();
        }

        T *get() const noexcept
        {
            if (mBase && mBase->isValid())
                return mPtr;

            return nullptr;
        }

        void reset()
        {
            init(nullptr, nullptr);
        }

        explicit operator bool() const noexcept
        {
            return get();
        }

        template <typename O, typename = std::enable_if_t<std::is_convertible_v<O *, element_type *>>>
        bool operator==(const Shared<O> &other) const noexcept
        {
            return this->get() == other.get();
        }

        bool operator==(std::nullptr_t) const noexcept
        {
            return !get();
        }

        template <typename O, typename = std::enable_if_t<std::is_convertible_v<O *, element_type *>>>
        Shared &operator=(const Shared<O> &other)
        {
            if (this != &other)
                this->init(other.mBase, other.mPtr);

            return *this;
        }

        Shared &operator=(const Shared &other)
        {
            if (this != &other)
                this->init(other.mBase, other.mPtr);

            return *this;
        }

        template <typename O, typename = std::enable_if_t<std::is_convertible_v<O *, element_type *>>>
        Shared &operator=(Shared<O> &&other)
        {
            if (this != &other)
            {
                mPtr        = other.mPtr;
                mBase       = other.mBase;
                other.mPtr  = nullptr;
                other.mBase = nullptr;
            }

            return *this;
        }

        Shared &operator=(Shared &&other)
        {
            if (this != &other)
            {
                mPtr        = other.mPtr;
                mBase       = other.mBase;
                other.mPtr  = nullptr;
                other.mBase = nullptr;
            }

            return *this;
        }

        element_type *operator->() const
        {
            if (!mBase)
            {
                ASSERT(mBase, "Cannot dereference an empty pointer");
                return nullptr;
            }

            if (!mBase->isValid())
                return nullptr;

            return mPtr;
        }

        element_type &operator*() const
        {
            if (!mBase)
            {
                ASSERT(mBase, "Cannot dereference an empty pointer");
                return *(T *)nullptr;
            }

            if (!mBase->isValid())
                return *(T *)nullptr;

            return *mPtr;
        }

    private:
        element_type  *mPtr;
        ControllBlock *mBase;
    };

    template <typename _Tp, typename _Up>
    inline Shared<_Tp> static_pointer_cast(const Shared<_Up> &__r)
    {
        return Shared<_Tp>(__r, static_cast<Shared<_Tp>::element_type *>(__r.get()));
    }

    // C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\project\\3DS\\..\\..\\src\\common\\util/BoxedPtr.h
    template <typename T>
    class Weak
    {
    public:
        using element_type = T;

        friend Shared<element_type>;

        Weak(const Shared<element_type> &shared)
        {
            this->mPtr  = nullptr;
            this->mBase = nullptr;

            if (shared.mBase)
            {
                shared.mBase->lock();

                if (shared.mBase->isValid())
                {
                    this->mBase = shared.mBase;
                    this->mPtr  = shared.mPtr;
                    shared.mBase->weakReference();
                }

                shared.mBase->unlock();
            }
        }

        ~Weak()
        {
            ControllBlock *base = mBase;
            mBase               = nullptr;
            mPtr                = nullptr;

            if (base)
            {
                base->lock();
                base->weakRelease();
                base->unlock();
            }
        }

        Shared<element_type> lock() const
        {
            return Shared<element_type>(*this);
        }

        // そのうちoperator->とか追加する

    private:
        ControllBlock *mBase;
        element_type  *mPtr;
    };
}    // namespace MC3DSPluginFramework::BoxedPtr