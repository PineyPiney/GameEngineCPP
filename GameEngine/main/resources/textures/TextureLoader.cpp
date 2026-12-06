#pragma once

#define STB_IMAGE_IMPLEMENTATION
#include <stb-master/stb.h>
#include <stb-master/stb_image.h>


#include "TextureLoader.h"
#include "../ResourcesLoader.h"
#include "../../util/extensions/string_extensions.h"

namespace pge {

	unsigned char* TextureLoader::readTextureData(std::istream& stream, int* width, int* height, int* numChannels, bool flip, int desiredChannels) {
		auto [bytes, size] = ResourcesLoader::resourceToBytes(stream);
		stbi_set_flip_vertically_on_load(flip);
		return stbi_load_from_memory(bytes, size, width, height, numChannels, desiredChannels);
	}

	template<typename V>
	const V& parse(const std::string& name, const V** type, int size) {
		const V** end = type + size;
		auto i = std::find_if(type, end, [name](const V* v) { return v->name == name; });
		return i == end ? **type : **i;
	}

	void TextureLoader::loadParameters(const std::string& fileName, std::istream& stream) {
		TextureParameters* current = NULL;
		std::string dir = pgeutil::removeSuffix(fileName, ".params");
		char line[32];
		std::vector<std::string> parts;
		while (!stream.eof()) {
			stream.getline(line, 32);
			std::string s = line;
			if (*line == '"') {
				std::string name = s.substr(1, pgeutil::lastIndexOf(s, '"') - 1);
				if (!flags.contains(name)) flags[name] = TextureParameters();
				current = &flags[name];
			}
			else if (current && std::isspace(*line)) {

				parts.clear();
				pgeutil::splitAndTrim(s, parts, ':');
				if (parts[0] == "target") current->target = std::stoi(parts[1]);
				else if (parts[0] == "flip") current->flip = std::stoi(parts[1]);
				else if (parts[0] == "channels") current->numChannels = std::stoi(parts[1]);

				else if (parts[0] == "wrap") current->withWrapping(parse(parts[1], TextureWrap::all, 5));
				else if (parts[0] == "wrapS") current->wrapS = &parse(parts[1], TextureWrap::all, 5);
				else if (parts[0] == "wrapT") current->wrapT = &parse(parts[1], TextureWrap::all, 5);
				else if (parts[0] == "wrapR") current->wrapR = &parse(parts[1], TextureWrap::all, 5);

				else if (parts[0] == "filter") current->withFilter(parse(parts[1], TextureFilter::all, 6));
				else if (parts[0] == "minFilter") current->minFilter = &parse(parts[1], TextureFilter::all, 6);
				else if (parts[0] == "magFilter") current->magFilter = &parse(parts[1], TextureFilter::all, 6);
			}
		}
	}
	void TextureLoader::loadTexture(const std::string& fileName, std::istream& stream, ResourceFactory* factory) {
		std::string keyName = pgeutil::substringBeforeLast(fileName, '.');
		ResourceKey key(keyName);

		if (map.contains(key)) {}
		else {
			const TextureParameters& params = flags.contains(keyName) ? flags[keyName] : (flags.contains("*") ? flags["*"] : TextureParameters());
			int width, height, numChannels;
			void* data = (void*)readTextureData(stream, &width, &height, &numChannels, params.flip, params.numChannels);
			const TextureFormat& format = stbiFormatFromChannels(numChannels);
			Texture2D* texture = factory->createTexture2D(key, width, height, format, data, params);
			map[key] = texture;
			stbi_image_free(data);
		}
	}

	TextureLoader TextureLoader::INSTANCE = TextureLoader();
}