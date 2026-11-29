#pragma once

#define _USE_MATH_DEFINES
#include <math.h>
#include <utility>

#include <glm/glm.hpp>

const double DEG2RAD = M_PI / 180;
const double RAD2DEG = 180 / M_PI;

glm::mat4 getI();
const glm::vec3 O = glm::vec3(0);
const glm::vec3 up = glm::vec3(0, 1, 0);
const glm::vec3 zNormal = glm::vec3(0, 0, -1);

const double sin30 = sin(M_PI / 6);
const double sin60 = sin(M_PI / 3);

const double tan30 = tan(M_PI / 6);
const double tan60 = tan(M_PI / 3);

glm::dvec3 eulerToVector(double yaw, double pitch, glm::dvec3* res = NULL);

std::pair<float, float> vectorToEuler(glm::vec3& vec);


/*! @brief Round the double to places decimal places
 *
 *  @param[in] d The double to round
 *  @param[in] places The number of decimal places to round to
 *
 *  @return The rounded value of the double
 */
double round(double d, int places);

/*! @brief Round the float to places decimal places
 *
 *  @param[in] d The float to round
 *  @param[in] places The number of decimal places to round to
 *
 *  @return The rounded value of the double
 */
float round(float d, int places);


/* @brief Check if [this] is larger than [min] but not by more than [size]
 *
 * @param[in] f The number to check against
 * @param[in] min The minimum value the value can be
 * @param[in] size The range the value can fall within, starting at [min]
 *
 * @return If [this] is within these criteria
 */
bool isWithin(float f, float min, float size);

/* @brief Check if f is larger than min and smaller than max
 *
 * @param[in] f The number to check against
 * @param[in] min The minimum value the value can be
 * @param[in] max The maximum value the value can be
 *
 * @return If [this] is within these criteria
 */
bool isBetween(float f, float min, float max);


// Interpolation Functions

/**
 * @brief Linearly interpolate between [this] and [next] by [delta]
 *
 * @param[in] next The return value when [delta] is 1
 * @param[in] delta The value of interpolation. When 0 [this] is returned, when 1 [next] is returned
 *
 * @return The interpolated value
 */
double lerp(double d, double next, double delta);

// Interpolate floats, assuming they are between 0 and 1
/**
 * @brief Sin interpolate between 0 and 1, using [this] as delta
 */
float serp(float f);
/**
 * @brief Exponentially interpolate between 0 and 1, using [this] as delta
 *
 * @param[in] exponent The exponent to interpolate with. A greater value will mean a steeper curve nearer 0.5
 */
float eerp(float f, int exponent);
/**
 * @brief Quadratically interpolate between 0 and 1, using [this] as delta
 */
float querp(float f);
/**
 * @brief Cubically interpolate between 0 and 1, using [this] as delta
 */
float cerp(float f);

// Simple Interpolation functions
float lerp(float f, float next, float delta);

float serp(float f, float next, float delta);
float eerp(float f, float next, float delta, int exponent);
float querp(float f, float next, float delta);
float cerp(float f, float next, float delta);

/**
 * Used to lerp between the shortest angle between the two points.
 * This stops lerping from rotating multiple times around a circle if angles have
 * added up in calculations, and also makes sure it rotates the most efficient way
 * around a circle, i.e. 120 clockwise rather than 240 anticlockwise.
 *
 * @param next The angle being lerped to from this
 * @param delta proportion of time between this and [next], ranging from 0 to 1
 *
 * @return A new float that represents the angle between this and [next]
 * given the smallest angle between them
 */
//fun Float.lerpAngle(next: Float, delta: Float): Float{
//
//    val angleLast = wrap(0f, 2 * PI.f)
//    val angleNext = next.wrap(angleLast - PI.f, angleLast + PI.f)
//
//    return angleLast.lerp(angleNext, delta)
//}
//fun Float.serpAngle(next: Float, delta: Float) = lerpAngle(next, delta.serp())
//fun Float.eerpAngle(next: Float, delta: Float, exponent: Int) = lerpAngle(next, delta.eerp(exponent))
//fun Float.querpAngle(next: Float, delta: Float) = lerpAngle(next, delta.querp())
//fun Float.cerpAngle(next: Float, delta: Float) = lerpAngle(next, delta.cerp())
//
//
//// Interpolate floats, assuming they are between 0 and 1
//fun Double.serp(): Double = 0.5 + 0.5 * sin((this - 0.5) * PI)
//fun Double.eerp(exponent: Int): Double =
//    if(this < 0.5){
//        0.5 * pow(exponent) / 0.5.pow(exponent)
//    }
//    else{
//        1 - 0.5 * ((1.0 - this).pow(exponent) / 0.5.pow(exponent))
//    }
//fun Double.querp(): Double = eerp(2)
//fun Double.cerp(): Double = eerp(3)

/**
 * Returns the position [this] would be on a circle that starts at [min] and ends at [max]
 */
double wrap(double d, double min, double max);
float wrap(float d, float min, float max);

///**
// * Returns the position [this] would be on a circle that starts at [min] and ends at [max]
// */
//fun Int.wrap(min: Int, max: Int): Int{
//    val ran = abs(max - min)
//    var rem = (this - min) % ran
//    if(rem < 0) rem += ran
//    return min + rem
//}
//
//infix fun Int.getRGBAValue(shift: Int) = ((this shr (shift * 8)) and 255).f * 0.003921569f
//
///*
// * Return the value with the smallest absolute value
// */
//fun absMinOf(a: Float, vararg other: Float): Float{
//    return (other + a).minByOrNull { abs(it) } ?: a
//}
//
//// Yes I know Strings aren't primitive types, STFU
//
///*
// * Replace all whitespaces with [replace]
// */
//fun CharSequence.replaceWhiteSpaces(replace: String = ""): String{
//    return replace(Regex("\\s+"), replace)
//}
//
//fun CharSequence.sumOf(selector: (Char) -> Float): Float{
//    var sum = 0f
//    for(char in this){
//        sum += selector(char)
//    }
//    return sum
//}
//
//fun <E> CharSequence.reduce(initial: E, operation: (acc: E, it: Char) -> E): E{
//    var accumulator = initial
//    for(char in this) {
//        accumulator = operation(accumulator, char)
//    }
//    return accumulator
//}