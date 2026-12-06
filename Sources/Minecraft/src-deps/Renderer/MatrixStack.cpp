#include "MatrixStack.hpp"
#include "Minecraft/src-deps/Renderer/glm/ext/matrix_transform.hpp"

namespace MC3DSPluginFramework
{
    Matrix::Matrix()
    {
        m0x0  = ::glm::mat4();
        m0x40 = false;
    }

    Matrix::Matrix(float s)
    {
        m0x0  = ::glm::mat4(s);
        m0x40 = false;
    }

    // FUN_0x5FC40C
    void Matrix::translate(const Vec3<float> &t)
    {
        /*
        ::glm::mat4 m    = m0x0;
        ::glm::vec4 vec1 = m0x0[2] * t.z;
        ::glm::vec4 vec2 = m0x0[1] * t.y;
        ::glm::vec4 vec3 = m0x0[0] * t.x;
        ::glm::vec4 vec4 = vec3 + vec2;
        ::glm::vec4 vec5 = vec4 + vec1;
        ::glm::vec4 vec6 = vec5 + m0x0[3];
        m[3]             = vec6;
        m0x0             = m;
        */

        m0x0 = ::glm::translate(m0x0, glm::vec3(t.x, t.y, t.z));
    }

    // FUN_0x5FC550
    void Matrix::translate(float x, float y, float z)
    {
        translate(Vec3<float>(x, y, z));
    }

    void Matrix::scale(const Vec3<float> &s)
    {
        m0x0 = ::glm::scale(m0x0, glm::vec3(s.x, s.y, s.z));
    }

    // FUN_0x5FC1F8
    void Matrix::scale(float x, float y, float z)
    {
        m0x0 = ::glm::scale(m0x0, glm::vec3(x, y, z));
    }

    void Matrix::rotate(float angle, const Vec3<float> &axis)
    {
        m0x0 = ::glm::rotate(m0x0, glm::radians(angle), glm::normalize(glm::vec3(axis.x, axis.y, axis.z)));
    }

    // FUN_0x5FC3A4
    void Matrix::rotate(float angle, float x, float y, float z)
    {
        m0x0 = ::glm::rotate(m0x0, glm::radians(angle), glm::normalize(glm::vec3(x, y, z)));
    }

    // FUN_0x19BB40
    MatrixStack::MatrixStack()
    {
        m_bIsDirty = true;
        m_stack.reserve(MAX_MATRIX_STACK_SIZE + 1);
        _pushIdentity();
    }

    // FUN_0x6A6AE0
    size_t MatrixStack::size() const
    {
        return m_stack.size();
    }

    // FUN_0x6A6AD4
    const Matrix &MatrixStack::top() const
    {
        return m_stack.back();
    }

    // FUN_0x19BB20
    Matrix &MatrixStack::getTop()
    {
        m_bIsDirty = true;
        return m_stack.back();
    }

    // FUN_0x19BA04
    Matrix &MatrixStack::_push()
    {
        ASSERT(MAX_MATRIX_STACK_SIZE < m_stack.size(), "Max matrix stack size reached, growing here can invalidate all other Matrix Refs. Increase size of MAX_MATRIX_STACK_SIZE.");

        m_stack.push_back(Matrix(m_stack.back()));
        return m_stack.back();
    }

    Matrix &MatrixStack::_push(Matrix &m)
    {
        ASSERT(MAX_MATRIX_STACK_SIZE < m_stack.size(), "Max matrix stack size reached, growing here can invalidate all other Matrix Refs. Increase size of MAX_MATRIX_STACK_SIZE.");

        m_stack.push_back(m);
        return m_stack.back();
    }

    // FUN_0x19B340
    Matrix &MatrixStack::_pushIdentity()
    {
        ASSERT(MAX_MATRIX_STACK_SIZE < m_stack.size(), "Max matrix stack size reached, growing here can invalidate all other Matrix Refs. Increase size of MAX_MATRIX_STACK_SIZE.");

        m_stack.push_back(Matrix(1.f));
        return m_stack.back();
    }

    // FUN_0x19B9DC
    MatrixStack::Ref MatrixStack::push()
    {
        m_bIsDirty = true;
        return Ref(*this, _push());
    }

    // FUN_0x19B8B8
    MatrixStack::Ref MatrixStack::push(Matrix &m)
    {
        m_bIsDirty = true;
        return Ref(*this, _push(m));
    }

    // FUN_0x19B7BC
    void MatrixStack::pop()
    {
        m_bIsDirty = true;

        ASSERT(!m_stack.empty(), "Bad stack usage");

        m_stack.pop_back();
    }

    // FUN_0x1096CC
    MatrixStack::Ref::Ref() :
        m_pStack(), m_pMatrix() {}

    MatrixStack::Ref::Ref(MatrixStack &s, Matrix &m) :
        m_pStack(&s), m_pMatrix(&m) {}

    // FUN_0x19B5C4
    MatrixStack::Ref::~Ref()
    {
        release();
    }

    // FUN_0x19B4BC
    void MatrixStack::Ref::release()
    {
        if (m_pStack)
            m_pStack->pop();

        m_pMatrix = nullptr;
        m_pStack  = nullptr;
    }

    // FUN_0x19B6A0
    Matrix &MatrixStack::Ref::operator*()
    {
        ASSERT(m_pMatrix != nullptr, "Dereferencing a null reference");

        m_pStack->m_bIsDirty = true;
        return *m_pMatrix;
    }

    // FUN_0x19B7A8
    Matrix *MatrixStack::Ref::operator->()
    {
        m_pStack->m_bIsDirty = true;
        return m_pMatrix;
    }

    // FUN_0x19B5D8
    MatrixStack::Ref &MatrixStack::Ref::operator=(const Matrix &v)
    {
        *m_pMatrix = v;
        return *this;
    }
}    // namespace MC3DSPluginFramework