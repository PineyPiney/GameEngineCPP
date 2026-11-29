#pragma once

#include <map>
#include <sstream>

#include "GLSLCodeSegmenter.h"
#include "DataType.h"

#include "../../util/extensions/primitive_extensions.h"

namespace pge {
	class ShaderParser {
	public:
		std::vector<GLSLCodeSegment> segments = {};
		int i = 0;

		std::map<string, string> defines = {};
		std::vector<string> ifdefs = {};
		std::vector<DataType::CustomType*> data = {};

		std::map<int, Variable> inVariables = {};
		std::map<int, Variable> outVariables = {};

		virtual void reset() {
			segments.clear();
			defines.clear();
			ifdefs.clear();
			data.clear();
			inVariables.clear();
			outVariables.clear();
		}

		static bool isName(char c) {
			return std::isalpha(c) || std::isdigit(c) || c == '_';
		}

		int parseInteger(const string& str) {
			if (defines.contains(str)) return parseInteger(defines[str]);
			else return std::stoi(str);
		}

		void parseLayoutQualifiers(const GLSLCodeSegment& segment, string_map& params, string& str) {
			auto openBracket = segment.code.find('(') + 1;
			auto endBracket = segment.code.find_last_of(')');
			std::stringstream bracketContents(segment.code.substr(openBracket, endBracket - openBracket));
			string param;
			while (std::getline(bracketContents, param, ',')) {
				auto equals = param.find('=');
				if (equals == string::npos) params[param] = param;
				else params[pgeutil::trimmed(param.substr(0, equals))] = pgeutil::trimmed(param.substr(equals + 1));
			}
			str = segment.code.substr(endBracket + 1);
		}

		DataType* parseDataType(const string& typeName, bool manual, const string_map& params = {}) {
			for (auto type : data) {
				if (type->name == typeName) return type;
			}

			for (auto& prim : GLSLType::all) {
				if (prim.getName() == typeName) return new DataType::Primitive(prim, manual);
			}

			if (std::regex_match(typeName, DataType::Vec::regex)) {
				char primChar = typeName[0];
				int size = pgeutil::digitToInt(*(typeName.end() - 1));
				if (primChar == 'v') return new DataType::Vec(GLSLType::FLOAT, size, manual);
				for (auto& prim : GLSLType::all) {
					if (prim.getName()[0] == primChar) {
						return new DataType::Vec(prim, size, manual);
					}
				}
			}

			else if (std::regex_match(typeName, DataType::Matrix::regex)) {
				const GLSLType& type = typeName[0] == 'd' ? GLSLType::DOUBLE : GLSLType::FLOAT;
				auto xI = typeName.find('x');
				int rows, columns;
				if (xI == string::npos) {
					rows = pgeutil::digitToInt(*(typeName.end() - 1));
					columns = rows;
				}
				else {
					rows = pgeutil::digitToInt(typeName[xI + 1]);
					columns = pgeutil::digitToInt(typeName[xI + 1]);
				}

				return new DataType::Matrix(type, rows, columns, manual);
			}

			else if (std::regex_match(typeName, DataType::Sampler::regex)) {
				char primChar = typeName[0];
				if (primChar == 's') return new DataType::Sampler(GLSLType::FLOAT, manual);
				for (auto& prim : GLSLType::all) {
					if (prim.getName()[0] == primChar) {
						return new DataType::Sampler(prim, manual);
					}
				}
			}

			else if (std::regex_match(typeName, DataType::Image::regex)) {
				char primChar = typeName[0];
				if (primChar == 'i') return DataType::Image::fromQualifiers(GLSLType::FLOAT, params, manual);
				for (auto& prim : GLSLType::all) {
					if (prim.getName()[0] == primChar) {
						return DataType::Image::fromQualifiers(prim, params, manual);
					}
				}
			}

			return NULL;
		}

		void parseGLSLStruct(const GLSLCodeSegment& segment, Variables variables) {
			int offset = 0;
			string_map layoutParams = {};
			for (auto& subsegment : segment.bracketContents) {
				std::vector<string> parts = {};
				if (subsegment.code.starts_with("layout(")) {
					string str;
					parseLayoutQualifiers(subsegment, layoutParams, str);
					if (layoutParams.contains("offset")) offset = std::stoi(layoutParams["offset"]);
					pgeutil::splitAndTrimWhitespace(str, parts);
				}
				else pgeutil::splitAndTrimWhitespace(subsegment.code, parts);

				if (parts.size() == 2) {
					auto key = parts[1];
					auto type = parseDataType(parts[0], segment.comment.find("MANUAL") != string::npos);
					if (type != NULL) {
						offset = type->align430(offset);
						auto bi = key.find('[');
						if (bi != string::npos) {
							int arraySize = parseInteger(key.substr(bi + 1, key.length() - bi - 2));
							auto array = new DataType::Array(type, parts[0], arraySize, type->manual);
							variables[key.substr(0, bi) + "[0]"] = std::pair(array, offset);
							offset += array->getSize();
						}
						else {
							variables[key] = std::pair(type, offset);
							offset += type->getSize();
						}
					}
				}
			}
		}

		virtual void parseLayout(const GLSLCodeSegment& segment, const string_map& params, const std::vector<string> parts, bool manual) = 0;
		virtual void platformParse(const GLSLCodeSegment& segment, const std::vector<string> parts, bool manual) = 0;

		void parse(string code) {
			reset();
			GLSLCodeSegmenter segmenter(code);
			segmenter.segmentCode();
			segments = *segmenter.getCurrentSegment();
			i = 0;

			while (i < segmenter.getCurrentSegment()->size()) {
				auto& segment = segmenter.getCurrentSegment()->at(i);

				std::vector<string> parts;
				pgeutil::splitAndTrimWhitespace(segment.code, parts);

				if (parts[0][0] == '#') {
					if (parts[0] == "#define") {
						if (parts.size() == 3) defines[parts[1]] = parts[2];
					}
					else if (parts[0] == "#ifdef") {
						if (parts.size() == 2) ifdefs.push_back(parts[1]);
					}
					else if (parts[0] == "#endif") {
						ifdefs.pop_back();
					}
				}

				if (std::any_of(ifdefs.begin(), ifdefs.end(), [=](string& s) { return !defines.contains(s); })) {
					i++;
					continue;
				}

				bool manual = segment.comment.find("MANUAL") != string::npos;

				if (segment.code.starts_with("const int ")) {
					auto ei = segment.code.find('=');
					if (ei != string::npos) {
						defines[pgeutil::trimmed(segment.code.substr(10, ei - 10))] = pgeutil::trimmed(segment.code.substr(ei + 1));
					}
				}
				else if (parts[0].starts_with("layout")) {
					string_map params;
					string str;
					parseLayoutQualifiers(segment, params, str);

					parts.clear();
					pgeutil::splitAndTrimWhitespace(str, parts);
					parseLayout(segment, params, parts, manual);
				}
				else platformParse(segment, parts, manual);

				parts.clear();
				i++;
			}
		}
	};
}
