#include "Selector.h"

#include <Engine.h>
#include <Keyboard/KeybindManager.h>
#include <Lighting/Raycast/Raycast.h>
#include <Lighting/Raycast/Math.h>

#include <imgui.h>

void Selector::poll()
{
  if (_selected_object) handle_selected();
  else handle_unselected();
}

void Selector::handle_selected()
{
  static GameWorld* game_world = Engine::inst()->get_gameworld_instance();
  static Raycast* raycast = Raycast::inst();
  static Window* window = Engine::inst()->get_window_instance();
  static Engine* engine = Engine::inst();
  static AssetManager* asset_manager = AssetManager::inst();

  static Axis axis { X };
  static bool dragging = false;

  if (!keybind_manager::lmb_down()) {
    if (dragging) {
      dragging = false;
      axis = X;
    }

    return;
  }
  
  BaseObject* object = raycast->get_hovered_object(window->calc_ndc());
  if (!object) {
    if (!dragging) {
      _selected_object = nullptr;
      for (auto& control: _controls) {
        game_world->remove_object(control.second);
        control = { nullptr, 0 };
      }

      return;
    }

    object = _controls[(int)axis].first;
  }

  if (object == _selected_object)
    return;

  if (dragging) {
    auto& control = _controls[(int)axis];

    Ray mouse_ray = raycast::screen_to_ray(window->calc_ndc(), engine->get_inverse_view_proj());
    glm::vec3 control_start = control.first->_position;
    glm::vec3 control_direction = control_start;
    switch (axis)
    {
    case X:
      control_direction = glm::vec3(1.f, 0.f, 0.f);
      break;
    case Y:
      control_direction = glm::vec3(0.f, 1.f, 0.f);
      break;
    case Z:
      control_direction = glm::vec3(0.f, 0.f, 1.f);
      break;
    }

    std::optional<float> closest_param = raycast::closest_param_on_line(mouse_ray, control_start, control_direction);
    if (!closest_param)
      return;
    
    auto diff = closest_param.value() * control_direction;
    for (auto& c : _controls)
      c.first->_position = c.first->_position + diff;

    _selected_object->_position = _selected_object->_position + diff;

    return;
  }
  
  for (int i = 0; i < 3; ++i) {
    if (_controls[i].first == object) {
      axis = (Axis)i;
      dragging = true;
      return;
    }
  }

  _selected_object = object;
  auto asset = asset_manager->get(_selected_object->get_id());
  auto origin = _selected_object->_position;

  _controls[0].first->_position = glm::vec3(asset->_bounding_box.second.x + 1.f, origin.y, origin.z);
  _controls[1].first->_position = glm::vec3(origin.x, asset->_bounding_box.second.y + 1.f, origin.z);
  _controls[2].first->_position = glm::vec3(origin.x, origin.y, asset->_bounding_box.second.z + 1.f);
}

void Selector::handle_unselected()
{
  static Raycast* raycast = Raycast::inst();
  static Window* window = Engine::inst()->get_window_instance();
  static GameWorld* game_world = Engine::inst()->get_gameworld_instance();
  static AssetManager* asset_manager = AssetManager::inst();

  if (!keybind_manager::lmb_down())
    return;

  BaseObject* object = raycast->get_hovered_object(window->calc_ndc());
  if (!object)
    return;

  _selected_object = object;

  if (_selector_asset == 0) {
    auto asset = asset_manager->load_asset("res/Models/ico_sphere.obj");
    if (!asset.has_value()) {
      Logger::error("Selector", "Failed to load control asset");
      return;
    }
    _selector_asset = asset.value();
  }
  
  auto asset = asset_manager->get(_selected_object->get_id());
  auto origin = _selected_object->_position;

  _controls[0].first = game_world->add_object(_selector_asset, glm::vec3(asset->_bounding_box.second.x + 1.f, origin.y, origin.z), glm::vec3(0.25f, 0.25f, 0.25f), EntityProperties { .light_affects=false }, &_controls[0].second);
  _controls[1].first = game_world->add_object(_selector_asset, glm::vec3(origin.x, asset->_bounding_box.second.y + 1.f, origin.z), glm::vec3(0.25f, 0.25f, 0.25f), EntityProperties { .light_affects=false }, &_controls[1].second);
  _controls[2].first = game_world->add_object(_selector_asset, glm::vec3(origin.x, origin.y, asset->_bounding_box.second.z + 1.f), glm::vec3(0.25f, 0.25f, 0.25f), EntityProperties { .light_affects=false }, &_controls[2].second);
}
