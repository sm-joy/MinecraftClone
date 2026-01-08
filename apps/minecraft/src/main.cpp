#include <engine.hpp>


class MinecraftApp : public Application {

};

int main() {
	MinecraftApp app;
	app.setWindowConfig(
		WinConfig(
			"Minecraft App",
			800, 600,
			true,
			false
		)
	);
	Engine::run(app);
	return 0;
}

