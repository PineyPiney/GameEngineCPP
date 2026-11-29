#pragma once

#include <algorithm>

#include <GLFW/glfw3.h>

#include "ResourcesLoader.h"
#include "../util/GameEngineLogger.h"
#include "../util/maths/maths.h"

pge::ResourcesLoader::ResourcesLoader(ResourceFactory* factory, const std::vector<Source*> sources): factory(factory), sources(sources),
	shaderLocation(std::string("shaders") + s) {
	textureLocation = "textures" + s;
	fontLocation = "textures" + s + std::string("fonts") + s;
	audioLocation = "audio" + s;
	videoLocation = "videos" + s;
	modelLocation = "models" + s;
	INSTANCE = this;
}

std::map<std::string, std::ifstream*> pge::ResourcesLoader::getStreams() {

	std::map<std::string, std::ifstream*> map = {};
	
	for (std::string name : streamList) {
		std::optional<std::ifstream> stream = getStream(name);
		if (stream) {
			std::ifstream& s = *stream;
			stream->exceptions(std::ifstream::failbit || std::ifstream::badbit);
			map[name] = &s;
		}
	}

	return map;
}

void pge::ResourcesLoader::loadInitialResources() {
	RenderShader::initDefaultShader(*this);
}

void pge::ResourcesLoader::loadResources(){

	auto shaderTime = round(timeActionM([=]() { loadShaders(); }));
	GameEngineLogger::info("Loaded Shaders in " + std::to_string(shaderTime) + " ms");
	//auto streamMap = getStreams();

	//GameEngineLogger::info("Loaded Shaders in " + std::to_string(round(timeActionM([this, streamMap]() { loadShaders(streamMap); }), 2)) + " ms");
	//GameEngineLogger::info("Loaded Textures in " + std::to_string(round(timeActionM([this, streamMap]() { loadTextures(streamMap); }), 2)) + " ms");
	//GameEngineLogger::info("Loaded Audio in " + std::to_string(round(timeActionM([this, streamMap]() { loadAudio(streamMap); }), 2)) + " ms");
	//GameEngineLogger::info("Loaded Videos in " + std::to_string(round(timeActionM([this, streamMap]() { loadVideos(); }), 2)) + " ms");
	//GameEngineLogger::info("Loaded Models in " + std::to_string(round(timeActionM([this, streamMap]() { loadModels(streamMap); }), 2)) + " ms");
}

void pge::ResourcesLoader::loadShaders(){
	Streams(*this, "shaders/").useEachStream([=](auto& name, auto& stream) {
		ShaderLoader::INSTANCE.loadShaderModule(name, stream, this);
	});
	ShaderLoader::INSTANCE.reloadAll();
}
void pge::ResourcesLoader::loadTextures(std::map<std::string, std::ifstream*> streamMap){
	//TextureLoader::INSTANCE.loadTextures(streamMap);
}
void pge::ResourcesLoader::loadAudio(std::map<std::string, std::ifstream*> streamMap){

	}
void pge::ResourcesLoader::loadVideos(){

	}
void pge::ResourcesLoader::loadModels(std::map<std::string, std::ifstream> streamMap) {

}

void pge::ResourcesLoader::cleanUp() const{
	ShaderLoader::INSTANCE.del();
	//TextureLoader::INSTANCE.del();
	//AudioLoader::INSTANCE.del();
	//VideoLoader::INSTANCE.del();
	//ModelLoader::INSTANCE.del();
}


std::string pge::ResourcesLoader::lowercaseExtension(std::string file) {
	int index = (int)file.find_last_of('.') + 1;
	std::transform(file.begin() + index, file.end(), file.begin() + index, tolower);
	return file;
}

double pge::ResourcesLoader::timeAction(std::function<void()> action) {
	double start = glfwGetTime();
	action();
	return glfwGetTime() - start;

}

double pge::ResourcesLoader::timeActionM(std::function<void()> action) {
	double start = glfwGetTime();
	action();
	return (glfwGetTime() - start) * 1000.0;

}

std::pair<char*, unsigned int> pge::ResourcesLoader::resourceToBytes(std::ifstream& stream) {
	stream.seekg(0, std::ios::end);
	size_t fileSize = stream.tellg();
	char* data = (char*)malloc(fileSize); // used to store text data
	stream.seekg(0, std::ios::beg);
	stream.read(data, fileSize);
	return { data, (unsigned int) fileSize };
}

/**
		fun ioResourceToByteBuffer(stream: InputStream, bufferSize: Int = 1024, resize: Boolean = true): ByteBuffer {

			val rbc: ReadableByteChannel = Channels.newChannel(stream)
			var buffer: ByteBuffer = BufferUtils.createByteBuffer(bufferSize)

			while (true) {
				val bytes = rbc.read(buffer)
				if (bytes == -1 || !resize) {
					break
				}
				if (buffer.remaining() == 0) {
					buffer = resizeBuffer(buffer, buffer.capacity() * 2)
				}
			}

			buffer.flip()
			return buffer
		}

		private fun resizeBuffer(buffer: ByteBuffer, newCapacity: Int): ByteBuffer {
			val newBuffer = BufferUtils.createByteBuffer(newCapacity)
			buffer.flip()
			newBuffer.put(buffer)
			return newBuffer
		}
	}
}
*/