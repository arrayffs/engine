#pragma once

#include <Utility/GLConfig.h>

class UI final
{
private:
  GLFWwindow* _handle_cache{ nullptr };
public:
  UI();
  ~UI();

  void init(GLFWwindow* handle);
  void prepare_frame();
  void complete_frame();
};