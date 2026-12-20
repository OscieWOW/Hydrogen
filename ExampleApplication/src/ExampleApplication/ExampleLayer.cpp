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
	m_camera->translate(velocity*(float)deltaTime.count()*(float)std::pow(10.0f, -9.0f), {Hydrogen::ResourceManager::Entity::TransformMode::RELATIVE, Hydrogen::ResourceManager::Entity::TransformMode::GLOBAL, Hydrogen::ResourceManager::Entity::TransformMode::RELATIVE});
	m_camera->setRotation(rotationalVelocity*(float)deltaTime.count()*(float)std::pow(10.0f, -9.0f));
}
void ExampleLayer::onAttach() {
	m_layerLog.message("on attach");
}
void ExampleLayer::onDetach() {
	m_layerLog.message("on detach");
}

bool ExampleLayer::onKeyPress(Hydrogen::KeyPressed& e) {
	switch(e.getKeycode()) {
		case(Hydrogen::Key::W): {
			velocity.z = 3.0f;
			break;
		}
		case(Hydrogen::Key::S): {
			velocity.z = -3.0f;
			break;
		}
		case(Hydrogen::Key::A): {
			velocity.x = -3.0f;
			break;
		}
		case(Hydrogen::Key::D): {
			velocity.x = 3.0f;
			break;
		}	
		case(Hydrogen::Key::Escape): {
			Hydrogen::WindowClose e = Hydrogen::WindowClose();
			m_layerData.onEvent(e);
			break;
		}
		case(Hydrogen::Key::Right): {
			rotationalVelocity.y = -1.0f;
			break;
		}
		case(Hydrogen::Key::Left): {
			rotationalVelocity.y = 1.0f;
			break;
		}
	}
	return true;
}

bool ExampleLayer::onKeyReleased(Hydrogen::KeyReleased& e) {
	switch(e.getKeycode()){
		case(Hydrogen::Key::W): {
			velocity.z = 0.0f;
			break;
		}
		case(Hydrogen::Key::S): {
			velocity.z = 0.0f;
			break;
		}
		case(Hydrogen::Key::A): {
			velocity.x = 0.0f;
			break;
		}
		case(Hydrogen::Key::D): {
			velocity.x = 0.0f;
			break;
		}
		case(Hydrogen::Key::Right): {
			rotationalVelocity.y = 0.0f;
			break;
		}
		case(Hydrogen::Key::Left): {
			rotationalVelocity.y = 0.0f;
			break;
		}
	}
	return true;
}

