#pragma once

namespace engine::window {
    class PyWindow {
    private:
        bool signal=false;
    public:
        void init();
        void setResizeSignal(bool);
        bool getResizeSignal();
    };
}
