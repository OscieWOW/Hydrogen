#include "RenderEngine.h"

namespace Hydrogen::RenderAPI {
	RenderEngine::RenderEngine() {
		m_renderer = Renderer::createRenderer();
	}
	RenderEngine::~RenderEngine() {
		m_shader->deleteShader();
	}

	void RenderEngine::onUpdate(std::chrono::nanoseconds deltaT) {}

	void RenderEngine::setContext(Hydrogen::Ref<Context> context, const ResourceManager::ResourceManager& resManager) {
		m_renderer->setCurrentContext(context, resManager);
		m_shader->useProgram();

		m_camera = resManager.entityStack->getEntity(context->cameraIndex);

		glm::mat4 projection = glm::mat4(1.0f);
		projection = glm::perspective(glm::radians(45.0f), (float)context->width/context->height, 0.1f, 100.0f);
		m_shader->passUniform("projection", projection);
		//H_CORE_TRACE("projection:");
		//H_CORE_TRACE("({}, {}, {}, {})", projection[0].x, projection[0].y, projection[0].z, projection[0].w);
		//H_CORE_TRACE("({}, {}, {}, {})", projection[1].x, projection[1].y, projection[1].z, projection[1].w);
		//H_CORE_TRACE("({}, {}, {}, {})", projection[2].x, projection[2].y, projection[2].z, projection[2].w);
		//H_CORE_TRACE("({}, {}, {}, {})", projection[3].x, projection[3].y, projection[3].z, projection[3].w);

	}

	void RenderEngine::onRender(const ResourceManager::ResourceManager& resManager) {
		m_renderer->Clear();
		m_shader->useProgram();
		
		for(auto meshIndex:m_renderQueueIndex) {
			glm::mat4 view = glm::lookAt(m_camera->pos, m_camera->pos+m_camera->dir, glm::vec3(0.0f, 1.0f, 0.0f));
			
			m_shader->passUniform("view", view);
			m_shader->passUniform("model", m_modelMatrices[meshIndex]);

			m_renderer->drawGeometry(meshIndex);
		}
	}
	void RenderAPI::RenderEngine::addDrawMesh(Hydrogen::Ref<ResourceManager::Entity::Entity> entity, const ResourceManager::ResourceManager& resManager) {
		auto mesh = resManager.meshStack[entity->meshID];
		m_renderQueueIndex.push_back(m_renderer->bindGeometry(mesh));
		m_shader->useProgram();

		glm::quat rotation = glm::rotation(glm::vec3(0.0f, 0.0f, -1.0f), entity->dir);

		glm::mat4 transform = glm::toMat4(rotation);
		transform = glm::translate(transform, entity->pos);

		m_modelMatrices.push_back(transform);
	}
	void RenderEngine::init(Hydrogen::Scope<Shader> shader) {
		shader->compileProgram();
		m_shader = std::move(shader);
		m_renderer->init();
		setClearColour(Colour(0, 239, 6));
	}
	void RenderEngine::setClearColour(Colour colour) {
		m_renderer->setClearColour(std::move(colour));
	}
	Hydrogen::Ref<Window> RenderEngine::createWindow(WindowData data, std::function<void(Hydrogen::Event&)> onEvent) {
		Hydrogen::Ref<Window> window = RenderAPI::Window::createWindow(std::move(data));
		window->setEventCallback(onEvent);
		return std::move(window);
	}
}
