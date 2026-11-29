#pragma once

#include "Logger.h"

namespace pge {
	class GameEngineLogger {
	public:
        static Logger logger;

        static void info(std::string msg);
        static void debug(std::string msg);
        static void warn(std::string msg);
        static void error(std::string msg);
        static void trace(std::string msg);
	};
}