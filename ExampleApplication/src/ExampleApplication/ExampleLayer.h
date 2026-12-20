#pragma once

#include <Hydrogen.h>
#include <glm/glm.hpp>

class ExampleLayer:public Hydrogen::Layer {
	public:
		ExampleLayer(int cameraID, const Hydrogen::ResourceManager::ResourceManager& resManager, const Hydrogen::LayerData layerData);
		void onEvent(Hydrogen::Event& e) override;
		void onUpdate(std::chrono::nanoseconds deltaTime) override;
		void onAttach() override;
		void onDetach() override;

		bool onKeyPress(Hydrogen::KeyPressed& e);
		bool onKeyReleased(Hydrogen::KeyReleased& e);

	private:
		glm::vec3 velocity = {0.0f, 0.0f, 0.0f};
		glm::vec3 rotationalVelocity = {0.0f, 0.0f, 0.0f};
		Hydrogen::Ref<Hydrogen::ResourceManager::Entity::Entity> m_camera;
};
