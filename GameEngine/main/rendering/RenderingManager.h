#pragma once

#include <glm/glm.hpp>

#include "../objects/Deletable.h"
#include "../resources/shaders/parameters/InputTopology.h"

namespace pge {

	class Shader;
	class Mesh;

	class RenderingManager : public Deletable {
	public:

		virtual void bindShader(Shader* shader) = 0;
		virtual void bindVertices(Mesh* mesh) = 0;
		virtual void bindIndices(Mesh* mesh) = 0;

		virtual void draw(int count, InputTopology& drawMode, int firstVertex = 0) = 0;
		virtual void drawIndexed(int count, const InputTopology& drawMode, int firstIndex = 0) = 0;



		virtual void updateGui(glm::mat4& mat, float aspectRatio) = 0;
	};
}
