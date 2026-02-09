#include "application.hpp"
#include "../event/event.hpp"

void Application::setWindowConfig(const WinConfig& win_config) {
	window.updateConfig(win_config);
}

void Application::onEvent(Event& event) {
	EventDispatcher dispatcher(event);
	dispatcher.on<WindowCloseEvent>(
		[this] (WindowCloseEvent& e) {
			running = false;
			return true;
		}
	);
}

void Application::onUpdate(float dt) {  
	m_layer_stack.updateLayers(m_layer_context);
	processLayerCommands();
}

void Application::processLayerCommands() {
	const LayerContext::LayerCommandList& layer_commands = m_layer_context.getPendingCommands();

	for (const LayerCommand& command : layer_commands) {
		switch (command.type)
		{
		case LayerCommandType::Push: {
			if (command.layer_constructor) {
				m_layer_stack.pushLayer(command.layer_constructor());
			}
			break;
		}
		case LayerCommandType::Pop: {
			m_layer_stack.popLayer();
			break;
		}
		case LayerCommandType::PopAll: {
			m_layer_stack.popAllLayers();
			break;
		}
		case LayerCommandType::Insert:
			break;
		default:
			break;
		}
	}

	m_layer_context.clear();
}

Application::Application() : running(true), renderer(RenderMode::RENDER_3D) {
	window.win_config.eventCallBack = [this](Event& event) {
		onEvent(event);
		m_layer_stack.propagateEvent(m_layer_context, event);
	};
}
