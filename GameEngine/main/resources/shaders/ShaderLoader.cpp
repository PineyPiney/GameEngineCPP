#pragma once


#include <algorithm>

#include "../../util/GLFunc.h"
#include "ShaderLoader.h"
#include "../../util/GameEngineLogger.h"
#include "../ResourcesLoader.h"

void pge::ShaderLoader::loadShaders(std::set<std::string>& streams, ResourcesLoader* loader) {


	for (const std::string &fileName : streams) {

		std::optional<std::ifstream> stream = loader->getStream(fileName);
		if (!stream) continue;

		auto nmstr = std::string(fileName);
		
		int i = (int) nmstr.find_last_of(".");
		if (i <= 0) continue;
		auto suf = nmstr.substr(static_cast<std::basic_string<char, std::char_traits<char>, std::allocator<char>>::size_type>(i) + 1);

		int type = 0;
		if (suf == "vs") type = GL_VERTEX_SHADER;
		else if (suf == "fs") type = GL_FRAGMENT_SHADER;
		else if (suf == "gs") type = GL_GEOMETRY_SHADER;

		std::string code;

		try {
			std::stringstream sstream;
			auto buf = stream->rdbuf();
			sstream << buf;
			stream->close();
			code = sstream.str();
		}
		catch (std::ifstream::failure e) {
			GameEngineLogger::warn("Failed to load shader " + fileName);
		}

		size_t prefix = loader->shaderLocation.length();
		loadShader(nmstr.substr(prefix, nmstr.length() - (prefix + 3)).c_str(), code, type);
	}
}

void pge::ShaderLoader::loadShaderModule(const std::string& fileName, std::istream& stream, ResourcesLoader* loader) {
	int i = pgeutil::lastIndexOf(fileName, '.');
	if (i == -1) return;

	auto suf = fileName.substr(i);
	const ShaderStage* stage;
	if (suf == "vs") stage = &ShaderStage::VERTEX;
	else if (suf == "fs") stage = &ShaderStage::FRAGMENT;
	else if (suf == "tcs") stage = &ShaderStage::TESS_CTRL;
	else if (suf == "tes") stage = &ShaderStage::TESS_EVAL;
	else if (suf == "gs") stage = &ShaderStage::GEOMETRY;
	else if (suf == "cs") stage = &ShaderStage::COMPUTE;
	else return;

	std::stringstream sstream;
	sstream << stream.rdbuf();
	std::string code = sstream.str();

	std::string name = fileName.substr(0, fileName.length() - suf.length() - 1);
	ResourceKey key(name);

	ShaderModule* module;
	if (shaderModuleMap.contains(key)) module = shaderModuleMap[key];
	else {
		module = loader->factory->createShaderModule(name, *stage);
		if (module) shaderModuleMap[key] = module;
		else return;
	}
	loader->factory->updateShaderModule(module, code);
}

//Shader getShader(pge::ResourceKey vertexKey, pge::ResourceKey fragmentKey, std::optional<pge::ResourceKey> geometryKey);

pge::RenderShader* pge::ShaderLoader::operator[](const ResourceKey& id) {
	return RenderShader::missing;
}

void pge::ShaderLoader::del() {
	for (auto& [key, sub] : shaderMap) {
		sub.del();
	}
	shaderMap.clear();
}

pge::ShaderLoader pge::ShaderLoader::INSTANCE = pge::ShaderLoader();

std::regex pge::ShaderLoader::versionRegex = std::regex("#version\\s+\\d{3}(\\s+core)?[^\\S\n]*\n");

std::string pge::ShaderLoader::addMacro(std::string code, std::string name) {
	std::smatch results;
	if (std::regex_search(code, results, versionRegex)) {
		std::string before = results.prefix().str() + results.str();
		auto after = results.suffix().str();

		int lineNumber = (int) std::ranges::count(before, '\n');
		std::string insert = "#ifndef " + name + "\n#define " + name + "\n#endif\n#line " + std::to_string(lineNumber + 2) + "\n";

		return before + insert + after;
	}
	return code;
}

pge::RenderShader* pge::ShaderLoader::getShader(const ResourceKey& vertexKey, const ResourceKey& fragmentKey, const std::optional<ResourceKey> geometryKey) {

	auto &map = INSTANCE.shaderMap;

	pge::SubShader* vertex, *fragment;
	std::optional<SubShader*> geometry;

	if (map.count(vertexKey)) vertex = &map[vertexKey];
	else {
		GameEngineLogger::warn("Could not find vertex shader " + vertexKey.key);
		return RenderShader::missing;
	}

	if (map.count(fragmentKey)) fragment = &map[fragmentKey];
	else {
		GameEngineLogger::warn("Could not find fragment shader " + fragmentKey.key);
		return RenderShader::missing;
	}

	if(geometryKey){
		if (map.count(*geometryKey)) geometry = &map[*geometryKey];
		else{
			GameEngineLogger::warn("Could not find geometry shader " + geometryKey->key);
		}
	}

	return generateShader(vertexKey.key, *vertex, fragmentKey.key, *fragment);
}

pge::SubShader pge::ShaderLoader::generateSubShader(std::string name, std::string code, GLenum type) {
	int id = createShaderFromString(code.c_str(), type, name);

	auto uniforms = compileUniforms(code);

	return SubShader(id, uniforms);
}

pge::RenderShader* pge::ShaderLoader::generateShader(std::string vName, const SubShader& vertexShader, std::string fName, const SubShader& fragmentShader) {
	if (!isLoaded()) {
		//pge::GameEngineLogger.warn("Could not generate shader because OpenGL has not been loaded");
		return RenderShader::missing;
	}
	unsigned int ID = glCreateProgram();

		// Shader Program
	glAttachShader(ID, vertexShader.id);
	glAttachShader(ID, fragmentShader.id);
	//if (geometryShader != null) glAttachShader(ID, geometryShader.id);
	glLinkProgram(ID);

	// print linking errors if any
	checkCompileErrors(ID, 0, "$vName x $fName");

	// delete the shaders as they're linked into our program now and no longer necessary
	glDeleteShader(vertexShader.id);
	glDeleteShader(fragmentShader.id);
	//if (geometryShader != null) glDeleteShader(geometryShader.id);

	auto uniforms = std::map(vertexShader.uniforms);
	uniforms.insert(fragmentShader.uniforms.begin(), fragmentShader.uniforms.end());;

	return pge::RenderShader::missing;
}

int pge::ShaderLoader::createShaderFromString(const char* code, GLenum shaderType, std::string shaderName) {
	// Create numerical handle for shader
	int shader = glCreateShader(shaderType);

	// vertex Shader
	glShaderSource(shader, 1, &code, NULL);
	glCompileShader(shader);
	checkCompileErrors(shader, shaderType, shaderName);

	return shader;
}

std::map<std::string, std::string> pge::ShaderLoader::compileUniforms(std::string code) {
	std::map<std::string, std::string> uniforms = {};
	std::string line;
	std::stringstream shaderStream(code);
	while (std::getline(shaderStream, line, '\n')) {
		std::string part;
		auto parts = std::vector<std::string>();
		//std::string* parts = (std::string*)malloc((std::ranges::count(line, ' ') + 1) * sizeof(std::string));
		int i = 0;
		std::stringstream lineStream(line);
		while (std::getline(lineStream, part, ' ')) {

			auto commentIndex = part.find("//");
			switch (commentIndex) {
				case std::string::npos: parts.push_back(part);
				case 0: break;
				default: parts.push_back(part.substr(commentIndex));
			}
		}
		if(parts.size() == 0 || parts[0] != "uniform") continue;
		std::string name = line.substr(9 + parts[1].size(), line.size() - (10 + parts[1].size()));
		uniforms[name.c_str()] = parts[1].c_str();
		}

	return uniforms;
}

void pge::ShaderLoader::checkCompileErrors(GLuint shader, GLenum shaderType, std::string shaderName) {
	int success;
	char infoLog[512];
	if (shaderType == 0) {
		glGetProgramiv(shader, GL_LINK_STATUS, &success);
			if (!success) {
				glGetProgramInfoLog(shader, 512, NULL, infoLog);
				GameEngineLogger::warn("Could not link shaders $shaderName \n$infoLog");
			}
	}

	else {
		// Type is used later on in error debugging
		std::string type("");
		switch (shaderType) {
		case GL_VERTEX_SHADER: type = "vertex"; break;
		case GL_FRAGMENT_SHADER: type = "fragment"; break;
		case GL_GEOMETRY_SHADER: type = "geometry"; break;
		}

		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(shader, 512, NULL, infoLog);
			GameEngineLogger::warn("Could not compile $type shader $shaderName \n$infoLog");
		}
	}
}

pge::ShaderLoader::ShaderLoader() {}

void pge::ShaderLoader::loadShader(std::string name, std::string code, GLenum type) {
	SubShader shader = generateSubShader(name, code, type);
	shaderMap[ResourceKey(name)] = shader;
}
