#ifndef _WINDOW_H_
#define _WINDOW_H_

#include <glm/glm.hpp>
#include <Utility/GLConfig.h>
#include <imgui_impl_glfw.h>

#include "UI.h"

class Window
{
protected:
  GLFWwindow* _handle { nullptr };

  int _width  { 1800 };
  int _height { 900 };
  
  UI _ui{ };

public:
  Window();

  bool should_close();

  void new_frame();
  void render();
  void poll_events();

  void set_cursor_lock(bool state);

  glm::vec2 calc_ndc();

  inline GLFWwindow* get_handle() const { return _handle; }
  inline UI* get_ui_handle() { return &_ui; }

  int width() const { return _width; }
  int height() const { return _height; }

  void add_key_callback(GLFWkeyfun key_callback);
  void add_cursor_pos_callback(GLFWcursorposfun cursor_position_callback);
  void add_mouse_button_callback(GLFWmousebuttonfun mouse_button_callback);
  void add_scroll_callback(GLFWscrollfun scroll_callback);
};

#endif // !_WINDOW_H_