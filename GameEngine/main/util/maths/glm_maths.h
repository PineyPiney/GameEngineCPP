#pragma once

#include <ostream>

#include "maths.h"

std::ostream& operator<<(std::ostream& str, const glm::vec2& vec);
std::ostream& operator<<(std::ostream& str, const glm::vec3& vec);

/**
 * Angle of Vec2, in radians, going clockwise starting at (0, 1)
 */
float angleOf(const glm::vec2& vec);

float angleBetween(const glm::vec2& vec, const glm::vec2& other);

/**
 * Function to return the normal of the Vector
 */
glm::vec2 normal(const glm::vec2& vec);

float length(const glm::ivec2& vec);
float length(const glm::ivec3& vec);

/**
 * Coerce the x and y values of [this] between the x and y values of [low] and [high]
 *
 * @param low The minimum x and y values
 * @param high The maximum x and y values
 */
glm::vec2 coerceIn(const glm::vec2& vec, const glm::vec2& low, const glm::vec2& high);

/**
 * coerce [this] between -[mag] and [mag]
 */
glm::vec2 coerceIn(const glm::vec2& vec, const glm::vec2& mag);
/**
 * Coerce the xyz values of [this] between the xyz values of [low] and [high]
 *
 * @param low The minimum xyz values
 * @param high The maximum xyz values
 */
glm::vec3 coerceIn(const glm::vec3& vec, const glm::vec3& low, const glm::vec3& high);
/**
 * Check if [this] is within a box of dimensions [size] starting at [origin]
 */
bool isWithin(const glm::vec2& vec, const glm::vec2& origin, const glm::vec2& size);

glm::vec2 projectOn(const glm::vec2& vec, const glm::vec2& other);
glm::vec3 projectOn(const glm::vec3& vec, const glm::vec3& other);

glm::vec3 getTranslation(const glm::mat4& mat);
glm::mat4 setTranslation(const glm::mat4& mat, const glm::vec3& translation);

glm::quat getRotation(const glm::mat4& mat);
glm::mat4 setRotation(const glm::mat4& mat, const glm::quat& rotation);

glm::vec3 getScale(const glm::mat4& mat);
glm::mat4 setScale(const glm::mat4& mat, const glm::vec3& scale);

glm::mat4 rotationComponent(const glm::mat4& mat);