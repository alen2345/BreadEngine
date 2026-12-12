#pragma once

#include <spdlog/spdlog.h>
#include <memory>

class Log
{
public:
	static void Init();
	static std::shared_ptr<spdlog::logger>& Get() { return s_Logger; };

private:
	static std::shared_ptr<spdlog::logger> s_Logger;
};

#define LOG_TRACE(...)::Log::Get()->trace(__VA_ARGS__)
#define LOG_INFO(...)::Log::Get()->info(__VA_ARGS__)
#define LOG_WARN(...)::Log::Get()->warn(__VA_ARGS__)
#define LOG_ERROR(...)::Log::Get()->error(__VA_ARGS__)
#define LOG_CRITICAL(...)::Log::Get()->critical(__VA_ARGS__)

#if defined(_DEBUG) && defined(_MSC_VER)
	#define ENGINE_ASSERT(cond, message) \
	 do{ if(!(cond)) { LOG_CRITICAL("Assertion failed: ({}) {}", cond, message); __debugbreak(); } } while(0)
#else
	#define ENGINE_ASSERT(cond, message) ((void)0)
#endif