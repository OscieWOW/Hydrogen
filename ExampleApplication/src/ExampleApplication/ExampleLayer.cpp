#include "ExampleLayer.h"

ExampleLayer::ExampleLayer(int cameraID, const Hydrogen::ResourceManager::ResourceManager& resManager, const Hydrogen::LayerData layerData):Layer(layerData) {
	m_camera = resManager.entityStack->getEntity(cameraID);
}
void ExampleLayer::onEvent(Hydrogen::Event& e) {
	Hydrogen::EventDispatcher dispatcher = Hydrogen::EventDispatcher(e);
	dispatcher.dispatch<Hydrogen::KeyPressed>(BIND_EVENT_FUNCTION(onKeyPress));
	dispatcher.dispatch<Hydrogen::KeyReleased>(BIND_EVENT_FUNCTION(onKeyReleased));

}
void ExampleLayer::onUpdate(std::chrono::nanoseconds deltaTime) {
	m_camera->translate(velocity*(float)deltaTime.count()*(float)std::pow(10.0f, -9.0f));
}
void ExampleLayer::onAttach() {
	m_layerLog.message("on attach");
}
void ExampleLayer::onDetach() {
	m_layerLog.message("on detach");
}

bool ExampleLayer::onKeyPress(Hydrogen::KeyPressed& e) {
	if(e.getKeycode() == Hydrogen::Key::W) {
		velocity.z = -3.0f;
	}
	if(e.getKeycode() == Hydrogen::Key::S) {
		velocity.z = 3.0f;
	}
	if(e.getKeycode() == Hydrogen::Key::Escape) {
		Hydrogen::WindowClose e = Hydrogen::WindowClose();
		m_layerData.onEvent(e);
	}
	return true;
}

bool ExampleLayer::onKeyReleased(Hydrogen::KeyReleased& e) {
	if(e.getKeycode() == Hydrogen::Key::W || e.getKeycode() == Hydrogen::Key::S) {
		velocity.z = 0;
	}
	return true;
}

