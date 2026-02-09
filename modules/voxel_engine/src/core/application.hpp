#pragma once
#include "../window/window.hpp"
#include "../layer/layer.hpp"
#include "../layer/layer_stack.hpp"
#include "../layer/layer_context.hpp"   
#include "time.hpp"
#include "../graphics/renderer.hpp"

class Event;

class Application {
public:
    void setWindowConfig(const WinConfig& win_config);
    Application();
    virtual ~Application() = default;

    virtual void onInit() {}
    virtual void onEvent(Event& event);
    virtual void onUpdate(float dt);
    virtual void onShutdown() {}


    template<std::derived_from<Layer> TLayer, typename... Args>
    void pushLayer(Args&&... args) {
        m_layer_stack.pushLayer(std::make_unique<TLayer>(std::forward<Args>(args)...));
    }

private:
    
    friend class Engine;

    void processLayerCommands();

    LayerStack m_layer_stack;
    LayerContext m_layer_context;

    Window window;
    Clock clock;
    Renderer renderer;
    bool running = true;
};