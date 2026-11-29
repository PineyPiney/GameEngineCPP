#pragma once

#include <fstream>

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "../Cursor.h"

namespace pge {
	class GLFWCursor : public Cursor {
	public:
		GLFWCursor(GLFWcursor* handle);

        GLFWCursor(std::ifstream& texture, int pointX, int pointY);

        void del() override;

        static GLFWcursor* createCursor(std::ifstream* texture, int pointX, int pointY);
	};
}


