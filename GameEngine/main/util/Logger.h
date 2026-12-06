#pragma once

#include <string>
#include <iostream>

namespace pge {
	class Logger {

	private:
		std::string name;

	public:
		Logger(const std::string& name) : name(name) {}

		void log(const std::string& msg, const std::string& level){
			std::cout << name << " [" << level << "] : " << msg << std::endl;
		}

		void info(const std::string& msg) { log(msg, "INFO"); }
		void debug(const std::string& msg) { log(msg, "DEBUG"); }
		void warn(const std::string& msg) { log(msg, "WARN"); }
		void error(const std::string& msg) { log(msg, "ERROR"); }
		void trace(const std::string& msg) { log(msg, "TRACE"); }
	};
}
