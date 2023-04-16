// Copyright (c) the Dviglo project
// License: MIT

#pragma once

#include "texture.hpp"

#include <memory>


namespace dviglo
{

// Framebuffer object
class Fbo
{
private:
    GLuint gpu_object_name_ = 0; // Идентификатор объекта OpenGL
    std::unique_ptr<Texture> texture_;

public:
    // В конструкторе меняется текущий FBO
    Fbo(const glm::ivec2 size, const i32 num_components = 4);

    ~Fbo()
    {
        // FBO уничтожается перед текстурой, что важно
        glDeleteFramebuffers(1, &gpu_object_name_); // Проверка на 0 не нужна
        gpu_object_name_ = 0;
    }

    // Запрещаем копировать объект, так как если в одной из копий будет вызван деструктор,
    // все другие объекты будут хранить уничтоженный gpu_object_name_
    Fbo(const Fbo&) = delete;
    Fbo& operator =(const Fbo&) = delete;

    // Но разрешаем перемещение, чтобы можно было хранить объект в векторе

    Fbo(Fbo&& other) noexcept
        : gpu_object_name_(std::exchange(other.gpu_object_name_, 0))
        , texture_(std::move(other.texture_))
    {
    }

    Fbo& operator =(Fbo&& other) noexcept
    {
        if (this != &other)
        {
            glDeleteFramebuffers(1, &gpu_object_name_); // Проверка на 0 не нужна

            gpu_object_name_ = std::exchange(other.gpu_object_name_, 0);
            texture_ = std::move(other.texture_);
        }

        return *this;
    }

    GLuint gpu_object_name() const { return gpu_object_name_; }

    void bind() const
    {
        // Вдруг текстуру уже забрали
        assert(gpu_object_name_ != 0);

        glBindFramebuffer(GL_FRAMEBUFFER, gpu_object_name_);
    }

    Texture* texture() const { return texture_.get(); }

    // После изъятия текстуры пользоваться FBO нельзя, поэтому он уничтожается
    std::unique_ptr<Texture> move_texture();
};

} // namespace dviglo
