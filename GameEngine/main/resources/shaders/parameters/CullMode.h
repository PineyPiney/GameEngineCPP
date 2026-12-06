#pragma once

#include <string>


namespace pge {
	struct CullMode {

		std::string name;
		int opengl;
		int vulkan;

		CullMode(const CullMode& other) = delete;
		void operator=(CullMode& other) = delete;
		bool operator==(const CullMode& other) const { return this == &other; }

		static const CullMode NONE;
		static const CullMode FRONT;
		static const CullMode BACK;
		static const CullMode FRONT_AND_BACK;
		static const CullMode* all[4];

	private:
		CullMode(const std::string& name, int opengl, int vulkan) : name(name), opengl(opengl), vulkan(vulkan) {}
	};
}
