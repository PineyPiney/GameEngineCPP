#pragma once

namespace pge {
	class GraphicsEnum {
	protected:
		virtual int getOpengl() const = 0;
		virtual int getVulkan() const = 0;
	};
}
