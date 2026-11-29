#pragma once

#include <string>
#include <vector>
#include <istream>

#include "../util/extensions/string_extensions.h"

namespace pge {
	class Source {
	public:
		std::vector<std::string> streamList;

		virtual std::istream* getStream(const std::string& name) = 0;

		static std::string lowercaseExtension(const std::string& file){
			auto i = file.find('.');
			return i == std::string::npos ? file : file.substr(0, i + 1) + pgeutil::lowercase(file.substr(i + 1));
		}
	};
}
