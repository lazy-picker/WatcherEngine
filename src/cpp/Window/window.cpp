#include "engine/Window/window.hpp"

void engine::window::PyWindow::setResizeSignal(bool signal) {
  this->resize_signal = signal;
}
bool engine::window::PyWindow::getResizeSignal() { return this->resize_signal; }
