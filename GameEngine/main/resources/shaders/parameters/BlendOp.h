#pragma once

#include <string>

#include "../../../util/GraphicsEnum.h"

namespace pge {
	struct BlendOp : public GraphicsEnum {

		std::string name;
		int opengl;
		int vulkan;

		BlendOp(const BlendOp& other) = delete;
		void operator=(BlendOp& other) = delete;
		bool operator==(const BlendOp& other) const { return this == &other; }

		int getOpengl() const override { return opengl; }
		int getVulkan() const override { return vulkan; }


		static const BlendOp ADD;
		static const BlendOp SUBTRACT;
		static const BlendOp REVERSE_SUBTRACT;
		static const BlendOp MIN;
		static const BlendOp MAX;
		static const BlendOp* all[5];

	private:
		BlendOp(const std::string& name, int opengl, int vulkan) : name(name), opengl(opengl), vulkan(vulkan) {}
	};
}
