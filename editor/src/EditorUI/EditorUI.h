#ifndef _EDITOR_UI_
#define _EDITOR_UI_

#include <vector>
#include <string>
#include <functional>

#include "Widgets/AssetPicker.h"
#include "Widgets/DemoWidget.h"
#include "Widgets/PropertyEditor.h"

namespace editor::ui
{
  struct widget_state_t
  {
    widget_state_t()
    { }

    widget_state_t(std::string label)
      : _label(std::move(label))
    { }

    widget_state_t(std::string label, std::function<void(bool*)> renderer)
      : _label(std::move(label)), _renderer(std::move(renderer))
    { }

    widget_state_t(std::string label, std::vector<widget_state_t> sub_widgets)
      : _label(std::move(label)), _sub_widgets(std::move(sub_widgets))
    { }

    //widget_state_t(std::string label, std::function<void()> renderer, std::vector<widget_state_t> sub_widgets)
    //  : _label(std::move(label)), _sub_widgets(std::move(sub_widgets)), _renderer(std::move(renderer))
    //{ }

    std::string _label{ false };
    bool _open{ false };
    std::function<void(bool*)> _renderer{ nullptr };

    std::vector<widget_state_t> _sub_widgets{ };
  };

  inline widget_state_t _top_widgets[] = {
    widget_state_t {
      "Project",
      {
        widget_state_t { "Demo Widget", widgets::demo_widget }
      }
    },

    widget_state_t {
      "Panels",
      {
        widget_state_t { "Asset Picker", widgets::asset_picker },
        widget_state_t { "Property Editor", widgets::property_editor },
      }
    },

    widget_state_t {
      "Editor"
    },
  };

  void draw_navbar();
  void widget_dispatcher();

} // !namespace editor::ui

#endif // !_EDITOR_UI_