#pragma once

#include "Engine.h"
#include "../Renderer/RenderAPI.h"
#include "../ResourceManager/ResourceManager.h"
#include "../Renderer/Mesh.h"
#include "../ResourceManager/EntityStack.h"
#include "../Renderer/Shader.h"

#include <glm/glm.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>

namespace Hydrogen::RenderAPI {
	class  RenderEngine: public Hydrogen::Engine {
		public:
			RenderEngine();
			~RenderEngine();

			void onUpdate(std::chrono::nanoseconds deltaT) override;
			void setContext(Hydrogen::Ref<Context> context, const ResourceManager::ResourceManager& resManager);
			void onRender(const ResourceManager::ResourceManager& resManager);
			void addDrawMesh(Hydrogen::Ref<ResourceManager::Entity::Entity> entity, const ResourceManager::ResourceManager& resManager);
			void init(Scope<RenderAPI::Shader> shader);
			void setClearColour(RenderAPI::Colour colour);

			Hydrogen::Ref<Window> createWindow(WindowData data, std::function<void(Hydrogen::Event&)> onEvent);

		protected:
			Hydrogen::Scope<RenderAPI::Shader> m_shader;
			Hydrogen::Ref<RenderAPI::Renderer> m_renderer;

			Hydrogen::Ref<ResourceManager::Entity::Entity> m_camera;

			std::vector<int> m_renderQueueIndex;
			std::vector<glm::mat4> m_modelMatrices;
	};
}
