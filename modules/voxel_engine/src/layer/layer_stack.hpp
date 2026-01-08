#pragma once
#include <vector>
#include <memory>

class Layer;
class LayerContext;
class Event;

class LayerStack {
public:
	LayerStack() = default;
	~LayerStack();

	void pushLayer(std::unique_ptr<Layer> layer);
	void popLayer();
	void popAllLayers();

	void updateLayers(LayerContext& layer_context);
	void propagateEvent(LayerContext& layer_context, Event& event);


	bool isEmpty() const;
	size_t layerCount() const;

	auto begin() { return m_layers.begin(); }
	auto end() { return m_layers.end(); }
	auto begin() const { return m_layers.begin(); }
	auto end() const { return m_layers.end(); }

private:
	std::vector<std::unique_ptr<Layer>> m_layers;
};