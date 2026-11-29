#pragma once

#include <chrono>

#include "Timer.h"

void pge::Timer::init() {
    time = getCurrentTime();
    frameTime = getCurrentTime();
}

double pge::Timer::tick(){
    double newTime = getCurrentTime();
    delta = newTime - time;
    time = newTime;
    return delta;
}

double pge::Timer::tickFrame(){
    double newTime = getCurrentTime();
    frameDelta = newTime - frameTime;
    frameTime = newTime;
    return frameDelta;
};

double pge::Timer::time = 0.0;
double pge::Timer::delta = 0.0;
double pge::Timer::frameTime = 0.0;
double pge::Timer::frameDelta = 0.0;

double pge::Timer::getCurrentTime() {
    return (double)std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count() * 1e-9;
}
