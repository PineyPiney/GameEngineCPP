#pragma once

namespace pge {
	class VideoMode {
	public:
		virtual int getWidth() const = 0;
		virtual int getHeight() const = 0;
		virtual float getRefreshRate() const = 0;
	};
}