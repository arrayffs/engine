#include <print>

#include <Engine.h>

#include "Editor.h"
#include <EditorUI/EditorUI.h>
#include <Keyboard/KeybindManager.h>
#include <ObjectManipulation/Selector.h>

#include <imgui.h>

int main()
{
  Engine* engine = Engine::inst();
  engine->init();
  
  Window* window = engine->get_window_instance();

  window->add_key_callback(keybind_manager::key_callback);
  window->add_cursor_pos_callback(keybind_manager::cursor_position_callback);
  window->add_mouse_button_callback(keybind_manager::mouse_button_callback);
  window->add_scroll_callback(keybind_manager::scroll_callback);

  g_editor::camera.set_position(glm::vec3(-2.f, 2.f, 2.f));
  g_editor::camera.look_at(glm::vec3(0.f));
  engine->set_main_camera(&g_editor::camera);

  AssetManager* asset_manager = AssetManager::inst();
  Selector* selector = Selector::inst();

  engine->register_ui_layer([&]() {
    ImGui::Begin("Debug Window");

    editor::ui::draw_navbar();
    editor::ui::widget_dispatcher();
    
    ImGui::End();
  });

  bool wireframe{ false };
  do {
    keybind_manager::translate(engine->get_model());
    engine->set_view(g_editor::camera.get_view());
    selector->poll();

    if (keybind_manager::keypress(GLFW_KEY_W)) {
      
      if (!wireframe)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINES);
      else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

      Logger::message("Engine", "Wireframe {}", wireframe ? "on" : "off");
      
      wireframe = !wireframe;
    }

  } while (engine->draw_frame());
  engine->shutdown();

  return 0;
}