#include "layer_stack.hpp"
#include "layer.hpp"
#include "layer_context.hpp"

LayerStack::~LayerStack() {
	popAllLayers();
}

bool LayerStack::isEmpty() const { return m_layers.empty(); }

size_t LayerStack::layerCount() const { return m_layers.size(); }


void LayerStack::pushLayer(std::unique_ptr<Layer> layer) {
	layer->onAttach();
	m_layers.push_back(std::move(layer));
}

void LayerStack::popLayer() {
	if (isEmpty()) return;

	m_layers.back()->onDetach();
	m_layers.pop_back();
}
void LayerStack::popAllLayers() {
	for (auto& layer : m_layers) {
		layer->onDetach();
	}
	m_layers.clear();
}

void LayerStack::updateLayers(LayerContext& layer_context) {
	for (auto& layer : m_layers) {
		layer->onUpdate(layer_context);
	}
}
void LayerStack::propagateEvent(LayerContext& layer_context, Event& event) {
	for (auto it = m_layers.rbegin(); it != m_layers.rend(); ++it) {
		(*it)->onEvent(layer_context, event);
	}
}