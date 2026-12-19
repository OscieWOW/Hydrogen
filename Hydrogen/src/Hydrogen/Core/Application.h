#pragma once

#include "Core.h"

#include "../Events/Event.h"
#include "../Events/GameEvent.h"
#include "../Events/WindowEvent.h"
#include "../Events/AppEvent.h"
#include "../Events/KeyEvent.h"
#include "LayerStack.h"
#include "../Renderer/Window.h"
#include "../Engines/RenderEngine.h"
#include "../Renderer/Shader.h"
#include "KeyCodes.h"
#include "../ResourceManager/EntityStack.h"
#include "../ResourceManager/ResourceManager.h"
#include "Log.h"

namespace Hydrogen {
	struct appSpecs {
		const std::string appName;
		RenderAPI::Renderers renderEngineType;

		appSpecs(const std::string name, RenderAPI::Renderers renderEngineType):appName(name), renderEngineType(renderEngineType) {

		}
	};

	class Application {
		public:
			Application(const appSpecs specs);
			~Application();

			virtual bool initRenderEngine();
			virtual bool createWindow();
			virtual bool loadLayers();

			bool onAppUpdate(AppUpdate& e);
			bool onAppRender(AppRender& e);

			bool onWindowClose(WindowClose& e);
			bool onWindowResize(WindowResize& e);


			void run();
			void onEvent(Event& e);

		public:
			appSpecs specs;
			bool running = true;

			std::chrono::time_point<std::chrono::steady_clock> appStart;
			//std::chrono::duration<std::chrono::high_resolution_clock> frameTime;

		protected:
			LayerStack m_layerStack;
			Ref<RenderAPI::Window> m_window;
			Ref<RenderAPI::RenderEngine> m_renderEngine;
			std::vector<Hydrogen::Ref<RenderAPI::Context>> m_contexts;
			ResourceManager::ResourceManager m_resourceManager;

	};
	Application* createApp();
}
