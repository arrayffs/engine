#include "DemoWidget.h"

#include <imgui.h>

namespace editor::ui::widgets
{
  void demo_widget(bool* open)
  {
    ImGui::Begin("Demo Widget", open);
    ImGui::Button("Im such a demo widget for ts");
    ImGui::End();
  }

} // !namespace editor::ui::widgets