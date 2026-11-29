#pragma once

#include "Window.h"

void pge::Window::setCursorPos(const glm::dvec2& value) {
	setCursorPos(value.x, value.y);
}

pge::CursorPosition pge::Window::getCursorPosition() const {
	auto pos = getCursorPos();
	auto w = getWidth();

	float ssx = pos.x * 2 / getWidth() - 1;
	float ssy = 1 - pos.y * 2 / getHeight();
	int pxx = pos.x;
	int pxy = getHeight() - pos.y;
	
	return CursorPosition(ssx * getAspectRatio(), ssy, ssx, ssy, pxx, pxy);
}

void pge::Window::center() {
	auto videoMode = getVidMode();
	setPos((videoMode->getWidth() - getWidth()) / 2, (videoMode->getHeight() - getHeight()) / 2);
	delete videoMode;
}

void pge::Window::moveToMonitor(Monitor& monitor) {
	setPos(monitor.getPos());
}

void pge::Window::setFullscreen(bool fullscreen) {
	setFullscreen(fullscreen, getPrimaryMonitor());
}