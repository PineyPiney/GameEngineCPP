#pragma once

#include <map>

#include "../Window.h"
#include "GLFWMonitor.h"
#include "GLFWCursor.h"

namespace pge {

    class GLFWWindow : public Window {
    public:
        GLFWWindow(const char* title, int width, int height, bool fullScreen, bool vSync, std::vector<std::function<Input*(Window*)>> inputsFuncs, std::map<int, int> hints = defaultHints);

        virtual void init() override;
        Inputs& getInputs() override;

        virtual const char* getTitle() const override;
        virtual void setTitle(const char* value) override;
        virtual glm::ivec2 getPos() const override;
        virtual void setPos(const glm::ivec2& value) override;
        virtual void setPos(int x, int y) override;
        virtual glm::ivec2 getSize() const override;
        virtual void setSize(const glm::ivec2& value) override;
        virtual void setSize(int width, int hieght);
        virtual glm::ivec2 getFramebufferSize() const override;
        virtual glm::ivec4 getFrameSize() const override;
        virtual glm::vec2 getContentScale() const override;
        virtual float getOpacity() const override;
        virtual void setOpacity(float value) override;
        virtual glm::dvec2 getCursorPos() const override;
        virtual void setCursorPos(double x, double y);
        virtual int getWidth() const override;
        virtual void setWidth(int value) override;
        virtual int getHeight() const override;
        virtual void setHeight(int value) override;
        virtual float getAspectRatio() const override;

        virtual bool focused() const override;
        virtual bool minimised() const override;
        virtual bool maximised() const override;
        virtual bool getAutoMinimise() const override;
        virtual void setAutoMinimise(bool value) override;
        virtual bool getDecorated() const override;
        virtual void setDecorated(bool value) override;

        virtual bool fullscreen() const override;
        virtual bool getShouldClose() const override;
        virtual void setShouldClose(bool value) override;
        virtual bool getVSync() const override;
        virtual void setVSync(bool value) override;

        virtual GLFWMonitor& getMonitor() const override;
        virtual void setMonitor(const Monitor& m) override;
        virtual GLFWVideoMode* getVidMode() const override;

        void setAudioOutput(std::string name) override;
        void setAudioInput(std::string name = NULL, int freq = 44100, int format = AL_FORMAT_STEREO16, int samples = 1024) override;

        void focus() override;

        void minimise() override;

        void maximise() override;

        void restore() override;

        int getKey(int key) override;

        void setFullscreen(bool fullscreen, Monitor* monitor) override;

        GLFWCursor* createSystemCursor(SystemCursor systemCursor) const override;

        GLFWCursor* createCursor(std::ifstream& texture, int pointX, int pointY) override;

        /**
           * Set the cursor for the window
           *
           * @param cursor The handle for the new cursor
           */
        void setCursor(const void* cursor) override;

        /**
            * Set the cursor to a custom cursor
            *
            * @param cursor The cursor to be set
            */
        void setCursor(const Cursor& cursor) override;

        CursorMode getCursorMode() const override;

        void setCursorMode(CursorMode mode) override;

        /**
            * Set the window icon
            *
            * @param icon The pixel data for the new icon
            */
        void setIcon(GLFWimage icon) override;

        /**
            * Set the window icon
            *
            * @param icon The input stream for the data for the new icon
            */
        void setIcon(std::ifstream icon) override; 
        

        void setupCallbacks();
        virtual void setMoveCallback(WindowCallback callback) override;
        virtual void setResizeCallback(WindowCallback callback) override;
        virtual void setFrameBufferResizeCallback(WindowCallback callback) override;
        virtual void setFocusCallback(WindowCallback callback) override;
        virtual void setMinimiseCallback(WindowCallback callback) override;
        virtual void setMaximiseCallback(WindowCallback callback) override;
        virtual void setContentScaleCallback(WindowCallback callback) override;

        //virtual void setMouseButtonCallback(GLFWmousebuttonfun callback) override;
        //virtual void setCursorMoveCallback(GLFWcursorposfun callback) override;
        //virtual void setCursorEnterCallback(GLFWcursorenterfun callback) override;
        //virtual void setScrollCallback(GLFWscrollfun callback) override;
        //virtual void setKeyCallback(GLFWkeyfun callback) override;
        //virtual void setCharCallback(GLFWcharfun callback) override;
        //virtual void setCharModsCallback(GLFWcharmodsfun callback) override;
        //virtual void setDropCallback(GLFWdropfun callback) override;

        void update() override;
        void close() override;

        GLFWMonitor* getPrimaryMonitor() const override;
        GLFWMonitor* getAllMonitors() const override;

        void del() override;

        static std::map<int, int> defaultHints;

        static pge::GLFWWindow* get(GLFWwindow* handle);

    protected:
        virtual void configureGL();
        virtual void configureAL();

    private:
        const char* m_title = "";
        bool m_vSync = false;
        Inputs inputs;

        WindowCallback moveCallback = [](Window* _){};
        WindowCallback resizeCallback = [](Window* _) {};
        WindowCallback frameBufferResizeCallback = [](Window* _) {};
        //WindowCallback closeCallback = {};
        //WindowCallback refreshCallback = {};
        WindowCallback focusCallback = [](Window* _) {};
        WindowCallback minimiseCallback = [](Window* _) {};
        WindowCallback maximiseCallback = [](Window* _) {};
        WindowCallback contentScaleCallback = [](Window* _) {};

        GLFWwindow* createWindow(const char* title, int width, int height, bool fullScreen, std::map<int, int> hints);

    };
}