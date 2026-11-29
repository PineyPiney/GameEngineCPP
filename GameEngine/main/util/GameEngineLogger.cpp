#pragma once

#include "GameEngineLogger.h"

pge::Logger pge::GameEngineLogger::logger = pge::Logger("Game Engine");

void pge::GameEngineLogger::info(std::string msg) {
	logger.info(msg);
}
void pge::GameEngineLogger::debug(std::string msg) {
	logger.debug(msg);
}
void pge::GameEngineLogger::warn(std::string msg) {
	logger.warn(msg);
}
void pge::GameEngineLogger::error(std::string msg) {
	logger.error(msg);
}
void pge::GameEngineLogger::trace(std::string msg) {
	logger.trace(msg);
}