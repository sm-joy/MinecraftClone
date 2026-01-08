#include "engine.hpp"

void Engine::run(Application& app) {

	while (app.running) {
		app.onUpdate(0.0);
		//render
		app.window.update();
	}
}
