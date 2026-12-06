#pragma once

#include <algorithm>

#include <GLFW/glfw3.h>

#include "ResourcesLoader.h"

#include "textures/TextureLoader.h"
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

void pge::ResourcesLoader::loadInitialResources() {
	RenderShader::initDefaultShader(factory);
	Texture2D::initDefaultTexture(factory);
	Mesh::initDefaultMeshes(factory);
}

void pge::ResourcesLoader::loadResources(){

	auto shaderTime = round(timeActionM([=]() { loadShaders(); }));
	auto textureTime = round(timeActionM([=]() { loadTextures(); }));
	GameEngineLogger::info("Loaded Shaders in " + std::to_string(shaderTime) + " ms");
	GameEngineLogger::info("Loaded Textures in " + std::to_string(textureTime) + " ms");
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
void pge::ResourcesLoader::loadTextures(){
	Streams paramStreams(*this, "textures/", { "params" });
	Streams imageStreams(*this, "textures/", TextureLoader::fileTypes);

	paramStreams.useEachStream([=](auto& name, auto& stream) {
		TextureLoader::INSTANCE.loadParameters(name, stream);
	});
	imageStreams.useEachStream([=](auto& name, auto& stream) {
		TextureLoader::INSTANCE.loadTexture(name, stream, factory);
	});
}
void pge::ResourcesLoader::loadAudio(){

	}
void pge::ResourcesLoader::loadVideos(){

	}
void pge::ResourcesLoader::loadModels() {

}

void pge::ResourcesLoader::cleanUp() const{
	ShaderLoader::INSTANCE.del();
	TextureLoader::INSTANCE.del();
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

std::pair<unsigned char*, unsigned int> pge::ResourcesLoader::resourceToBytes(std::istream& stream) {
	stream.seekg(0, std::ios::end);
	size_t fileSize = stream.tellg();
	char* data = (char*)malloc(fileSize); // used to store text data
	stream.seekg(0, std::ios::beg);
	stream.read(data, fileSize);
	return { (unsigned char*) data, (unsigned int) fileSize };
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