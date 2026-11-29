#pragma once

#include <string>

namespace pge {
	class Logger {
	public:
		Logger(std::string name);

		void log(std::string msg, std::string level);
		void info(std::string msg);
		void debug(std::string msg);
		void warn(std::string msg);
		void error(std::string msg);
		void trace(std::string msg);

	private:
		std::string name;
	};
}
