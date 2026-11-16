#pragma once

namespace engine::window {
class PyWindow {
private:
  bool resize_signal = false;
  bool close_signal = false;

public:
  void init();
  void setResizeSignal(bool);
  bool getResizeSignal();
};
} // namespace engine::window
