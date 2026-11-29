#pragma once

#include <string>

#include <glad/glad.h>
#include <vulkan/vulkan_core.h>
#include <shaderc/shaderc.h>

#include "../../util/GraphicsEnum.h"

namespace pge {
	class GLSLType {

	private:
		const std::string name;
		int bytes;
		const char* symbol;

		GLSLType(const std::string name, int bytes, const char* symbol) : name(name), bytes(bytes), symbol(symbol) {}

	public:

		const std::string getName() const { return name; }
		int getBytes() const { return bytes; }
		const char* getSymbol() const { return symbol; }

		bool operator==(const GLSLType other) const {
			return this == &other;
		}

		static const GLSLType BOOL;
		static const GLSLType INT;
		static const GLSLType UINT;
		static const GLSLType INT64_T;
		static const GLSLType UINT64_T;
		static const GLSLType FLOAT;
		static const GLSLType DOUBLE;

		static const GLSLType all[7];
	};
}
