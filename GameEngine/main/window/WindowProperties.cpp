#include "WindowProperties.h"


pge::WindowProperties* pge::WindowProperties::addFlag(int flag) {
	flags.push_back(flag);
	return this;
}
pge::WindowProperties* pge::WindowProperties::opengl(uint8_t major, uint8_t minor, uint8_t multisamples){
	graphics = Graphics::OPENGL;
	graphicsVersionMajor = major;
	graphicsVersionMinor = minor;
	this->multisamples = multisamples;
	return this;
}
pge::WindowProperties* pge::WindowProperties::vulkan(){
	graphics = Graphics::VULKAN;
	return this;
}
pge::WindowProperties* pge::WindowProperties::visible(bool enabled){
	isVisible = enabled;
	return this;
}
pge::WindowProperties* pge::WindowProperties::decorated(bool enabled){
	isDecorated = enabled;
	return this;
}
pge::WindowProperties* pge::WindowProperties::vSync(bool enabled){
	isVSync = enabled;
	return this;
}
pge::WindowProperties* pge::WindowProperties::fullscreen(bool enabled){
	isFullscreen = enabled;
	return this;
}