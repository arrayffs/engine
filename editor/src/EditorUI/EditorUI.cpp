#include "EditorUI.h"

#include <imgui.h>

namespace editor::ui
{

  void draw_menu_item(widget_state_t& ws)
  {
    if (ws._sub_widgets.empty()) {
      if (ImGui::MenuItem(ws._label.c_str())) {
        ws._open = true;
      }
    }
    else if (ImGui::BeginMenu(ws._label.c_str())) {
      for (auto& w : ws._sub_widgets) {
        draw_menu_item(w);
      }

      ImGui::EndMenu();
    }
  }

  void draw_navbar()
  {
    ImGui::BeginMainMenuBar();
    for (auto& w : _top_widgets) {
      draw_menu_item(w);
    }

    ImGui::EndMainMenuBar();
  }

  void handle_widget(widget_state_t& ws)
  {
    for (auto& w : ws._sub_widgets) handle_widget(w);
    if (ws._open && ws._renderer)
      ws._renderer(&ws._open);
  }

  void widget_dispatcher()
  {
    for (auto& w : _top_widgets) {
      handle_widget(w);
    }
  }


} // !namespace editor::ui