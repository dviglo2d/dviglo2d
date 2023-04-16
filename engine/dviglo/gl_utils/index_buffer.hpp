// Copyright (c) the Dviglo project
// License: MIT

#pragma once

#include "gl_common.hpp"

#include <utility> // std::exchange(...), std::to_underlying(...)


namespace dviglo
{

enum class IndexType : GLenum
{
    u16 = GL_UNSIGNED_SHORT,
    u32 = GL_UNSIGNED_INT,
};


class IndexBuffer
{
private:
    GLuint gpu_object_name_ = 0; // Идентификатор объекта OpenGL
    GLsizei num_indices_ = 0;
    IndexType type_ = IndexType::u16;

public:
    IndexBuffer() = default;
    IndexBuffer(GLsizei num_indices, IndexType type, BufferUsage usage, const void* data);

    ~IndexBuffer()
    {
        glDeleteBuffers(1, &gpu_object_name_); // Проверка на 0 не нужна
    }

    // Запрещаем копировать объект, так как если в одной из копий будет вызван деструктор,
    // все другие объекты будут хранить уничтоженный gpu_object_name_
    IndexBuffer(const IndexBuffer&) = delete;
    IndexBuffer& operator =(const IndexBuffer&) = delete;

    // Но разрешаем перемещение, чтобы можно было хранить объект в векторе

    IndexBuffer(IndexBuffer&& other) noexcept
        : gpu_object_name_(std::exchange(other.gpu_object_name_, 0))
        , num_indices_(std::exchange(other.num_indices_, 0))
        , type_(std::exchange(other.type_, IndexType::u16))
    {
    }

    IndexBuffer& operator =(IndexBuffer&& other) noexcept
    {
        if (this != &other)
        {
            glDeleteBuffers(1, &gpu_object_name_); // Проверка на 0 не нужна

            gpu_object_name_ = std::exchange(other.gpu_object_name_, 0);
            num_indices_ = std::exchange(other.num_indices_, 0);
            type_ = std::exchange(other.type_, IndexType::u16);
        }

        return *this;
    }

    GLsizei num_indices() const { return num_indices_; }
    IndexType type() const { return type_; }
    GLenum gl_type() const { return std::to_underlying(type_); }

    void bind() const;
};

} // namespace dviglo
