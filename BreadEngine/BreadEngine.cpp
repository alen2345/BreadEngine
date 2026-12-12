#include "BreadEngine.h"
#include "Application.h"
#include "Log.h"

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