#pragma once

#include <vector>

namespace pge {

	enum class Graphics :uint8_t {
		OPENGL,
		VULKAN
	};

	class WindowProperties {
	public:
		std::vector<int> flags;
		Graphics graphics = Graphics::OPENGL;
		uint8_t graphicsVersionMajor = 3;
		uint8_t graphicsVersionMinor = 3;
		uint8_t multisamples = 4;
		bool isVisible = true;
		bool isDecorated = true;
		bool isVSync = false;
		bool isFullscreen = false;

		WindowProperties* addFlag(int flag);
		WindowProperties* opengl(uint8_t major, uint8_t minor, uint8_t multisamples);
		WindowProperties* vulkan();

		WindowProperties* visible(bool enabled);
		WindowProperties* decorated(bool enabled);
		WindowProperties* vSync(bool enabled);
		WindowProperties* fullscreen(bool enabled);
	};
}
