#pragma once

#include "Core.h"
#include "Log.h"

extern Hydrogen::Application* Hydrogen::createApp();

int main() {
	Hydrogen::Log::logInit();

	H_CORE_TRACE("INIT APP");
	Hydrogen::Application* app = Hydrogen::createApp();

	H_CORE_TRACE("INIT WINDOW");
	if(!app->createWindow()) {
		H_CORE_FATAL("Failed to init the window");
	}
	
	H_CORE_TRACE("INIT RENDER ENGINE");
	if(!app->initRenderEngine()) {
		H_CORE_FATAL("Failed to init the render engine");
	}

	H_CORE_TRACE("LOAD LAYERS");
	if(!app->loadLayers()) {
		H_CORE_FATAL("Failed to load layers");
	}

	H_CORE_TRACE("running the app");
	app->run();

	H_CORE_TRACE("deleting the app");
	delete app;

	return 0;
}
