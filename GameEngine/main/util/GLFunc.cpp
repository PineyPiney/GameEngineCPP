#pragma once

#include "GLFunc.h"

void setBool(GLenum pname, bool value) {
    value ? glEnable(pname) : glDisable(pname);
}

float* getFloats(GLenum pname, int size) {
    return getArray<float>(pname, size, glGetFloatv);
}

double* getDoubles(GLenum pname, int size) {
    return getArray<double>(pname, size, glGetDoublev);
}

int* getInts(GLenum pname, int size) {
    return getArray<int>(pname, size, glGetIntegerv);
}

bool* getBools(GLenum pname, int size) {
    return (bool*)getArray<int>(pname, size, glGetIntegerv);
}

float getFloat(GLenum pname) {
    float* a = getArray<float>(pname, 1, glGetFloatv);
    float f = *a;
    free(a);
    return f;
}

double getDouble(GLenum pname) {
    double* a = getArray<double>(pname, 1, glGetDoublev);
    double f = *a;
    free(a);
    return f;
}
int getInt(GLenum pname) {
    int* a = getArray<int>(pname, 1, glGetIntegerv);
    int f = *a;
    free(a);
    return f;
}
bool getBool(GLenum pname) {
    bool* a = (bool*)getArray<int>(pname, 1, glGetIntegerv);
    bool f = *a;
    free(a);
    return f;
}

//std::function<void(GLenum, int*)> getFunc() {
//    return glGetIntegerv;
//}
//
//std::function<void(GLenum, float*)> getFunc() {
//    return glGetFloatv;
//}
//
//std::function<void(GLenum, double*)> getFunc() {
//    return glGetDoublev;
//}

bool isLoaded() {
    return true;
}

int activeTexture() {
    return getInt(GL_ACTIVE_TEXTURE);
}
void activeTexture(int value) {
    glActiveTexture(value);
}
bool blend() {
    return getBool(GL_BLEND);
}
void blend(bool value) {
    setBool(GL_BLEND, value);
}

int blendFuncSrcRGB() {
    return getInt(GL_BLEND_SRC_RGB);
}
int blendFuncDstRGB() {
    return getInt(GL_BLEND_DST_RGB);
}
int blendFuncSrcA() {
    return getInt(GL_BLEND_SRC_ALPHA);
}
int blendFuncDstA() {
    return getInt(GL_BLEND_DST_ALPHA);
}


glm::ivec4 blendFuncSeparate() {
    return glm::ivec4(blendFuncSrcRGB(), blendFuncDstRGB(), blendFuncSrcA(), blendFuncDstA());
}
void blendFuncSeparate(glm::ivec4& value) {
    glBlendFuncSeparate(value.x, value.y, value.z, value.w);
}
glm::ivec2 blendFunc() {
    return glm::ivec2(blendFuncSrcRGB(), blendFuncDstRGB());
}
void blendFunc(glm::ivec2& value) {
    glBlendFunc(value.x, value.y);
}
glm::vec4 blendColour() {
    float* a = getFloats(GL_BLEND_COLOR, 4);
    auto v = glm::vec4(*a, a[1], a[2], a[3]);
    free(a);
    return v;
}
void blendColour(glm::vec4& value) {
    glBlendColor(value.x, value.y, value.z, value.w);
}
glm::vec4 getClearColour() {
    return getVec4<float>(GL_COLOR_CLEAR_VALUE, glGetFloatv);
}
void clearColour(glm::vec4& value) {
    glClearColor(value.x, value.y, value.z, value.w);
}
bool cullface() {
    return getBool(GL_CULL_FACE);
}
void cullface(bool value) {
    setBool(GL_CULL_FACE, value);
}
int cullFaceMode() {
    return getInt(GL_CULL_FACE_MODE);
}
void cullFaceMode(int value) {
    glCullFace(value);
}
bool depthTest() {
    return getBool(GL_DEPTH_TEST);
}
void depthTest(bool value) {
    setBool(GL_DEPTH_TEST, value);
}
double depthClear() {
    return getDouble(GL_DEPTH_CLEAR_VALUE);
}
void depthClear(double value) {
    glClearDepth(value);
}
int depthFunc() {
    return getInt(GL_DEPTH_FUNC);
}
void depthFunc(int value) {
    glDepthFunc(value);
}
glm::dvec2 depthRange() {
    return getVec2<double>(GL_DEPTH_RANGE, glGetDoublev);
}
void depthRange(glm::dvec2& value) {
    glDepthRange(value.x, value.y);
}
bool dither() {
    return getBool(GL_DITHER);
}
void dither(bool value) {
    setBool(GL_DITHER, value);
}
bool doubleBuffer() {
    return getBool(GL_DOUBLEBUFFER);
}
bool smoothLine() {
    return getBool(GL_LINE_SMOOTH);
}
void smoothLine(bool value) {
    setBool(GL_LINE_SMOOTH, value);
}
float lineWidth() {
    return getBool(GL_DEPTH_TEST);
}
void lineWidth(float value) {
    glLineWidth(value);
}
bool multiSample() {
    return getBool(GL_MULTISAMPLE);
}
void multiSample(bool value) {
    setBool(GL_MULTISAMPLE, value);
}
float pointSize() {
    return getFloat(GL_POINT_SIZE);
}
void pointSize(float value) {
    glPointSize(value);
}
int sampleBuffers() {
    return getInt(GL_SAMPLE_BUFFERS);
}


// Stencil Buffer
int stencilClear() {
    return getInt(GL_STENCIL_CLEAR_VALUE);
}
void stencilClear(int value) {
    glClearStencil(value);
}
int stencilFunc() {
    return getInt(GL_STENCIL_FUNC);
}
int stencilRef() {
    return getInt(GL_STENCIL_REF);
}
int stencilMask() {
    return getInt(GL_STENCIL_VALUE_MASK);
}
int stencilWriteMask() {
    return getInt(GL_STENCIL_WRITEMASK);
}
void stencilWriteMask(int value) {
    glStencilMask(value);
}
glm::ivec3 stencilFRM() {
    return glm::ivec3(stencilFunc(), stencilRef(), stencilMask());
}
void stencilFRM(glm::ivec3& value) {
    glStencilFunc(value.x, value.y, value.z);
}
int stencilOpFail() {
    return getInt(GL_STENCIL_FAIL);
}
int stencilOpPassFail() {
    return getInt(GL_STENCIL_PASS_DEPTH_FAIL);
}
int stencilOpPass() {
    return getInt(GL_STENCIL_PASS_DEPTH_PASS);
}
glm::ivec3 stencilOp() {
    return getVec3<int>(GL_DEPTH_RANGE, glGetIntegerv);
}
void stencilOp(glm::ivec3& value) {
    glStencilOp(value.x, value.y, value.z);
}
bool stencilTest() {
    return getBool(GL_STENCIL_TEST);

}
void stencilTest(bool value) {
    setBool(GL_STENCIL_TEST, value);
}
void* stencilBuffer() {
    auto v = viewport();
    int size = v.z * v.w;
    void* pixels = malloc(size);
    glReadPixels(v.x, v.y, v.z, v.w, GL_STENCIL_INDEX, GL_UNSIGNED_BYTE, pixels);
    return pixels;
}

bool stereo() {
    return getBool(GL_STEREO);
}

int majorVersion() { return getInt(GL_MAJOR_VERSION); }
int minorVersion() { return getInt(GL_MINOR_VERSION); }
glm::ivec2 version() {
    return glm::ivec2(getInt(GL_MAJOR_VERSION), getInt(GL_MINOR_VERSION));
}
glm::ivec4 viewport() {
    return getVec4<int>(GL_VIEWPORT, glGetIntegerv);
}
void viewport(glm::ivec4& value) {
    glViewport(value.x, value.y, value.z, value.w);
}
glm::ivec2 viewportO() {
    return getVec2<int>(GL_VIEWPORT, glGetIntegerv, 2);
}
void viewportO(glm::ivec2& value) {
    glViewport(0, 0, value.x, value.y);
}

glm::ivec2 maxViewPort() {
    return getVec2<int>(GL_MAX_VIEWPORT_DIMS, glGetIntegerv);
}

unsigned int* generatePointers(int size, std::function<void(int, unsigned int*)> func) {
    unsigned int* p = (unsigned int*)malloc(size * sizeof(unsigned int));
    func(size, p);
    return p;
}