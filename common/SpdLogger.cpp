//SpdLogger.cpp
#include <stdio.h>
#include <unistd.h>
#include <iostream>
#include <sys/stat.h>
#include <spdlog/spdlog.h>
#include <spdlog/async.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>
#include "SpdLogger.h"
#include "MiscUtils.h"


logger_t CreateLogger(LOGGER_TYPE logger_type, std::string logger_name, std::string logfile, std::string pattern)
{
	//std::string file_path = GetExeDir() + "log";
	std::string file_path = "/data/HFT_data_0/log";
	
	mkdir(file_path.c_str(), 0777);
	file_path = file_path + "/" + logfile;

	spdlog::set_pattern(pattern);
	spdlog::set_level(spdlog::level::level_enum::debug);
	spdlog::flush_every(std::chrono::seconds(1));

	if (logger_type == LOGGER_TYPE::CONSOLE)
	{
		return spdlog::stdout_color_mt(logger_name);
	}
	else if (logger_type == LOGGER_TYPE::SYNC_FILE)
	{
		return spdlog::basic_logger_mt(logger_name, file_path);
	}
	else if (logger_type == LOGGER_TYPE::ASYNC_FILE)
	{
		static bool bInit = false;
		if (!bInit)
		{
			spdlog::init_thread_pool(1024 * 64, 1);
			bInit = true;
		}

		auto logger = spdlog::basic_logger_mt<spdlog::async_factory>(logger_name, file_path);
		return logger;
	}
	else if (logger_type == LOGGER_TYPE::SYNCFILE_CON)
	{
		auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
		//console_sink->set_pattern(pattern); //改了pattern颜色就失效了?

		auto file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(file_path, false);
		file_sink->set_pattern(pattern);

		std::vector<spdlog::sink_ptr> sinks;
		sinks.push_back(console_sink);
		sinks.push_back(file_sink);
		auto logger = std::make_shared<spdlog::logger>(logger_name, begin(sinks), end(sinks));
		spdlog::register_logger(logger);
		return logger;
	}
	else
	{
		return nullptr;
	}
}


void CloseAllLogger()
{
	spdlog::apply_all([&](std::shared_ptr<spdlog::logger> l) {l->flush(); });
	spdlog::shutdown();
}
