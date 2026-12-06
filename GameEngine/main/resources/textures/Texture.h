#pragma once

#include <string>

#include "TextureFormat.h"
#include "../../objects/Deletable.h"
#include "../../util/ResourceKey.h"

namespace pge {
	class Texture : public Deletable {
	public:
		virtual const ResourceKey& getId() const = 0;

		virtual int getWidth() const = 0;
		virtual int getHeight() const = 0;
		virtual int getDepth() const = 0;

		virtual const TextureFormat& getFormat() const = 0;
		int getNumChannels() const {
			// TODO("TextureLoader::formatToChannels")
			return getFormat().pixelType.bytes;
		}
		int getBytes() const {
			return getWidth() * getHeight() * getDepth() * getFormat().pixelSize;
		}

		virtual void* getData(const TextureFormat& format) const = 0;
		void* getData() const { return getData(getFormat()); }

		virtual void clear() = 0;
		virtual void setSamples(int samples, bool fixedSample = true) = 0;
		
	};
}