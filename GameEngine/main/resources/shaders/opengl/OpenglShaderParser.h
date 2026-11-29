#pragma once

#include "../ShaderParser.h"

namespace pge {
	class OpenglShaderParser : public ShaderParser {

	public:

		string_map uniforms;
		std::map<string, int> ssbos;

		OpenglShaderParser() {}

		void reset() override {
			ShaderParser::reset();
			uniforms.clear();
			ssbos.clear();
			defines["OPENGL"] = "1";
		}

		void addUniform(const DataType* type, const string& name);

		void parseLayout(const GLSLCodeSegment& segment, const string_map& params, const std::vector<string> parts, bool manual) override {
			if (std::find(parts.begin(), parts.end(), "buffer") != parts.end() && params.contains("binding")) {
				auto& nextSegment = segments[i + 1];
				string storageName;
				if (std::all_of(nextSegment.code.begin(), nextSegment.code.end(), isName)) {
					i++;
					storageName = nextSegment.code;
				}
				else storageName = parts.back();

				ssbos[storageName] = std::stoi(params.find("binding")->second);
			}
		}

		void platformParse(const GLSLCodeSegment& segment, const std::vector<string> parts, bool manual) override {
			if (parts[0] == "struct") {
				string structName = pgeutil::removeSuffix(parts[1], "{");
				pgeutil::trim(structName);
				Variables variables;
				parseGLSLStruct(segment, variables);
				data.push_back(new DataType::Struct(structName, variables, manual));
			}
			else if (parts[0] == "uniform" && !manual) {
				auto type = parseDataType(parts[1], false);
				if (type != NULL) addUniform(type, parts[2]);
			}
		}

	};
}