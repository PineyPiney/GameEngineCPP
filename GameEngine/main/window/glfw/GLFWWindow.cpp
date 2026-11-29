#pragma once

#include <functional>

#include "GLFWWindow.h"

#include "../../util/GLFunc.h"
#include "../../util/GameEngineLogger.h"
//#include "../resources/ResourcesLoader.h"


pge::GLFWWindow::GLFWWindow(const char* title, int width, int height, bool fullScreen, bool vSync, std::vector<std::function<Input* (Window*)>> inputsFuncs, std::map<int, int> hints): m_title(title) {
    this->setVSync(vSync);
    this->windowHandle = createWindow(title, width, height, fullScreen, hints);
    glfwSetWindowUserPointer(windowHandle, this);

    for (auto func : inputsFuncs) {
        inputs.addInput(func(this));
    }

    setupCallbacks();
}


void pge::GLFWWindow::init() {
    configureGL();
    configureAL();
}


pge::Inputs& pge::GLFWWindow::getInputs() {
    return inputs;
}

const char* pge::GLFWWindow::getTitle() const {
    return m_title;
}
void pge::GLFWWindow::setTitle(const char* value) {
    glfwSetWindowTitle(windowHandle, value);
    m_title = value;
}
glm::ivec2 pge::GLFWWindow::getPos() const {
    return getVec2i<GLFWwindow>(windowHandle, glfwGetWindowPos);
}
void pge::GLFWWindow::setPos(const glm::ivec2& value) {
    glfwSetWindowPos(windowHandle, value.x, value.y);
}
void pge::GLFWWindow::setPos(int x, int y) {
    glfwSetWindowPos(windowHandle, x, y);
}
glm::ivec2 pge::GLFWWindow::getSize() const {
    return getVec2i<GLFWwindow>(windowHandle, glfwGetWindowSize);
}
void pge::GLFWWindow::setSize(const glm::ivec2& value) {
    glfwSetWindowSize(windowHandle, value.x, value.y);
}
void pge::GLFWWindow::setSize(int width, int height) {
    glfwSetWindowSize(windowHandle, width, height);
}
glm::ivec2 pge::GLFWWindow::getFramebufferSize() const {
    return getVec2i<GLFWwindow>(windowHandle, glfwGetFramebufferSize);
}
glm::ivec4 pge::GLFWWindow::getFrameSize() const {
    int left, top, right, bottom;
    glfwGetWindowFrameSize(windowHandle, &left, &top, &right, &bottom);
    return glm::vec4(left, top, right, bottom);
}
glm::vec2 pge::GLFWWindow::getContentScale() const {
    return getVec2<GLFWwindow>(windowHandle, glfwGetWindowContentScale);
}
float pge::GLFWWindow::getOpacity() const {
    return glfwGetWindowOpacity(windowHandle);
}
void pge::GLFWWindow::setOpacity(float value) {
    glfwSetWindowOpacity(windowHandle, value);
}
glm::dvec2 pge::GLFWWindow::getCursorPos() const {
    return getVec2d<GLFWwindow>(windowHandle, glfwGetCursorPos);
}
void pge::GLFWWindow::setCursorPos(double x, double y) {
    glfwSetCursorPos(windowHandle, x, y);
}
int pge::GLFWWindow::getWidth() const {
    return getSize().x;
}
void pge::GLFWWindow::setWidth(int value) {
    setSize(value, getHeight());
}
int pge::GLFWWindow::getHeight() const{
    return getSize().y;
}
void pge::GLFWWindow::setHeight(int value){
    setSize(getWidth(), value);
}
float pge::GLFWWindow::getAspectRatio() const{
    return (float)getWidth() / getHeight();
}


bool pge::GLFWWindow::focused() const{
    return glfwGetWindowAttrib(windowHandle, GLFW_FOCUSED);
}
bool pge::GLFWWindow::minimised() const{
    return glfwGetWindowAttrib(windowHandle, GLFW_ICONIFIED);
}
bool pge::GLFWWindow::maximised() const {
    return glfwGetWindowAttrib(windowHandle, GLFW_MAXIMIZED);
}
bool pge::GLFWWindow::getAutoMinimise() const{
    return glfwGetWindowAttrib(windowHandle, GLFW_AUTO_ICONIFY);
}
void pge::GLFWWindow::setAutoMinimise(bool value) {
    glfwSetWindowAttrib(windowHandle, GLFW_AUTO_ICONIFY, value);
}
bool pge::GLFWWindow::getDecorated() const{
    return glfwGetWindowAttrib(windowHandle, GLFW_DECORATED);
}
void pge::GLFWWindow::setDecorated(bool value){
    glfwSetWindowAttrib(windowHandle, GLFW_DECORATED, value);
}


bool pge::GLFWWindow::fullscreen() const {
    return glfwGetWindowMonitor(windowHandle);
}
bool pge::GLFWWindow::getShouldClose() const {
    return glfwWindowShouldClose(windowHandle);
}
void pge::GLFWWindow::setShouldClose(bool value) {
    glfwSetWindowShouldClose(windowHandle, value);
}
bool pge::GLFWWindow::getVSync() const {
    return m_vSync;
}
void pge::GLFWWindow::setVSync(bool value) {
    glfwSwapInterval(value);
    m_vSync = value;
}


pge::GLFWMonitor& pge::GLFWWindow::getMonitor() const {
    GLFWMonitor m(glfwGetWindowMonitor(windowHandle));
    return m;
}
void pge::GLFWWindow::setMonitor(const Monitor& m) {
    glfwSetWindowMonitor(windowHandle, ((GLFWMonitor&) m).getHandle(), 0, 0, getWidth(), getHeight(), GLFW_DONT_CARE);
}
pge::GLFWVideoMode* pge::GLFWWindow::getVidMode() const {
    auto& m = getMonitor();
    return m.getVideoMode();
}


void pge::GLFWWindow::setAudioOutput(std::string name) {
    
}
void pge::GLFWWindow::setAudioInput(std::string name, int freq, int format, int samples) {

}

void pge::GLFWWindow::focus() {
    glfwFocusWindow(windowHandle);
}

void pge::GLFWWindow::minimise() {
    glfwIconifyWindow(windowHandle);
}

void pge::GLFWWindow::maximise() {
    glfwMaximizeWindow(windowHandle);
}

void pge::GLFWWindow::restore() {
    glfwRestoreWindow(windowHandle);
}

int pge::GLFWWindow::getKey(int key) {
    return glfwGetKey(windowHandle, key);
}

void pge::GLFWWindow::setFullscreen(bool fullscreen, Monitor* monitor) {
    GLFWMonitor* glfw = fullscreen ? (GLFWMonitor*)monitor : NULL;
    auto mode = glfw ? glfw->getVideoMode() : NULL;
    if (mode) maximise();

    glfwSetWindowMonitor(windowHandle, glfw ? glfw->getHandle() : NULL, 0, 0, mode ? mode->getWidth() : getWidth(), mode ? mode->getHeight() : getHeight(), GLFW_DONT_CARE);
    if(!fullscreen) restore();
}

pge::GLFWCursor* pge::GLFWWindow::createSystemCursor(SystemCursor systemCursor) const {
    GLFWcursor* handle = glfwCreateStandardCursor(getGLFW(systemCursor));
    return new GLFWCursor(handle);
}

pge::GLFWCursor* pge::GLFWWindow::createCursor(std::ifstream& texture, int pointX, int pointY) {
    return new GLFWCursor(texture, pointX, pointY);
}

/* Set the cursor for the window
*
* @param cursor: The handle for the new cursor
*/
   
void pge::GLFWWindow::setCursor(const void* cursor) {
    glfwSetCursor(windowHandle, (GLFWcursor *) cursor);
}

/*
* Set the cursor to a custom cursor
*
* @param cursor: The cursor to be set
*/
    
void pge::GLFWWindow::setCursor(const Cursor& cursor) {
    glfwSetCursor(windowHandle, (GLFWcursor*) cursor.handle);
}

pge::CursorMode pge::GLFWWindow::getCursorMode() const {
    int glfw = glfwGetInputMode(windowHandle, GLFW_CURSOR);
    return cursorModeFromGLFW(glfw);
}

void pge::GLFWWindow::setCursorMode(CursorMode mode) {
    glfwSetInputMode(windowHandle, GLFW_CURSOR, getCursorModeGLFW(mode));
}

/**
    * Set the window icon
    *
    * @param icon: The pixel data for the new icon
    */
    
void pge::GLFWWindow::setIcon(GLFWimage icon) {
    glfwSetWindowIcon(windowHandle, 1, &icon);
}

/**
    * Set the window icon
    *
    * @param icon The input stream for the data for the new icon
    */
    
void pge::GLFWWindow::setIcon(std::ifstream icon) {
    //auto [bytes, size] = ResourcesLoader::resourceToBytes(icon);
    //auto [loadedBuffer, v] = TextureLoader::loadImageFromMemory((unsigned char*) bytes, size, false);
    //if (loadedBuffer == NULL) return;
    //
    //GLFWimage iconBuffer{ v.x, v.y, (unsigned char*) loadedBuffer };
    //glfwSetWindowIcon(windowHandle, 0, &iconBuffer);
    //
    //stbi_image_free(loadedBuffer);
}

void pge::GLFWWindow::setupCallbacks() {

    glfwSetWindowPosCallback(windowHandle, [](GLFWwindow* handle, int width, int height) {
        GLFWWindow* window = get(handle);
        window->moveCallback(window);
    });
    glfwSetWindowSizeCallback(windowHandle, [](GLFWwindow* handle, int width, int height) {
        GLFWWindow* window = get(handle);
        window->resizeCallback(window);
    });
    glfwSetFramebufferSizeCallback(windowHandle, [](GLFWwindow* handle, int width, int height) {
        GLFWWindow* window = get(handle);
        window->frameBufferResizeCallback(window);
        });

    glfwSetWindowFocusCallback(windowHandle, [](GLFWwindow* handle, int focused) {
        GLFWWindow* window = get(handle);
        window->focusCallback(window);
    });
    glfwSetWindowIconifyCallback(windowHandle, [](GLFWwindow* handle, int minimised) {
        GLFWWindow* window = get(handle);
        window->minimiseCallback(window);
    });
    glfwSetWindowMaximizeCallback(windowHandle, [](GLFWwindow* handle, int maximised) {
        GLFWWindow* window = get(handle);
        window->maximiseCallback(window);
    });
    glfwSetWindowSizeCallback(windowHandle, [](GLFWwindow* handle, int width, int height) {
        GLFWWindow* window = get(handle);
        window->resizeCallback(window);
    });
}

void pge::GLFWWindow::setMoveCallback(WindowCallback callback){ moveCallback = callback; }
void pge::GLFWWindow::setResizeCallback(WindowCallback callback){ resizeCallback = callback; }
void pge::GLFWWindow::setFrameBufferResizeCallback(WindowCallback callback){ frameBufferResizeCallback = callback; }
void pge::GLFWWindow::setFocusCallback(WindowCallback callback) { focusCallback = callback; }
void pge::GLFWWindow::setMinimiseCallback(WindowCallback callback) { minimiseCallback = callback; }
void pge::GLFWWindow::setMaximiseCallback(WindowCallback callback) { maximiseCallback = callback; }
void pge::GLFWWindow::setContentScaleCallback(WindowCallback callback) { contentScaleCallback = callback; }

//void pge::GLFWWindow::setMouseButtonCallback(GLFWmousebuttonfun callback) {
//    glfwSetMouseButtonCallback(windowHandle, callback);
//}
//void pge::GLFWWindow::setCursorMoveCallback(GLFWcursorposfun callback) {
//    glfwSetCursorPosCallback(windowHandle, callback);
//}
//void pge::GLFWWindow::setCursorEnterCallback(GLFWcursorenterfun callback) {
//    glfwSetCursorEnterCallback(windowHandle, callback);
//}
//void pge::GLFWWindow::setScrollCallback(GLFWscrollfun callback) {
//    glfwSetScrollCallback(windowHandle, callback);
//}
//void pge::GLFWWindow::setKeyCallback(GLFWkeyfun callback) {
//    glfwSetKeyCallback(windowHandle, callback);
//}
//void pge::GLFWWindow::setCharCallback(GLFWcharfun callback) {
//    glfwSetCharCallback(windowHandle, callback);
//}
//void pge::GLFWWindow::setCharModsCallback(GLFWcharmodsfun callback) {
//    glfwSetCharModsCallback(windowHandle, callback);
//}
//void pge::GLFWWindow::setDropCallback(GLFWdropfun callback) {
//    glfwSetDropCallback(windowHandle, callback);
//}

void pge::GLFWWindow::update(){
    glfwSwapBuffers(windowHandle);
    glfwPollEvents();
}
void pge::GLFWWindow::close(){
    del();
}

pge::GLFWMonitor* pge::GLFWWindow::getPrimaryMonitor() const {
    return &GLFWMonitor::primary;
}

pge::GLFWMonitor* pge::GLFWWindow::getAllMonitors() const {
    return GLFWMonitor::getAllMonitors();
}

void pge::GLFWWindow::del() {
    inputs.del();
}



pge::GLFWWindow* pge::GLFWWindow::get(GLFWwindow* handle) {
    return (GLFWWindow*)glfwGetWindowUserPointer(handle);
}

void pge::GLFWWindow::configureGL(){
    glfwMakeContextCurrent(windowHandle);

    glfwShowWindow(windowHandle);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        pge::GameEngineLogger::error("Failed to initialise glad");
    }
}
void pge::GLFWWindow::configureAL(){
        
}
GLFWwindow* pge::GLFWWindow::createWindow(const char* title, int width, int height, bool fullScreen, std::map<int, int> hints){
    glfwDefaultWindowHints(); // optional, the current window hints are already the default

    for (auto& [hint, value] : hints) { glfwWindowHint(hint, value); }

    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif

    // Create the window
    auto monitor = fullScreen ? glfwGetPrimaryMonitor() : NULL;
    auto windowHandle = glfwCreateWindow(width, height, title, monitor, 0);

    if (windowHandle == NULL) {
        GameEngineLogger::error("Failed to create the GLFW window");
        glfwTerminate();
    }

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    //if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    //{
    //    std::cout << "Failed to initialize GLAD" << std::endl;
    //    glfwTerminate();
    //}

    return windowHandle;
}

std::map<int, int> pge::GLFWWindow::defaultHints = {
    { GLFW_VISIBLE, 0 }, // the window will stay hidden after creation
    { GLFW_RESIZABLE, 1 }, // the window will be resizable
    { GLFW_CONTEXT_VERSION_MAJOR, 4 },
    { GLFW_CONTEXT_VERSION_MINOR, 6 },
    { GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE },
    { GLFW_OPENGL_FORWARD_COMPAT, 1 },
};
