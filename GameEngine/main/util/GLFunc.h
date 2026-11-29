#pragma once

#include <stdlib.h>
#include <functional>
#include <optional>

#include <glad/glad.h>
#include <glm/glm.hpp>


void setBool(GLenum pname, bool value);

float* getFloats(GLenum pname, int size);
double* getDoubles(GLenum pname, int size);
int* getInts(GLenum pname, int size);
bool* getBools(GLenum pname, int size);

float getFloat(GLenum pname);
double getDouble(GLenum pname);
int getInt(GLenum pname);
bool getBool(GLenum pname);

// Templated functions must be defined in header file because
// https://stackoverflow.com/questions/456713/why-do-i-get-unresolved-external-symbol-errors-when-using-templates
template <typename E>
E* getArray(GLenum pname, int size, std::function<void(GLenum, E*)> func) {
    E* arr = (E*)malloc(size * sizeof(E));
    func(pname, arr);
    return arr;
}

bool isLoaded();

int activeTexture();
void activeTexture(int value);
bool blend();
void blend(bool value);
int blendFuncSrcRGB();
int blendFuncSrcA();
int blendFuncDstRGB();
int blendFuncDstA();
glm::ivec4 blendFuncSeparate();
void blendFuncSeparate(glm::ivec4& value);
glm::ivec2 blendFunc();
void blendFunc(glm::ivec2& value);
glm::vec4 blendColour();
void blendColour(glm::vec4& value);
glm::vec4 getClearColour();
void clearColour(glm::vec4& value);
bool cullface();
void cullface(bool value);
int cullFaceMode();
void cullFaceMode(int value);
bool depthTest();
void depthTest(bool value);
double depthClear();
void depthClear(double value);
int depthFunc();
void depthFunc(int value);
glm::dvec2 depthRange();
void depthRange(glm::dvec2& value);
bool dither();
void dither(bool value);
bool doubleBuffer();
bool smoothLine();
void smoothLine(bool value);
float lineWidth();
void lineWidth(float value);
bool multiSample();
void multiSample(bool value);
float pointSize();
void pointSize(float value);
int sampleBuffers();

// Stencil Buffer
int stencilClear();
void stencilClear(int value);
int stencilFunc();
int stencilRef();
int stencilMask();
int stencilWriteMask();
void stencilWriteMask(int value);
glm::ivec3 stencilFRM();
void stencilFRM(glm::ivec3& value);
int stencilOpFail();
int stencilOpPassFail();
int stencilOpPass();
glm::ivec3 stencilOp();
void stencilOp(glm::ivec3& value);
bool stencilTest();
void stencilTest(bool value);
void* stencilBuffer();

bool stereo();
int majorVersion();
int minorVersion();
glm::ivec2 version();
glm::ivec4 viewport();
void viewport(glm::ivec4& value);
glm::ivec2 viewportO();
void viewportO(glm::ivec2& value);

glm::ivec2 maxViewPort();

template <typename H>
glm::ivec2 getVec2i(H* handle, std::function<void(H*, int*, int*)> func) {
    glm::ivec2 pos(0.f, 0.f);
    func(handle, &(pos.x), &(pos.y));
    return pos;
}

template <typename H>
glm::dvec2 getVec2d(H* handle, std::function<void(H*, double*, double*)> func) {
    glm::dvec2 pos(0., 0.);
    func(handle, &(pos.x), &(pos.y));
    return pos;
}

template <typename H>
glm::vec2 getVec2(H* handle, std::function<void(H*, float*, float*)> func) {
    glm::vec2 v(0, 0);
    func(handle, &(v.x), &(v.y));
    return v;
}

template <int S, typename N>
glm::vec<S, N, glm::defaultp> getVec(GLenum pname, std::function<void(GLenum, N*)> func) {

    N* a = getArray(pname, S, func);

    auto v = glm::vec<S, N, glm::defaultp>(*a, a[1], a[2], a[3]);
    free(a);
    return v;
}

template <class N>
glm::vec<2, N, glm::defaultp> getVec2(GLenum pname, std::function<void(GLenum, N*)> func, int offset = 0) {
    N* a = getArray(pname, 2 + offset, func);
    auto v = glm::vec<2, N, glm::defaultp>(*a, a[1]);
    free(a);
    return v;
}
template <class N>
glm::vec<3, N, glm::defaultp> getVec3(GLenum pname, std::function<void(GLenum, N*)> func, int offset = 0) {
    N* a = getArray(pname, 3 + offset, func);
    auto v = glm::vec<3, N, glm::defaultp>(*a, a[1], a[2]);
    free(a);
    return v;
}
template <class N>
glm::vec<4, N, glm::defaultp> getVec4(GLenum pname, std::function<void(GLenum, N*)> func, int offset = 0) {
    N* a = getArray(pname, 4, func);
    auto v = glm::vec<4, N, glm::defaultp>(*a, a[1], a[2], a[3]);
    free(a);
    return v;
}
template <typename N>
std::function<void(GLenum, N*)> getFunc() {
    if (std::is_same<N, int>::value) {
        return glGetIntegerv;
    }
    if (std::is_same<N, float>::value) {
        return glGetFloatv;
    }
    if (std::is_same<N, double>::value) {
        return glGetDoublev;
    }
}

unsigned int* generatePointers(int size, std::function<void(int, unsigned int*)> func);

static bool versionAtLeast(int major, int minor) {
    int majVersion = majorVersion();
    return majVersion > major || (majVersion == major && minorVersion() >= minor);
}

