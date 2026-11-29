#pragma once

namespace pge {

    class Timer {
    public:

        void init();

        double tick();

        double tickFrame();

        static double time;
        static double delta;
        static double frameTime;
        static double frameDelta;

        static double getCurrentTime();
    };
}