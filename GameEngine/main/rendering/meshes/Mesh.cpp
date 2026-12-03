#pragma once

#include "Mesh.h"
#include "../../resources/ResourceFactory.h"
#include "../../util/DeletionQueue.h"

namespace pge {
	Mesh* Mesh::textureQuad(ResourceFactory* factory, const std::string& name, const glm::vec2& bl, const glm::vec2& tr, const glm::vec2& tbl = glm::vec2(0.0f), const glm::vec2& ttr = glm::vec2(1.0f)) {

		float positions[] = {
			bl.x, bl.y,
			tr.x, bl.y,
			tr.x, tr.y,
			bl.x, tr.y,
		};

		float uvs[8] = {
			tbl.x, tbl.y,
			ttr.x, tbl.y,
			ttr.x, ttr.y,
			tbl.x, ttr.y,
		};

		std::vector<VertexBufferData> data = {
			VertexBufferData { positions, 32, { { &VertexAttribute::POSITION2D, 0} } },
			VertexBufferData { uvs, 32, { { &VertexAttribute::TEX_COORD, 0} } },
		};

		static int quadIndices[6] = { 0, 1, 2, 0, 2, 3 };

		Mesh* mesh = factory->createIndexedMesh(name, data, quadIndices, 6);

		//std::vector<glm::vec2> posVec = mesh->getAttributeVector<glm::vec2>(VertexAttribute::POSITION2D);
		//std::vector<glm::vec2> texVec = mesh->getAttributeVector<glm::vec2>(VertexAttribute::TEX_COORD);

		return mesh;
	}

	Mesh* Mesh::textureCube(ResourceFactory* factory, const std::string& name, const glm::vec3& blf, const glm::vec3& trb, const glm::vec2& tbl = glm::vec2(0.0f), const glm::vec2& ttr = glm::vec2(1.0f)) {
		float positions[108] = {
			// Back
			trb.x, blf.y, blf.z,
			blf.x, blf.y, blf.z,
			blf.x, trb.y, blf.z,
			blf.x, trb.y, blf.z,
			trb.x, trb.y, blf.z,
			trb.x, blf.y, blf.z,

			// Front
			blf.x, blf.y, trb.z,
			trb.x, blf.y, trb.z,
			trb.x, trb.y, trb.z,
			trb.x, trb.y, trb.z,
			blf.x, trb.y, trb.z,
			blf.x, blf.y, trb.z,

			// Left
			blf.x, blf.y, blf.z,
			blf.x, blf.y, trb.z,
			blf.x, trb.y, trb.z,
			blf.x, trb.y, trb.z,
			blf.x, trb.y, blf.z,
			blf.x, blf.y, blf.z,

			// Right
			trb.x, blf.y, trb.z,
			trb.x, blf.y, blf.z,
			trb.x, trb.y, blf.z,
			trb.x, trb.y, blf.z,
			trb.x, trb.y, trb.z,
			trb.x, blf.y, trb.z,

			// Bottom
			blf.x, blf.y, blf.z,
			trb.x, blf.y, blf.z,
			trb.x, blf.y, trb.z,
			trb.x, blf.y, trb.z,
			blf.x, blf.y, trb.z,
			blf.x, blf.y, blf.z,

			// Top
			blf.x, trb.y, blf.z,
			blf.x, trb.y, trb.z,
			trb.x, trb.y, trb.z,
			trb.x, trb.y, trb.z,
			trb.x, trb.y, blf.z,
			blf.x, trb.y, blf.z,
		};
		float normalTex[180] = {
			// normals		 // texture co-ords
			0.0, 0.0, -1.0, ttr.x, tbl.y,
			0.0, 0.0, -1.0, ttr.x, ttr.y,
			0.0, 0.0, -1.0, tbl.x, ttr.y,
			0.0, 0.0, -1.0, tbl.x, ttr.y,
			0.0, 0.0, -1.0, tbl.x, tbl.y,
			0.0, 0.0, -1.0, ttr.x, tbl.y,

			0.0, 0.0, 1.0, tbl.x, tbl.y,
			0.0, 0.0, 1.0, tbl.x, ttr.y,
			0.0, 0.0, 1.0, ttr.x, ttr.y,
			0.0, 0.0, 1.0, ttr.x, ttr.y,
			0.0, 0.0, 1.0, ttr.x, tbl.y,
			0.0, 0.0, 1.0, tbl.x, tbl.y,

			-1.0, 0.0, 0.0, tbl.x, tbl.y,
			-1.0, 0.0, 0.0, tbl.x, ttr.y,
			-1.0, 0.0, 0.0, ttr.x, ttr.y,
			-1.0, 0.0, 0.0, ttr.x, ttr.y,
			-1.0, 0.0, 0.0, ttr.x, tbl.y,
			-1.0, 0.0, 0.0, tbl.x, tbl.y,

			1.0, 0.0, 0.0, tbl.x, tbl.y,
			1.0, 0.0, 0.0, tbl.x, ttr.y,
			1.0, 0.0, 0.0, ttr.x, ttr.y,
			1.0, 0.0, 0.0, ttr.x, ttr.y,
			1.0, 0.0, 0.0, ttr.x, tbl.y,
			1.0, 0.0, 0.0, tbl.x, tbl.y,

			0.0, -1.0, 0.0, tbl.x, tbl.y,
			0.0, -1.0, 0.0, tbl.x, ttr.y,
			0.0, -1.0, 0.0, ttr.x, ttr.y,
			0.0, -1.0, 0.0, ttr.x, ttr.y,
			0.0, -1.0, 0.0, ttr.x, tbl.y,
			0.0, -1.0, 0.0, tbl.x, tbl.y,

			0.0, 1.0, 0.0, tbl.x, tbl.y,
			0.0, 1.0, 0.0, tbl.x, ttr.y,
			0.0, 1.0, 0.0, ttr.x, ttr.y,
			0.0, 1.0, 0.0, ttr.x, ttr.y,
			0.0, 1.0, 0.0, ttr.x, tbl.y,
			0.0, 1.0, 0.0, tbl.x, tbl.y,
		};


		std::vector<VertexBufferData> data = {
			VertexBufferData { positions, 432, { { &VertexAttribute::POSITION, 0} } },
			VertexBufferData { normalTex, 720, { { &VertexAttribute::NORMAL, 0}, { &VertexAttribute::TEX_COORD, 12} } },
		};

		Mesh* mesh = factory->createArrayMesh(name, data);

		std::vector<glm::vec3> posVec = mesh->getAttributeVector<glm::vec3>(VertexAttribute::POSITION);
		std::vector<glm::vec2> texVec = mesh->getAttributeVector<glm::vec2>(VertexAttribute::TEX_COORD);


		return mesh;
	}

	void Mesh::initDefaultMeshes(ResourceFactory* factory) {
		cornerQuadMesh = textureQuad(factory, "Corner Quad", glm::vec2(0.0f), glm::vec2(1.0f));
		centerQuadMesh = textureQuad(factory, "Center Quad", glm::vec2(-0.5f), glm::vec2(0.5f));
		screenQuadMesh = textureQuad(factory, "Screen Quad", glm::vec2(-1.0f), glm::vec2(1.0f));
		cornerCubeMesh = textureCube(factory, "Corner Cube", glm::vec3(0.0f), glm::vec3(1.0f));
		centerCubeMesh = textureCube(factory, "Center Cube", glm::vec3(-0.5f), glm::vec3(0.5f));

		DeletionQueue::getGlobal()->pushMalloced(cornerQuadMesh)
			.pushMalloced(centerQuadMesh)
			.pushMalloced(screenQuadMesh)
			.pushMalloced(cornerCubeMesh)
			.pushMalloced(centerCubeMesh);
	}
}