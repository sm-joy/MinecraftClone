#include "engine.hpp"

void Engine::run(Application& app) {

	while (!app.window.shouldClose()) {
		app.updateLayers();
		app.onUpdate(0.0);
		app.processLayerCommands();

		app.window.update();
	}
}
