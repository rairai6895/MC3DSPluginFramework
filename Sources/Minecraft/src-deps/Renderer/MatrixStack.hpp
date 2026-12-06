#pragma once

#include "Minecraft/Common/Logger.hpp"
#include "Minecraft/Common/World/Phys/Vec3.hpp"
#include "Minecraft/gstd/gstd_vector.hpp"

#include "Minecraft/src-deps/Renderer/glm/glm.hpp"

namespace MC3DSPluginFramework
{
    // "C:\\Projects\\MC\\3DSPostLaunchPatch85\\handheld\\src-deps\\Renderer\\MatrixStack.cpp"

    class Matrix
    {
    public:
        Matrix();
        Matrix(float s);

        // FUN_0x5FC750
        Matrix(const Matrix &o) = default;

        void translate(const Vec3<float> &t);
        void translate(float x, float y, float z);
        void scale(const Vec3<float> &s);
        void scale(float x, float y, float z);
        void rotate(float angle, const Vec3<float> &axis);
        void rotate(float angle, float x, float y, float z);

    private:
        ::glm::mat4 m0x0;
        bool        m0x40;
    };

    class MatrixStack
    {
    public:
        class Ref;

        static constexpr int       MAX_MATRIX_STACK_SIZE = 15;
        static inline MatrixStack &View                  = **(MatrixStack **)0xA358B8;
        static inline MatrixStack &World                 = **(MatrixStack **)0xA358B4;
        static inline MatrixStack &Projection            = **(MatrixStack **)0xA358B0;

        MatrixStack();

        size_t        size() const;
        const Matrix &top() const;
        Matrix       &getTop();
        Matrix       &_push();
        Matrix       &_push(Matrix &m);
        Matrix       &_pushIdentity();
        Ref           push();
        Ref           push(Matrix &m);
        void          pop();

        class Ref
        {
        public:
            Ref();
            Ref(MatrixStack &s, Matrix &m);
            ~Ref();

            void    release();
            Matrix &operator*();
            Matrix *operator->();
            Ref    &operator=(const Matrix &v);

        private:
            MatrixStack *m_pStack;
            Matrix      *m_pMatrix;
        };

    private:
        gstd::vector<Matrix> m_stack;
        bool                 m_bIsDirty;
    };

}    // namespace MC3DSPluginFramework