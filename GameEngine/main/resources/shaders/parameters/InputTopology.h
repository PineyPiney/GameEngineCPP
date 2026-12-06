#pragma once

#include <string>

#include "../../../util/GraphicsEnum.h"

namespace pge {
	class InputTopology : public GraphicsEnum {
	private:
		std::string name;
		int opengl;
		int vulkan;

		InputTopology(const std::string& name, int opengl, int vulkan) : name(name), opengl(opengl), vulkan(vulkan) {}
	public:

		InputTopology(const InputTopology& other) = delete;
		void operator=(InputTopology& other) = delete;
		bool operator==(const InputTopology& other) const { return this == &other; }

		const std::string& getName() const { return name; }
		int getOpengl() const override { return opengl; }
		int getVulkan() const override { return vulkan; }


		static const InputTopology POINTS;
		static const InputTopology LINES;
		static const InputTopology LINE_LOOP;
		static const InputTopology LINE_STRIP;
		static const InputTopology TRIANGLES;
		static const InputTopology TRIANGLE_STRIP;
		static const InputTopology TRIANGLE_FAN;
		static const InputTopology PATCHES;
	};
}
