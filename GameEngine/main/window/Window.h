#pragma once

#include <string>
#include <optional>
#include <functional>

#include <fstream>

#include <AL/al.h>

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "CursorMode.h"
#include "Monitor.h"
#include "SystemCursor.h"
#include "Cursor.h"

//#include "../audio/AudioInputDevice.h"
//#include "../audio/AudioOutputDevice.h"

#include "../util/input/knm/CursorPosition.h"

#include "../objects/Initialisable.h"

#include "../util/input/Inputs.h"



typedef void (*WindowCallback)(pge::Window* window);

namespace pge {

    template<typename R>
    class GameEngineI;

    class Window : public Initialisable {

    public:

        GLFWwindow* windowHandle = 0L;
        //std::optional<AudioOutputDevice> audioOutputDevice = {};
        //std::optional<AudioInputDevice> audioInputDevice = {};

        virtual void init() = 0;
        virtual Inputs& getInputs() = 0;

        void* associatedGameEngine = NULL;

        /**
         * Window Attributes
         *
         * - [title]: The title of the window
         * - [pos]: The position of the window in pixels from the top left of the screen
         * - [size]: The size of the screen in pixels
         * - [framebufferSize]: The size of the FrameBuffer for this window
         * - [frameSize]: The size of each edge of the window
         * - [contentScale]: The content scale of the window
         * - [opacity]: The opacity of the window
         * - [cursorPos]: The position of the cursor in pixels from the top left of the content area of the window
         * - [width]: The width of the window in pixels
         * - [height]: The height of the window in pixels
         * - [aspectRatio]: The ratio of the width to the height of the window
         * - [focused]: Whether the window has input focus
         * - [iconified]: Whether the window is iconified
         * - [decorated]: Whether the window is decorated
         * - [autoIconify]: Whether the window should auto iconify. This is means that if the window is fullscreen,
         *                  then when it is iconified the monitors Video Mode is set back to default. If making a
         *                  full screen window, this should normally be set to true
         * - [maximised]: Whether the window is maximised
         * - [fullscreen]: Whether the window is attached to a monitor and is in fullscreen or not
         * - [shouldClose]: Whether the window should close
         * - [vSync]: Whether the video is vSynced
         * - [monitor]
         * - [videoMode]
         */

        virtual const char* getTitle() const = 0;
        virtual void setTitle(const char* value) = 0;
        virtual glm::ivec2 getPos() const = 0;
        virtual void setPos(const glm::ivec2& value) = 0;
        virtual void setPos(int x, int y) = 0;
        virtual glm::ivec2 getSize() const = 0;
        virtual void setSize(const glm::ivec2& value) = 0;
        virtual glm::ivec2 getFramebufferSize() const = 0;
        virtual glm::ivec4 getFrameSize() const = 0;
        virtual glm::vec2 getContentScale() const = 0;
        virtual float getOpacity() const = 0;
        virtual void setOpacity(float value) = 0;
        virtual glm::dvec2 getCursorPos() const = 0;
        void setCursorPos(const glm::dvec2& value);
        virtual void setCursorPos(double x, double y) = 0;
        virtual int getWidth() const = 0;
        virtual void setWidth(int value) = 0;
        virtual int getHeight() const = 0;
        virtual void setHeight(int value) = 0;
        virtual float getAspectRatio() const = 0;

        virtual bool focused() const = 0;
        virtual bool minimised() const = 0;
        virtual bool maximised() const = 0;
        virtual bool getAutoMinimise() const = 0;
        virtual void setAutoMinimise(bool value) = 0;
        virtual bool getDecorated() const = 0;
        virtual void setDecorated(bool value) = 0;

        virtual bool fullscreen() const = 0;
        virtual bool getShouldClose() const = 0;
        virtual void setShouldClose(bool value) = 0;
        virtual bool getVSync() const = 0;
        virtual void setVSync(bool value) = 0;

        virtual Monitor& getMonitor() const = 0;
        virtual void setMonitor(const Monitor& m) = 0;
        virtual VideoMode* getVidMode() const = 0;

        virtual void setAudioOutput(std::string name) = 0;
        virtual void setAudioInput(std::string name = NULL, int freq = 44100, int format = AL_FORMAT_STEREO16, int samples = 1024) = 0;

        virtual void focus() = 0;

        virtual void minimise() = 0;

        virtual void maximise() = 0;

        virtual void restore() = 0;

        virtual int getKey(int key) = 0;

        CursorPosition getCursorPosition() const;

        void center();

        void moveToMonitor(Monitor& monitor);

        virtual void setFullscreen(bool fullscreen, Monitor* monitor) = 0;

        virtual void setFullscreen(bool fullscreen);

        virtual Cursor* createSystemCursor(SystemCursor systemCursor) const = 0;


        virtual Cursor* createCursor(std::ifstream& texture, int pointX, int pointY) = 0;

        /**
            * Set the cursor for the window
            *
            * @param cursor The handle for the new cursor
            */
        virtual void setCursor(const void* cursor) = 0;

        /**
            * Set the cursor to a custom cursor
            *
            * @param cursor The cursor to be set
            */
        virtual void setCursor(const Cursor& cursor) = 0;

        virtual CursorMode getCursorMode() const = 0;

        virtual void setCursorMode(CursorMode mode) = 0;

        /**
            * Set the window icon
            *
            * @param icon The pixel data for the new icon
            */
        virtual void setIcon(const GLFWimage icon) = 0;

        /**
            * Set the window icon
            *
            * @param icon The input stream for the data for the new icon
            */
        virtual void setIcon(std::ifstream icon) = 0;

        // Callbacks
        virtual void setMoveCallback(WindowCallback callback) = 0;
        virtual void setResizeCallback(WindowCallback callback) = 0;
        virtual void setFrameBufferResizeCallback(WindowCallback callback) = 0;
        //virtual void setCloseCallback(WindowCallback callback) = 0;
        //virtual void setRefreshCallback(WindowCallback callback) = 0;
        virtual void setFocusCallback(WindowCallback callback) = 0;
        virtual void setMinimiseCallback(WindowCallback callback) = 0;
        virtual void setMaximiseCallback(WindowCallback callback) = 0;
        virtual void setContentScaleCallback(WindowCallback callback) = 0;

        //virtual void setMouseButtonCallback(GLFWmousebuttonfun callback) = 0;
        //virtual void setCursorMoveCallback(GLFWcursorposfun callback) = 0;
        //virtual void setCursorEnterCallback(GLFWcursorenterfun callback) = 0;
        //virtual void setScrollCallback(GLFWscrollfun callback) = 0;
        //virtual void setKeyCallback(GLFWkeyfun callback) = 0;
        //virtual void setCharCallback(GLFWcharfun callback) = 0;
        //virtual void setCharModsCallback(GLFWcharmodsfun callback) = 0;
        //virtual void setDropCallback(GLFWdropfun callback) = 0;

        virtual void update() = 0;
        virtual void close() = 0;

        virtual Monitor* getPrimaryMonitor() const = 0;
        virtual Monitor* getAllMonitors() const = 0;
    };
}
