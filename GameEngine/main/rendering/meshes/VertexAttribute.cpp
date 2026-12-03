#pragma once

#include "VertexAttribute.h"

namespace pge {
	Parent Parent::POSITION = Parent();
	Parent Parent::TEXTURE = Parent();
	Parent Parent::NORMAL = Parent();

	VertexAttribute VertexAttribute::POSITION("Position", Parent::POSITION, TextureFormat::RGB32F);
	VertexAttribute VertexAttribute::POSITION2D("Position2D", Parent::POSITION, TextureFormat::RG32F);
	VertexAttribute VertexAttribute::TEX_COORD("TexCoord", Parent::TEXTURE, TextureFormat::RG32F);
	VertexAttribute VertexAttribute::NORMAL("Normal", Parent::NORMAL, TextureFormat::RGB32F);
}