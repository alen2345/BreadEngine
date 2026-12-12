#include "Log.h"

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <vector>

std::shared_ptr<spdlog::logger> Log::s_Logger;

void Log::Init()
{
	auto console = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
	auto file = std::make_shared<spdlog::sinks::basic_file_sink_mt>("engine.log", true);

	console->set_pattern("[%H:%M:%S] %^[%1]%$ %v");
	file->set_pattern("[%Y-%m-%d %H:%M:%S] [%1] %v");

	s_Logger = std::make_shared<spdlog::logger>("engine",
		spdlog::sinks_init_list{ console, file });

	s_Logger->set_level(spdlog::level::trace); //show everything.
	s_Logger->flush_on(spdlog::level::warn);
}