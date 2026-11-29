#pragma once

#include "maths.h"

glm::mat4 getI() { return glm::mat4(1); }

glm::dvec3 eulerToVector(double yaw, double pitch, glm::dvec3* res) {
    glm::dvec3 ret = res ? *res : glm::dvec3();
    ret.x = cos(yaw) * cos(pitch);
    ret.y = sin(pitch);
    ret.z = sin(yaw) * cos(pitch);
    glm::normalize(ret);
    return ret;
}

std::pair<float, float> vectorToEuler(glm::vec3& vec) {
    float p = asin(vec.y);
    float y = asin(vec.z / cos(p));
    return std::pair(p, y);
}

double round(double d, int places) {
    double mult = pow(10.0, (double)places);
    return round(mult * d) / mult;
}

bool isWithin(float f, float min, float size) {
    return min < f && f < min + size;
}
bool isBetween(float f, float min, float max) {
    return min < f&& f < max;
}

double lerp(double d, double next, double delta) {
    return d + ((next - d) * delta);
}

float serp(float f) {
    return 0.5f + 0.5f * sin((f - 0.5f) * (float) M_PI);
}
float eerp(float f, int exponent) {
    if (f < 0.5f) {
        return 0.5f * (float)pow(f, exponent) * (float)pow(2.0f, exponent);
    }
    else {
        return 1.0f - 0.5f * ((float)pow(1.0f - f, exponent) * (float)pow(2.0, exponent));
    }
}
float querp(float f) { return eerp(f, 2); }
float cerp(float f) { return eerp(f, 3); }

float lerp(float f, float next, float delta) {
    return f + ((next - f) * delta);
}

float serp(float f, float next, float delta) { return lerp(f, next, serp(delta)); }
float eerp(float f, float next, float delta, int exponent) { return lerp(f, next, eerp(delta, exponent)); }
float querp(float f, float next, float delta) { return lerp(f, next, querp(delta)); }
float cerp(float f, float next, float delta) { return lerp(f, next, cerp(delta)); }

double wrap(double d, double min, double max){
    double range = abs(max - min);
    double rem = std::fmod((d - min), range);
    if (rem < 0) rem += range;
    return min + rem;
}

float wrap(float d, float min, float max) {
    float range = abs(max - min);
    float rem = std::fmodf((d - min), range);
    if (rem < 0) rem += range;
    return min + rem;
}