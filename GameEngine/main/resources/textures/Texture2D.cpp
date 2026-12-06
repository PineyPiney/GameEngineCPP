#pragma once

#include <algorithm>


#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb-master/stb_image_write.h>

#include "Texture2D.h"

#include "../ResourceFactory.h"

#include "../../util/DeletionQueue.h"

namespace pge {

	bool Texture2D::savePNG(const std::string& fileName, const TextureFormat& format) {
		void* data = getData(format);
		stbi_flip_vertically_on_write(true);
		std::string fullName = fileName.ends_with(".png") ? fileName : (fileName + ".png");
		int ret = stbi_write_png(fullName.c_str(), getWidth(), getHeight(), format.pixelSize, data, format.pixelSize * getWidth());
		free(data);
		return ret;
	}

	static inline void* fillErrorData(int* data) {
		unsigned int black = 0xff000000;
		unsigned int magenta = 0xffff00ff;
		int* half = data + 512;
		for (int i = 0; i < 16; i++) {
			int offset = i << 5;
			std::fill(data + offset, data + offset + 16, black);
			std::fill(data + offset + 16, data + offset + 32, magenta);

			std::fill(half + offset, half + offset + 16, magenta);
			std::fill(half + offset + 16, half + offset + 32, black);
		}
		return data;
	}

	void Texture2D::initDefaultTexture(ResourceFactory* factory) {
		int data[1024];
		fillErrorData(data);
		missing = factory->createTexture2D(ResourceKey("missing"), 32, 32, TextureFormat::RGBA8, (void*) data, TextureParameters());
		DeletionQueue::getGlobal()->pushMalloced(missing);
	}
}