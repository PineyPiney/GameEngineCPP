#pragma once

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include "glm_maths.h"

std::ostream& operator<<(std::ostream& str, const glm::vec2& vec) {
    str << "vec2(" << vec.x << ", " << vec.y  << ')';
    return str;
}
std::ostream& operator<<(std::ostream& str, const glm::vec3& vec) {
    str << "vec3(" << vec.x << ", " << vec.y << ", " << vec.z << ')';
    return str;
}

float angleOf(const glm::vec2& vec) {
    return vec.y == 0.0f ? (float)((vec.x > 0) ? M_PI_2 : M_PI_2 * 3)
        : wrap(atan2(vec.y, vec.x) + ((vec.y < 0) ? (float)M_PI : 0.0f), .0f, (float)M_PI * 2.0f);
}

float angleBetween(const glm::vec2& vec, const glm::vec2& other){
    return wrap(angleOf(vec) - angleOf(other), -(float)M_PI, (float)M_PI);
}

glm::vec2 normal(const glm::vec2& vec) {
    return glm::vec2(vec.y, -vec.x);
}

float length(const glm::ivec2& vec) {
    return sqrt((float)(vec.x * vec.x) + (vec.y * vec.y));
}
float length(const glm::ivec3& vec) {
    return sqrt((float)(vec.x * vec.x) + (vec.y * vec.y) + (vec.z * vec.z));
}

glm::vec2 coerceIn(const glm::vec2& vec, const glm::vec2& low, const glm::vec2& high) {
    return glm::vec2(fminf(fmaxf(vec.x, low.x), high.x), fminf(fmaxf(vec.y, low.y), high.y));
}

glm::vec2 coerceIn(const glm::vec2& vec, const glm::vec2& mag) {
    return coerceIn(vec, -mag, mag);
}

    /**
     * Coerce the xyz values of [this] between the xyz values of [low] and [high]
     *
     * @param low The minimum xyz values
     * @param high The maximum xyz values
     */
glm::vec3 coerceIn(const glm::vec3& vec, const glm::vec3& low, const glm::vec3& high) {
    return glm::vec3(fminf(fmaxf(vec.x, low.x), high.x), fminf(fmaxf(vec.y, low.y), high.y), fminf(fmaxf(vec.z, low.z), high.z));
}
/**
    * Check if [this] is within a box of dimensions [size] starting at [origin]
    */
bool isWithin(const glm::vec2& vec, const glm::vec2& origin, const glm::vec2& size) {
    return isWithin(vec.x, origin.x, size.x) &&
        isWithin(vec.y, origin.y, size.y);
}

glm::vec2 projectOn(const glm::vec2& vec, const glm::vec2& other) {
    return other * glm::dot(vec, other) / glm::dot(other, other);
}

glm::vec3 projectOn(const glm::vec3& vec, const glm::vec3& other) {
    return other * glm::dot(vec, other) / glm::dot(other, other);
}

glm::vec3 getTranslation(const glm::mat4& mat) {
    return glm::vec3(mat[3]);
}
glm::mat4 setTranslation(const glm::mat4& mat, const glm::vec3& translation){
    glm::mat4 res = glm::mat4(mat);
    res[3] = glm::vec4(translation, 1.0f);
    return res;
}

glm::quat getRotation(const glm::mat4& mat) {
    return glm::quat_cast(rotationComponent(mat));
}
glm::mat4 setRotation(const glm::mat4& mat, const glm::quat& rotation) {
    glm::mat4 res = glm::mat4(mat);
    auto rMat = glm::mat3_cast(rotation);
    glm::vec3 scale = getScale(mat);
    res[0] = glm::vec4(rMat[0] * scale.x, res[0][3]);
    res[1] = glm::vec4(rMat[1] * scale.y, res[1][3]);
    res[2] = glm::vec4(rMat[2] * scale.z, res[2][3]);
    return res;
}

glm::vec3 getScale(const glm::mat4& mat){
    return glm::vec3(glm::vec3(mat[0]).length(), glm::vec3(mat[1]).length(), glm::vec3(mat[2]).length());
}
glm::mat4 setScale(const glm::mat4& mat, const glm::vec3& scale) {
    glm::mat4 res = glm::mat4(mat);
    glm::vec3 currentScale = getScale(mat);
    auto multiplier = scale / currentScale;

    res[0] *= multiplier.x;
    res[1] *= multiplier.y;
    res[2] *= multiplier.z;
    return res;
}

glm::mat4 rotationComponent(const glm::mat4& mat) {
    auto scale = getScale(mat);
    return glm::mat4(
        mat[0] / scale.x,
        mat[1] / scale.y,
        mat[2] / scale.z,
        glm::vec4(0.0f, 0.0f, 0.0f, 1.0f)
    );
}



