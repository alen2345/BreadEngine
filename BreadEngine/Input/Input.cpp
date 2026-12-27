#include "Input/Input.h"

#include <SDL3/SDL.h>

void Input::BeginFrame()
{
	m_MouseDelta = glm::vec2(0.0f);
}

void Input::HandleEvent(const SDL_Event& e)
{
	if (e.type == SDL_EVENT_MOUSE_MOTION)
	{
		m_MouseDelta.x += e.motion.xrel;
		m_MouseDelta.y += e.motion.yrel;
	}
}

bool Input::IsKeyDown(SDL_Scancode key) const
{
	const bool* keys = SDL_GetKeyboardState(nullptr);
	return keys[key];
}