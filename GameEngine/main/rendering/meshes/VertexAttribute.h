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

		int getType() const { return format.getPixelType().getOpengl(); }
		int getBytes() const { return format.getPixelSize(); }
		int getSize() const { return getBytes() / format.getPixelType().getBytes(); }

		static VertexAttribute POSITION;
		static VertexAttribute POSITION2D;
		static VertexAttribute TEX_COORD;
		static VertexAttribute NORMAL;
	};
}