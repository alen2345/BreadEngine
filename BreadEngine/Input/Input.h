#pragma once

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_scancode.h>
#include <glm/glm.hpp>

// collect input state.
class Input
{
public:
	void BeginFrame(); // call once per frame.
	void HandleEvent(const SDL_Event& e); // call for every event.

	bool IsKeyDown(SDL_Scancode key) const;
	glm::vec2 GetMouseDelta() const { return m_MouseDelta; }

private:
	glm::vec2 m_MouseDelta{ 0.0f };
};