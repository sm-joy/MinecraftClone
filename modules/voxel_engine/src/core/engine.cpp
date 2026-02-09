#include "engine.hpp"
#include "iostream"
#include "../values/color.hpp"

void Engine::run(Application& app) {

	app.renderer.setClearColor(Values::Colors::red);

	while (app.running) {
		app.clock.tick();
		app.onUpdate(0.0);
		app.renderer.clear();
		//render 
		app.window.update();
	}
}
