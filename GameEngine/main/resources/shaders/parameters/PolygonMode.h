#pragma once

#include <string>

#include "../../../util/GraphicsEnum.h"

namespace pge {
	struct PolygonMode : public GraphicsEnum {

		std::string name;
		int opengl;
		int vulkan;

		PolygonMode(const PolygonMode& other) = delete;
		void operator=(PolygonMode& other) = delete;
		bool operator==(const PolygonMode& other) const { return this == &other; }

		int getOpengl() const override { return opengl; }
		int getVulkan() const override { return vulkan; }


		static const PolygonMode POINTS;
		static const PolygonMode LINE;
		static const PolygonMode FILL;
		static const PolygonMode* all[3];

	private:
		PolygonMode(const std::string& name, int opengl, int vulkan) : name(name), opengl(opengl), vulkan(vulkan) {}
	};
}
