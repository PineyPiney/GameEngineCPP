#pragma once

#include "Logger.h"
#include <iostream>

using namespace pge;

Logger::Logger(std::string name): name(name) {

}

void Logger::log(std::string msg, std::string level) {
	std::cout << name << " [" << level << "] : " << msg << std::endl;
}
void Logger::info(std::string msg) {
	log(msg, "INFO");
}
void Logger::debug(std::string msg) {
	log(msg, "DEBUG");
}
void Logger::warn(std::string msg){
	log(msg, "WARN");
}
void Logger::error(std::string msg){
	log(msg, "ERROR");
}
void Logger::trace(std::string msg){
	log(msg, "TRACE");
}