#pragma once

#include <array>
#include <chrono>
#include <cstddef>

class Profiler
{
public:
	enum class Section { Events, Update, SceneCpu, Count };

	static Profiler& Get();

	void BeginFrame(float dtSeconds);
	void AddDrawCall(int triangle);
	void SetSection(Section s, float ms);

	void InitGpu();
	void ShutdownGpu();
	void BeginGpu();
	void EndGpu();

	void DrawUI();

private:
	static constexpr int kHistory = 240;
	std::array<float, kHistory> m_FrameMs{};
	int m_Offset = 0;

	int m_DrawCalls = 0;
	int m_Triangles = 0;
	std::array<float, static_cast<std::size_t>(Section::Count)> m_SectionMs{};

	unsigned int m_Queries[2] = { 0, 0 }; // GPU timer queries.
	bool m_QueryIssued[2] = { false, false };
	int m_QueryIndex = 0;
	float m_GpuMs = 0.0f;
};

class ScopedTimer
{
public:
	explicit ScopedTimer(Profiler::Section s) :
		m_Section(s), m_Start(std::chrono::steady_clock::now()) {}

	~ScopedTimer()
	{
		std::chrono::duration<float, std::milli> d = std::chrono::steady_clock::now() - m_Start;
		Profiler::Get().SetSection(m_Section, d.count());
	}

private:
	Profiler::Section m_Section;
	std::chrono::steady_clock::time_point m_Start;
};