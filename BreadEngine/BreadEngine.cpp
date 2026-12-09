#include "BreadEngine.h"
#include "Application.h"

int main(int, char**) {
	Application app;
	if (!app.Init()) {
		return 1;
	}

	app.Run();
	return 0;
}