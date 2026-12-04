#include <Window/UI.h>
#include <Engine.h>

#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

UI::UI() { }

void UI::init(GLFWwindow* handle)
{
  _handle_cache = handle;

  IMGUI_CHECKVERSION();

  ImGui::CreateContext();
  ImGuiIO& io = ImGui::GetIO();

  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

  float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());


  ImGuiStyle& style = ImGui::GetStyle();
  style.ScaleAllSizes(main_scale);
  style.FontScaleDpi = main_scale;

  ImGui::StyleColorsClassic();

  ImGui_ImplGlfw_InitForOpenGL(_handle_cache, true);
  ImGui_ImplOpenGL3_Init("#version 130");
}

UI::~UI()
{
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
}

void UI::prepare_frame()
{
  if (!_handle_cache) return;

  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();
}

void UI::complete_frame()
{
  if (!_handle_cache) return;

  static ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);;

  ImGui::Render();
  int display_w{ }, display_h{ };
  glfwGetFramebufferSize(_handle_cache, &display_w, &display_h);
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
