#pragma once

#include "GLFWCursor.h"

pge::GLFWCursor::GLFWCursor(GLFWcursor* handle) : Cursor((void*)handle) {

}

pge::GLFWCursor::GLFWCursor(std::ifstream& texture, int pointX, int pointY) : GLFWCursor(createCursor(&texture, pointX, pointY)) {}

void pge::GLFWCursor::del() {
    glfwDestroyCursor((GLFWcursor*)handle);
}

GLFWcursor* pge::GLFWCursor::createCursor(std::ifstream* texture, int pointX, int pointY) {
    //// Load bytes from texture file
    //auto [bytes, size] = ResourcesLoader::resourceToBytes(*texture);
    //auto [data, info] = TextureLoader::loadImageFromMemory((unsigned char*) bytes, size);
    //
    ////auto pixels = data ? .toByteArray() ? .toList() ? .chunked(info.z) ? : return 0L;
    ////auto flipped = pixels.chunked(info.x).reversed().flatten();
    ////auto rgba = flipped.flatMap{ p->List(4) { p.getOrElse(it) { -1 } } };
    //
    //// The data must be in RGBA 32-bit format
    //unsigned char* rgba = (unsigned char*)malloc(static_cast<size_t>(info.x * info.y * 4));
    //for (int r = 0; r < info.y; r++) {
    //    unsigned int rio = r * info.x * info.z;
    //    unsigned int rin = (r + 1) * info.x * 4;
    //    for (int c = 0; c < info.x; c++) {
    //        unsigned int io = rio + (c * info.z);
    //        unsigned int in = rin - ((c + 1) * 4);
    //        for (int i = 0; i < 4; i++) {
    //            rgba[in + i] = (i < info.z) ? ((char*)data)[io + i] : -1;
    //        }
    //    }
    //}

    GLFWimage image{ 32, 32, NULL }; // { info.x, info.y, rgba };
    return glfwCreateCursor(&image, pointX, pointY);
}
