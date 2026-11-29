#pragma once

#include <string>
#include <glad/glad.h>
#include <vulkan/vulkan_core.h>
#include <shaderc/shaderc.h>

#include "../../util/GraphicsEnum.h"

namespace pge {
	class ShaderStage : public GraphicsEnum {

	public:

		int shaderc;
		bool isGraphics, isCompute;

		const std::string getName() const;
		int getOpengl() const override;
		int getVulkan() const override;

		bool operator==(const ShaderStage other) const {
			return this == &other;
		}

		static const ShaderStage VERTEX;
		static const ShaderStage FRAGMENT;
		static const ShaderStage TESS_CTRL;
		static const ShaderStage TESS_EVAL;
		static const ShaderStage GEOMETRY;
		static const ShaderStage COMPUTE;

	private:
		ShaderStage(const std::string name, int opengl, int vulkan, int shaderc, bool graphics, bool compute);

		const std::string name;
		int opengl, vulkan;
		
	};
}
