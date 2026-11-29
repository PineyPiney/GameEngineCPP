#pragma once

#include <string>

#include "ShaderStage.h"
#include "ShaderParser.h"

#include "../../objects/Deletable.h"

namespace pge {
	class ShaderModule : public Deletable {
	public:
		virtual const string& getName() const = 0;
		virtual const ShaderStage& getStage() const = 0;
		virtual const string_map& getUniforms() const = 0;

		virtual void loadCode(const std::string& code, ShaderParser& parser) = 0;
	};
}