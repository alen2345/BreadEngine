#include "Core/BreadEngine.h"
#include "Core/Application.h"
#include "Debug/Log.h"

int main(int, char**)
{
	Log::Init();
	LOG_INFO("BreadEngine starting");

	Application app;
	if (!app.Init()) {
		return 1;
	}

	app.Run();
	return 0;
}