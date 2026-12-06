#pragma once

#include <fstream>

#include "Source.h"

#include "../util/GameEngineLogger.h"
#include "../util/SystemValues.h"

namespace pge {

	class DirectorySource : public Source {
	public:
		const std::string file;

		void fillStreamList() {
			if (!std::filesystem::is_directory(file)) {
				streamList.push_back(file);
				return;
			}

			std::string parentDir = file + s;
			for (auto& child : std::filesystem::recursive_directory_iterator(file)) {
				if (std::filesystem::is_directory(child)) continue;

				std::string fullPath = lowercaseExtension(std::filesystem::canonical(child.path()).string());
				std::string relPath = pgeutil::removePrefix(fullPath, parentDir);
				pgeutil::replaceAll(relPath, std::string{ s }.c_str(), "/");
				streamList.push_back(relPath);
			}
		}

		DirectorySource(std::string file) : file(file) {
			fillStreamList();
		}

		std::istream* getStream(const std::string& name) override {
			std::string path = file + s + name;
			try {
				std::ifstream* stream = new std::ifstream(path, std::ios_base::binary);
				return stream;
			}
			catch (std::ifstream::failure&) {
				GameEngineLogger::warn("Could not find resources file at $path");
				return NULL;
			}
		}
	};
}