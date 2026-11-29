#pragma once

#include "GLFWWindow.h"
#include "../WindowApi.h"

namespace pge {
	class GLFWManager : public WindowApi {
	private:
		GLFWManager() = default;

	public:

		void init() override;
		GLFWWindow* createWindow(const char* title, int width, int height, WindowProperties* properties) override;
		void del() override;

		GLFWManager(const GLFWManager&) = delete;
		GLFWManager& operator=(const GLFWManager&) = delete;

		static GLFWManager& getInstance();
	};
}