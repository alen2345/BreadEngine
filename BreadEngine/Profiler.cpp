#include "Profiler.h"

#include <glad/glad.h>
#include <imgui.h>
#include <algorithm>

Profiler& Profiler::Get()
{
	static Profiler instance;
	return instance;
}

void Profiler::BeginFrame(float dtSeconds)
{
	if (dtSeconds > 0.5f)
	{
		dtSeconds = 0.0f;
	}

	m_FrameMs[m_Offset] = dtSeconds * 1000.0f;
	m_Offset = (m_Offset + 1) % kHistory;

	m_DrawCalls = 0;
	m_Triangles = 0;
}

void Profiler::AddDrawCall(int triangles)
{
	++m_DrawCalls;
	m_Triangles += triangles;
}

void Profiler::SetSection(Section s, float ms)
{
	m_SectionMs[static_cast<std::size_t>(s)] = ms;
}

void Profiler::InitGpu()
{
	glGenQueries(2, m_Queries);
}

void Profiler::ShutdownGpu()
{
	if(m_Queries[0])
	{
		glDeleteQueries(2, m_Queries);
		m_Queries[0] = m_Queries[1] = 0;
	}
}

void Profiler::BeginGpu()
{
	glBeginQuery(GL_TIME_ELAPSED, m_Queries[m_QueryIndex]);
}

void Profiler::EndGpu()
{
	glEndQuery(GL_TIME_ELAPSED);
	m_QueryIssued[m_QueryIndex] = true;

	int prev = 1 - m_QueryIndex;
	if (m_QueryIssued[prev])
	{
		GLint available = 0;
		glGetQueryObjectiv(m_Queries[prev], GL_QUERY_RESULT_AVAILABLE, &available);
		if (available)
		{
			GLuint64 ns = 0;
			glGetQueryObjectui64v(m_Queries[prev], GL_QUERY_RESULT, &ns);
			m_GpuMs = static_cast<float>(ns) / 1.0e6f;
		}
	}

	m_QueryIndex = prev;
}

void Profiler::DrawUI()
{
	float sum = 0.0f, mn = 1e9f, mx = 0.0f;
	int n = 0;
	for (float v : m_FrameMs)
	{
		if (v <= 0.0f) continue;
		sum += v;
		mn = std::min(mn, v);
		mx = std::max(mx, v);
		++n;
	}

	if (n == 0) 
	{
		mn = 0.0f;
	}
	float avg = n ? sum / n : 0.0f;

	ImGui::Text("Frame: %.2f ms avg (%.0f FPS)", avg, avg > 0.0f ? 1000.0f / avg : 0.0f);
	ImGui::Text("Min %.2f ms      MAX %.2f ms", mn, mx);

	//Graphh - scale fixed to 33ms = 30fps
	ImGui::PlotLines("##frames", m_FrameMs.data(), kHistory, m_Offset,
		nullptr, 0.0f, 33.0f, ImVec2(0, 60));

	ImGui::Separator();
	ImGui::Text("Draw calls: %d", m_DrawCalls);
	ImGui::Text("Triangles: %d", m_Triangles);

	ImGui::Separator();
	ImGui::Text("CPU events:  %.3f ms", m_SectionMs[(size_t)Section::Events]);
	ImGui::Text("CPU update:  %.3f ms", m_SectionMs[(size_t)Section::Update]);
	ImGui::Text("CPU scene:  %.3f ms", m_SectionMs[(size_t)Section::SceneCpu]);
	ImGui::Text("GPU scene:  %.3f ms", m_GpuMs);
}