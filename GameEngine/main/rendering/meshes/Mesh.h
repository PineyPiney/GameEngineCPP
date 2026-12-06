#pragma once

#include <vector>
#include <algorithm>

#include <glm/glm.hpp>

#include "VertexBuffer.h"

#include "../../objects/Deletable.h"
#include "../../resources/shaders/RenderShader.h"

namespace pge {

	class ResourceFactory;
	class RenderingManager;

	class Mesh : public Deletable {

	protected:
		std::vector<VertexBuffer*> buffers;

	public:

		Mesh() {}

		virtual void bind(RenderingManager* api) const = 0;

		virtual void draw(RenderingManager* api, const RenderShader* shader) const = 0;

		virtual void bindAndDraw(RenderingManager* api, const RenderShader* shader) {
			bind(api);
			draw(api, shader);
		}

		virtual int getCount() const = 0;

		bool hasAttribute(const VertexAttribute* attrib) {
			return std::any_of(buffers.begin(), buffers.end(), [attrib](const VertexBuffer* buffer) { return buffer->hasAttribute(attrib); });
		}

		void* getAttribute(const VertexAttribute* attrib, int* size) {
			auto buffer = std::find_if(buffers.begin(), buffers.end(), [attrib](const VertexBuffer* buffer) { return buffer->hasAttribute(attrib); });
			if (buffer == buffers.end()) {
				*size = 0;
				return NULL;
			}
			return (*buffer)->getAttribute(attrib, size);
		}

		template<typename V>
		std::vector<V> getAttributeVector(const VertexAttribute& attrib) {
			if (buffers.empty()) return std::vector<V>{};
			auto buffer = std::find_if(buffers.begin(), buffers.end(), [&attrib](const VertexBuffer* buffer) { return buffer->hasAttribute(&attrib); });
			if (buffer == buffers.end()) {
				return std::vector<V>{};
			}
			return (*buffer)->getAttributeVector<V>(&attrib);

		}

		static Mesh* textureQuad(ResourceFactory* factory, const std::string& name, const glm::vec2& bl, const glm::vec2& tr, const glm::vec2& tbl, const glm::vec2& ttr);
		static Mesh* textureCube(ResourceFactory* factory, const std::string& name, const glm::vec3& blf, const glm::vec3& trb, const glm::vec2& tbl, const glm::vec2& ttr);

		inline static Mesh* cornerQuadMesh = NULL;
		inline static Mesh* centerQuadMesh = NULL;
		inline static Mesh* screenQuadMesh = NULL;
		inline static Mesh* cornerCubeMesh = NULL;
		inline static Mesh* centerCubeMesh = NULL;

		static void initDefaultMeshes(ResourceFactory* factory);
	};
}
