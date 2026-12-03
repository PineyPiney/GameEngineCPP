#pragma once

#include "CameraI.h"

namespace pge {

	class Camera : public CameraI {
	public:

		Camera(float aspectRatio, const glm::vec3& pos = glm::vec3(0, 0, 5), const glm::vec3& up = glm::vec3(0, 1, 0)) {
			this->aspectRatio = aspectRatio;
			cameraPos = pos;
			cameraUp = up;
		}

		virtual void init() override {
			updateCameraRight();
		}

		void setPos(glm::vec3& pos) {
			cameraPos = coerceIn(pos, cameraMinPos, cameraMaxPos);
		}

		void translate(glm::vec3& vec) {
			glm::vec3 newPos = cameraPos + vec;
			cameraPos = coerceIn(newPos, cameraMinPos, cameraMaxPos);
		}

		void translate(glm::vec2& vec) {
			glm::vec3 newPos = cameraPos + glm::vec3(vec, 0);
			cameraPos = coerceIn(newPos, cameraMinPos, cameraMaxPos);
		}

		virtual glm::mat4 getView() const override {
			return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
		}

		virtual void del() override {}
	};
}