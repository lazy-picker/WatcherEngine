#include "engine/Window/window.hpp"

void engine::window::PyWindow::setResizeSignal(bool signal){
    this->signal=signal;
}
bool engine::window::PyWindow::getResizeSignal(){
    return this->signal;
}
