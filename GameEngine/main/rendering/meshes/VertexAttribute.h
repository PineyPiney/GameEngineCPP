#pragma once
#include <string>

#include "../../resources/textures/TextureFormat.h"

namespace pge {

	class Parent {
	public:
		static Parent POSITION;
		static Parent TEXTURE;
		static Parent NORMAL;
	};

	class VertexAttribute {

	public:
		std::string name;
		Parent& parent;
		const TextureFormat& format;


		VertexAttribute(const std::string& name, Parent& parent, const TextureFormat& format) : name(name), parent(parent), format(format) {}

		int getType() const { return format.pixelType.opengl; }
		int getBytes() const { return format.pixelSize; }
		int getSize() const { return format.pixelSize / format.pixelType.bytes; }

		static VertexAttribute POSITION;
		static VertexAttribute POSITION2D;
		static VertexAttribute TEX_COORD;
		static VertexAttribute NORMAL;
	};
}