#include "renderer.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>


Renderer::Renderer(RenderMode mode)
    :
    m_render_mode(mode),
    m_clear_color{},
    m_render_clear_flags(GL_COLOR_BUFFER_BIT) {


    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return;
    }


    glEnable(GL_BLEND);


    setRenderMode(mode);
}
Renderer::~Renderer() {


}




void Renderer::setRenderMode(RenderMode mode) {
    m_render_mode = mode;
    if (mode == RenderMode::RENDER_2D) {
        m_render_clear_flags &= ~GL_DEPTH_BUFFER_BIT;
        glDisable(GL_DEPTH_TEST);
    }
    else if (mode == RenderMode::RENDER_3D) {
        m_render_clear_flags |= GL_DEPTH_BUFFER_BIT;
        glEnable(GL_DEPTH_TEST);
    }
}


RenderMode Renderer::getRenderMode() const {
    return m_render_mode;
}


void Renderer::setClearColor(const Color& color) {
    m_clear_color = color;
    glClearColor(color.r, color.g, color.b, color.a);
}


void Renderer::clear() const {
    glClear(m_render_clear_flags);
}



