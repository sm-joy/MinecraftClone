#pragma once

#include <functional>
#include <memory>

class Layer;

enum class LayerCommandType {
	Push,
	Pop,
	PopAll,
	Insert
};

struct LayerCommand {

	using LayerConstructor = std::function<std::unique_ptr<Layer>()>;

	LayerCommandType type;
	LayerConstructor layer_constructor;
	int insert_index = -1;

	LayerCommand(LayerCommandType type) : type(type), layer_constructor(nullptr), insert_index(-1) {}

	LayerCommand(LayerCommandType type,
		LayerConstructor layer_constructor
	) : type(type), layer_constructor(layer_constructor), insert_index(-1) {}

	LayerCommand(LayerCommandType type,
		LayerConstructor layer_constructor,
		int insert_index) : type(type), layer_constructor(layer_constructor), insert_index(insert_index) {}


};


class LayerContext {
public:
	using LayerCommandList = std::vector<LayerCommand>;

	LayerContext() = default;
	~LayerContext() {
		clear();
	}

	template<std::derived_from<Layer> TLayer, typename... Args>
	void pushLayer(Args&&... args) {
		std::tuple<Args&&...> args_t = std::make_tuple(std::forward<Args>(args)...);
		m_pendingCommands.emplace_back(
			LayerCommandType::Push,
			[args_t]() mutable {
				return std::apply(
					[](auto&&... args_a) {
						return std::make_unique<TLayer>(std::forward<decltype(args_a)>(args_a)...);
					},
					std::move(args_t)
				);
			}
		);
	}

	void popLayer() {
		m_pendingCommands.emplace_back(LayerCommandType::Pop);
	}
	void popAllLayers() {
		m_pendingCommands.emplace_back(LayerCommandType::PopAll);
	}


	template<std::derived_from<Layer> TLayer, typename... Args>
	void transitionTo(Args&&... args) {
		popLayer();
		pushLayer<TLayer>(std::forward<Args>(args)...);
	}

	template<std::derived_from<Layer> TLayer, typename... Args>
	void replaceAll(Args&&... args) {
		popAllLayers();
		pushLayer<TLayer>(std::forward<Args>(args)...);
	}

	void clear() {
		m_pendingCommands.clear();
	}

	const LayerCommandList& getPendingCommands() const {
		return m_pendingCommands;
	}

private:
	LayerCommandList m_pendingCommands;
};