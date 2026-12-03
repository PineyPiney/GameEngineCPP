#pragma once

#include "../../objects/Initialisable.h"
#include "../../util/raycasting/Ray.h"
#include "../../window/Window.h"
#include "../../util/maths/glm_maths.h"

namespace pge {
	
	class CameraI : public Initialisable {
	protected:

		float aspectRatio;

	public:

		glm::vec3 cameraPos;
		glm::vec3 cameraMinPos = glm::vec3(-FLT_MAX);
		glm::vec3 cameraMaxPos = glm::vec3(FLT_MAX);

		glm::vec3 cameraUp;
		glm::vec3 cameraFront = glm::vec3(0, 0, -1);
		glm::vec3 cameraRight;

		glm::vec2 range = glm::vec2(1000.0f, 0.1f);


		glm::vec3& getCameraPos() { return cameraPos; }


		void setPos(const glm::vec3& pos) { cameraPos = coerceIn(pos, cameraMinPos, cameraMaxPos); }
		void translate(glm::vec3& vec) { setPos(cameraPos + vec); }
		void translate(glm::vec2& vec) { setPos(glm::vec3(cameraPos.x + vec.x, cameraPos.y + vec.y, cameraPos.z)); }


		virtual glm::mat4 getView() const = 0;
		virtual glm::mat4 getProjection() const = 0;
		virtual glm::vec2 getSpan() const = 0;
		virtual Ray getRay(glm::vec2* point = NULL) const = 0;

		virtual void updateAspectRatio(float aspectRatio) { this->aspectRatio = aspectRatio; }

		glm::vec3 screenToWorld(const glm::vec2& screenPos) const {
			glm::mat4 pv = getProjection() * getView();
			glm::mat4 invPv = glm::inverse(pv);
			glm::vec4 pos = glm::vec4(screenPos * pv[3][3], pv[3][2], pv[3][3]);
			glm::vec4 worldPos = invPv * pos;
			return glm::vec3(worldPos);
		}

		glm::vec2 worldToScreen(const glm::vec3& worldPos) const {
			glm::mat4 pv = getProjection() * getView();
			glm::vec4 pos = pv * glm::vec4(worldPos, 1.0f);
			return glm::vec2(pos) / pos.w;
		}

		void updateCameraRight(){
			auto cross = glm::cross(cameraFront, cameraUp);
			cameraRight = glm::normalize(cross);
		}
	};
}