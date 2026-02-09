#pragma once


#include "../values/color.hpp"



enum class RenderMode {
    RENDER_2D,
    RENDER_3D
};


class Renderer {
public:
    Renderer(RenderMode mode = RenderMode::RENDER_2D);
    ~Renderer();


    RenderMode getRenderMode() const;
    void setClearColor(const Color& color);
    void clear() const;
    void setRenderMode(RenderMode mode);
private:
    RenderMode m_render_mode;
    unsigned int m_render_clear_flags;
    Color m_clear_color;
};
