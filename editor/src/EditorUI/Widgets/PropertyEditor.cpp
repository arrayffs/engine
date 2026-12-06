#include "PropertyEditor.h"

#include <imgui.h>

namespace editor::ui::widgets
{
  void property_editor(bool* open)
  {
    ImGui::Begin("Property Editor", open);
    ImGui::Button("Fah");
    ImGui::End();
  }

} // !namespace editor::ui::widgets