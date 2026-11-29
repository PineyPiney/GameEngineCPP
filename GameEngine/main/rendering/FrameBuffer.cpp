#pragma once

#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <glad/glad.h>
#include<stb-master/stb_image_write.h>

#include "FrameBuffer.h"
//#include "../resources/textures/TextureLoader.h"
#include "../util/GameEngineLogger.h"

pge::FrameBuffer::FrameBuffer() {

}

template <typename N>
pge::FrameBuffer::FrameBuffer(glm::vec<2, N, glm::defaultp> size) : FrameBuffer((int)size.x, (int)size.y) {}


int pge::FrameBuffer::getWidth() const {
    return parameter(GL_TEXTURE_WIDTH);
}
void pge::FrameBuffer::setWidth(int w) {
    generate(w, getHeight(), getInternalFormat());
}
int pge::FrameBuffer::getHeight() const {
    return parameter(GL_TEXTURE_HEIGHT);
}
void pge::FrameBuffer::setHeight(int h) {
    generate(getWidth(), h, getInternalFormat());
}
int pge::FrameBuffer::getInternalFormat() const {
    return parameter(GL_TEXTURE_INTERNAL_FORMAT);
}
void pge::FrameBuffer::setInternalFormat(int f) {
    generate(getWidth(), getHeight(), f);
}
int pge::FrameBuffer::getChannels() const {
    return formatToChannels(getInternalFormat());
}


void pge::FrameBuffer::setSize(int width, int height) {
    if (width > 0 && height > 0 && (width != getWidth() || height != getHeight())) {
        generate(width, height, getInternalFormat());
    }
}

void pge::FrameBuffer::setSize(const glm::ivec2& size) {
    setSize(size.x, size.y);
}

void pge::FrameBuffer::generate(int width, int height, int internalFormat) {

    if (width == -1) width = getWidth();
    if (height == -1) height = getHeight();
    if (internalFormat == -1) internalFormat = getInternalFormat();

    glBindFramebuffer(GL_FRAMEBUFFER, FBO);
    glBindTexture(GL_TEXTURE_2D, TCB);

    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, internalFormat, GL_UNSIGNED_BYTE, NULL);
    //TextureLoader::loadIndividualSettings(TCB);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, TCB, 0);


    glBindRenderbuffer(GL_RENDERBUFFER, RBO);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height); // use a single renderbuffer object for both a depth AND stencil buffer.
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, RBO); // now actually attach it
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    unsigned int status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) GameEngineLogger::error("Framebuffer could not be completed, status was " + status);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void pge::FrameBuffer::generate(const glm::ivec2& size, int internalFormat) {
    generate(size.x, size.y, internalFormat);
}

void pge::FrameBuffer::bind() const {
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);
}

void pge::FrameBuffer::draw(VertexShape& shape) {
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, TCB);
    shape.bindAndDraw();
}

int pge::FrameBuffer::savePNG(std::string file) const {
    void* d = getData();
    return stbi_write_png(file.c_str(), getWidth(), getHeight(), getChannels(), d, getChannels() * getWidth());
}

void* pge::FrameBuffer::getData(void* pixels) const {
    if (!pixels) pixels = malloc((size_t)getWidth() * getHeight() * getChannels());
    bind();
    glGetTexImage(GL_TEXTURE_2D, 0, getInternalFormat(), GL_UNSIGNED_BYTE, pixels);
    return pixels;
}

void pge::FrameBuffer::del() {
    unsigned int b[] = { FBO, TCB, RBO };
    glDeleteFramebuffers(3, b);
}

int pge::FrameBuffer::parameter(int param) const {
    bind();
    int i;
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, param, &i);
    return i;
}

void pge::FrameBuffer::unbind() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

int pge::FrameBuffer::formatToChannels(int format){
    switch (format) {
    case GL_RGB:
    case GL_BGR: return 3;
    case GL_RGBA:
    case GL_BGRA: return 4;
    case GL_RED:
    case GL_GREEN:
    case GL_BLUE:
    case GL_ALPHA: return 1;
    default: return 3;
    }
}
