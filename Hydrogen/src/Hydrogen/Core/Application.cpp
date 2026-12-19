#include "Application.h"

namespace Hydrogen {
	Application::Application(const appSpecs specs):appStart(std::chrono::steady_clock::now()), specs(specs) {
		RenderAPI::renderAPI = specs.renderEngineType;
		m_renderEngine = createRef<RenderAPI::RenderEngine>();
		m_resourceManager = ResourceManager::ResourceManager();
	}
	Application::~Application() {
	}

	bool Application::initRenderEngine() {
		Hydrogen::Scope<RenderAPI::Shader> shader = RenderAPI::Shader::createShader();
		
		shader->addShaderCode(RenderAPI::ShaderType::VERTEX, R"(
			#version 330 core
			layout(location = 0) in vec3 aPos;
			
			uniform mat4 projection;
			uniform mat4 view;
			uniform mat4 model;

			out vec4 pos;

			void main() {
				pos = vec4(aPos,1.0f);
				gl_Position = projection * view * model * vec4(aPos, 1.0);
			}
		)");
		shader->addShaderCode(RenderAPI::ShaderType::FRAGMENT, R"(
			#version 330 core
			out vec4 FragColor;

			in vec4 pos;	

			void main() {
				FragColor = pos+0.6;
			} 
		)");
		
		m_renderEngine->init(std::move(shader));
		
		return true;
	}
	bool Application::createWindow() {
		RenderAPI::WindowData windowData = RenderAPI::WindowData(specs.appName, 800, 600);
		m_window = m_renderEngine->createWindow(std::move(windowData), BIND_EVENT_FUNCTION(onEvent));
		int cameraIndex = m_resourceManager.entityStack->addEntity(createRef<ResourceManager::Entity::Entity>("Camera"));
		m_resourceManager.entityStack->getEntity(cameraIndex)->pos.z = 1.0f;
		m_contexts.push_back(createRef<RenderAPI::Context>(0, 0, m_window->m_data.width, m_window->m_data.height, m_window,cameraIndex));
		return true;
	}
	bool Application::loadLayers() { return true; }



	void Application::run() {
		std::vector<RenderAPI::Vertex> vertices = {
			RenderAPI::Vertex(glm::vec3(-0.5f,0.5f,0.0f), glm::vec3(0.0f,1.0f,0.0f), glm::vec2(0.0f, 1.0f)),
			RenderAPI::Vertex(glm::vec3(-0.5f,-0.5f,0.0f), glm::vec3(0.0f,1.0f,0.0f), glm::vec2(0.0f, 0.0f)),
			RenderAPI::Vertex(glm::vec3(0.5f,-0.5f,0.0f), glm::vec3(0.0f,1.0f,0.0f), glm::vec2(1.0f, 0.0f)),
			RenderAPI::Vertex(glm::vec3(0.5f,0.5f,0.0f), glm::vec3(0.0f,1.0f,0.0f), glm::vec2(1.0f, 1.0f))
		};
		std::vector<unsigned int> indices = {0, 1, 3, 3, 1, 2};

		RenderAPI::Mesh mesh = RenderAPI::Mesh(vertices, indices, "texture");
		
		m_resourceManager.meshStack.push_back(mesh);

		Ref<ResourceManager::Entity::Entity> entity = createRef<ResourceManager::Entity::Entity>("Plane");
		entity->meshID = m_resourceManager.meshStack.size()-1;

		m_renderEngine->addDrawMesh(entity, m_resourceManager);

		auto frameStart = std::chrono::high_resolution_clock::now();
		auto frameTime = std::chrono::high_resolution_clock::now()-frameStart;
		while(running && m_window->windowOpen) {
			frameTime = std::chrono::high_resolution_clock::now() - frameStart;
			frameStart = std::chrono::high_resolution_clock::now();

			AppUpdate e = AppUpdate(frameTime);
			onEvent(e);

			m_window->onUpdate();
			
			m_renderEngine->onUpdate(frameTime);
			for(auto context:m_contexts) {
				m_renderEngine->setContext(context, m_resourceManager);
				m_renderEngine->onRender(m_resourceManager);
				context->window->onDrawUpdate();
			}
		}
	}

	void Application::onEvent(Event& e) {
		Hydrogen::Scope<EventDispatcher> dispatcher = Hydrogen::createScope<EventDispatcher>(e);

		//H_CORE_MESSAGE(e.traceEvent());

		//App Events
		dispatcher->dispatch<AppUpdate>(BIND_EVENT_FUNCTION(onAppUpdate));
		dispatcher->dispatch<AppRender>(BIND_EVENT_FUNCTION(onAppRender));

		//Window Events
		dispatcher->dispatch<WindowClose>(BIND_EVENT_FUNCTION(onWindowClose));
		dispatcher->dispatch<WindowResize>(BIND_EVENT_FUNCTION(onWindowResize));

		m_layerStack.onEvent(e);
	}

	bool Application::onAppUpdate(AppUpdate& e) {
		m_layerStack.onUpdate(e.deltaTime);
		return true;
	}
	bool Application::onAppRender(AppRender& e) {
		return true;
	}

	bool Application::onWindowClose(WindowClose& e) {
		running = false;
		return true;
	}

	bool Application::onWindowResize(WindowResize& e) {
		m_contexts[0]->width = e.getWidth();
		m_contexts[0]->height = e.getHeight();
		return true;
	}
}
