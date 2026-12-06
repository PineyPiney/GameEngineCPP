#pragma once

#include <string>

#include "../../../util/GraphicsEnum.h"

namespace pge {
	struct CompareOp : public GraphicsEnum {

		std::string name;
		int opengl;
		int vulkan;

		CompareOp(const CompareOp& other) = delete;
		void operator=(CompareOp& other) = delete;
		bool operator==(const CompareOp& other) const { return this == &other; }

		int getOpengl() const override { return opengl; }
		int getVulkan() const override { return vulkan; }


		static const CompareOp NEVER;
		static const CompareOp LESS;
		static const CompareOp EQUAL;
		static const CompareOp LEQUAL;
		static const CompareOp GREATER;
		static const CompareOp NOTEQUAL;
		static const CompareOp GEQUAL;
		static const CompareOp ALWAYS;
		static const CompareOp* all[8];

	private:
		CompareOp(const std::string& name, int opengl, int vulkan) : name(name), opengl(opengl), vulkan(vulkan) {}
	};
}
