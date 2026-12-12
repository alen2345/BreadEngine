#include "Application.h"

#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <cstdio>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

//LOOPS APPLICATION//
bool Application::Init()
{
	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		std::printf("SDL_Init failed: %s\n", SDL_GetError());
		return false;
	}

	//OpenGL 3.3 Core Context-
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24); // 24-bit depth buffer

	m_Window = SDL_CreateWindow("BreadEngine", 1280, 720,
		SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE); // Name, Resolution

	if (!m_Window)
	{
		std::printf("SDL_CreateWindow failed: %s\n", SDL_GetError());
		return false;
	}

	//OpenGL State Context-
	m_GLContext = SDL_GL_CreateContext(m_Window);
	if (!m_GLContext)
	{
		std::printf("SDL_GL_CreateContext failed: %s\n", SDL_GetError());
		return false;
	}

	//Testing if GLAD failed to look OpenGL functions through SDL-
	if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
	{
		std::printf("Failed to load OpenGL functions\n");
		return false;
	}

	SDL_GL_SetSwapInterval(1); // Vsync ON-

	std::printf("OpenGL %s on %s\n", glGetString(GL_VERSION), glGetString(GL_RENDERER));

	int w = 0, h = 0;
	SDL_GetWindowSizeInPixels(m_Window, &w, &h); //Windows Resolution Size-
	glViewport(0, 0, w, h);

	if (h > 0) m_Camera.aspect = (float)w / (float)h;

	glEnable(GL_DEPTH_TEST);

	m_Camera.position = glm::vec3(0.0f, 1.0f, 4.0f);
	m_Camera.pitch = -15.0f;

	const char* basePath = SDL_GetBasePath();
	std::string base = basePath ? basePath : "";

	if (!m_Shader.LoadFromFiles(base + "shaders/basic.vert",
								  base + "shaders/basic.frag"))
	{
		return false;
	}

	std::printf("Shader loaded OK\n");

	std::vector<float> vertices = 
	{	-0.5f, -0.5f, 0.5f, //front bottom left
		0.5f, -0.5f, 0.5f, //front bottom right
		0.5f, 0.5f, 0.5f, // front top right
		-0.5f, 0.5f, 0.5f, //front top left
		-0.5f, -0.5, -0.5f, //back bottom left
		0.5f, -0.5f, -0.5f, //back bottom right
		0.5f, 0.5f, -0.5f, //back top right
		-0.5f, 0.5f, -0.5f //back top left
	};

	std::vector<unsigned int>indices =
	{
		0, 1, 2,  2, 3, 0, //front (+z)
		5, 4, 7,  7, 6, 5, //back (-z)
		1, 5, 6,  6, 2, 1, //right (+x)
		4, 0, 3,  3, 7, 4, //left (-x)
		3, 2, 6,  6, 7, 3, //top (+y)
		4, 5, 1,  1, 0, 4 // bottom (-y)
	};

	if (!m_Mesh.Create(vertices, indices))
	{
		return false;
	}

	m_Running = true;
	return true;
}

void Application::Run()
{
	Uint64 last = SDL_GetPerformanceCounter();

	while (m_Running)
	{
		Uint64 now = SDL_GetPerformanceCounter();
		float dt = float(now - last) / float(SDL_GetPerformanceFrequency());
		last = now;

		ProcessEvents();
		Update(dt);
		Render();
	}
}

void Application::ProcessEvents()
{
	SDL_Event e;
	while (SDL_PollEvent(&e))
	{
		switch (e.type)
		{
		case SDL_EVENT_QUIT:
			m_Running = false;
			break;

		case SDL_EVENT_KEY_DOWN:
			if (e.key.key == SDLK_ESCAPE)
			{
				m_Running = false;
			}
			break;

		case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
			glViewport(0, 0, e.window.data1, e.window.data2);

			if (e.window.data2 > 0)
			{
				m_Camera.aspect = (float)e.window.data1 / (float)e.window.data2;
			}

			break;
		}
	}
}

void Application::Update(float dt)
{
	m_Time += dt;
	m_CubeTransform.rotation = glm::angleAxis(m_Time, glm::normalize(glm::vec3(0.5f, 1.0f, 0.0f)));
}

void Application::Render()
{
	glClearColor(0.08f, 0.08f, 0.12f, 1.0f); //App Background Color
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Drawing
	m_Shader.Bind();
	m_Shader.SetMat4("uModel", m_CubeTransform.GetMatrix());
	m_Shader.SetMat4("uView", m_Camera.GetViewMatrix());
	m_Shader.SetMat4("uProjection", m_Camera.GetProjectionMatrix());
	m_Mesh.Draw();


	SDL_GL_SwapWindow(m_Window); //Finished Frame here
}

void Application::Shutdown()
{
	m_Mesh.Destroy();
	m_Shader.Destroy();

	if (m_GLContext)
	{
		SDL_GL_DestroyContext(m_GLContext);
		m_GLContext = nullptr;
	}

	if (m_Window)
	{
		SDL_DestroyWindow(m_Window);
		m_Window = nullptr;
	}

	SDL_Quit();
}

Application::~Application()
{
	Shutdown();
}