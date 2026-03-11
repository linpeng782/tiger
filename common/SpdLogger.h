//SpdLogger.h :
#pragma once
#include <spdlog/spdlog.h>

enum  LOGGER_TYPE
{
	CONSOLE		 = 0,
	SYNC_FILE	 = 1,
	ASYNC_FILE	 = 2,
	SYNCFILE_CON = 3
};

#define DEFAULT_LOGGER_NAME		"global"
#define DEFAULT_LOGGER_FILE		"global.log"
#define DEFAULT_PATTERN			"%Y-%m-%d %T.%F|%t|%@|%l: %v" //Nanoseconds
#define PATTERN_US				"%Y-%m-%d %T.%f|%t|%@|%l: %v" //Microseconds

typedef std::shared_ptr<spdlog::logger> logger_t;

logger_t CreateLogger(LOGGER_TYPE logger_type, std::string logger_name= DEFAULT_LOGGER_NAME,
					  std::string logfile = DEFAULT_LOGGER_FILE, std::string pattern = DEFAULT_PATTERN);

void CloseAllLogger();