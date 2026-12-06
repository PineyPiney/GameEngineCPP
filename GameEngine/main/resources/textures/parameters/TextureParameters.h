#pragma once

#include <utility>
#include <glad/glad.h>

#include "TextureWrap.h"
#include "TextureFilter.h"

namespace pge {
	struct TextureParameters {
		unsigned int target = GL_TEXTURE_2D;
		bool flip = true	;
		int numChannels = 0;
		const TextureWrap* wrapS = &TextureWrap::CLAMP_TO_EDGE;
		const TextureWrap* wrapT = wrapS;
		const TextureWrap* wrapR = wrapS;
		const TextureFilter* minFilter = &TextureFilter::LINEAR;
		const TextureFilter* magFilter = minFilter;
		std::pair<int, int> mipMapRange = { 0, 1000 };

		TextureParameters(
			unsigned int target = GL_TEXTURE_2D,
			bool flip = true,
			int numChannels = 0,
			const TextureWrap* wrapS = &TextureWrap::CLAMP_TO_EDGE,
			const TextureWrap* wrapT = &TextureWrap::CLAMP_TO_EDGE,
			const TextureWrap* wrapR = &TextureWrap::CLAMP_TO_EDGE,
			const TextureFilter* minFilter = &TextureFilter::LINEAR,
			const TextureFilter* magFilter = &TextureFilter::LINEAR,
			std::pair<int, int> mipMapRange = { 0, 1000 }
		) :
			target(target),
			flip(flip),
			numChannels(numChannels),
			wrapS(wrapS),
			wrapT(wrapT),
			wrapR(wrapR),
			minFilter(minFilter),
			magFilter(magFilter),
			mipMapRange(mipMapRange) {}

		TextureParameters(const TextureParameters& other) : 
			target(other.target),
			flip(other.flip),
			numChannels(other.numChannels),
			wrapS(other.wrapS),
			wrapT(other.wrapT),
			wrapR(other.wrapR),
			minFilter(other.minFilter),
			magFilter(other.magFilter),
			mipMapRange(other.mipMapRange)
		{}

		TextureParameters& withWrapping(const TextureWrap& wrapping) {
			wrapS = &wrapping;
			wrapT = &wrapping;
			wrapR = &wrapping;
			return *this;
		}

		TextureParameters& withFilter(const TextureFilter& filter) {
			minFilter = &filter;
			magFilter = &filter;
			return *this;
		}

		void operator=(const TextureParameters& other) {
			target = other.target;
			flip = other.flip;
			numChannels = other.numChannels;
			wrapS = other.wrapS;
			wrapT = other.wrapT;
			wrapR = other.wrapR;
			minFilter = other.minFilter;
			magFilter = other.magFilter;
			mipMapRange = other.mipMapRange;
		}
	};
}
