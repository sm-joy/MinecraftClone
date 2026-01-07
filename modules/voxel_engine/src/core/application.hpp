#pragma once
#include "../window/window.hpp"
#include "../layer/layer.hpp"
#include "../layer/layer_stack.hpp"
#include "../layer/layer_context.hpp"    


class Application {
public: 

    Window window;

    void setWindowConfig(const WinConfig& win_config);

    virtual ~Application() = default;

    virtual void onInit() {}
    virtual void onUpdate(float dt) {}
    virtual void onShutdown() {}
    void processLayerCommands();
    void updateLayers();


    template<std::derived_from<Layer> TLayer, typename... Args>
    void pushLayer(Args&&... args) {
        m_layer_stack.pushLayer(std::make_unique<TLayer>(std::forward<Args>(args)...));
    }

private:
    LayerStack m_layer_stack;
    LayerContext m_layer_context;
};