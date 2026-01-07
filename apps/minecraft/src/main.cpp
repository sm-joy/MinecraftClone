#include <engine.hpp>


class MinecraftApp : public Application {

};

int main() {
	MinecraftApp app;
	Engine::run(app);
	return 0;
}

