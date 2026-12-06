#include "SelectedItem.h"

#include <Engine.h>

SelectedItem::SelectedItem(BaseObject* item)
  : _item(item)
{
  static GameWorld* game_world = Engine::inst()->get_gameworld_instance();
  static AssetManager* asset_manager = AssetManager::inst();

  if (!_asset) {
    auto asset = asset_manager->load_asset("res/Models/ico_sphere.obj");
    if (!asset.has_value()) {
      Logger::error("SelectedItem", "Failed to load control asset");
      return;
    }
    _asset = asset.value();
  }

  auto asset = asset_manager->get(_item->get_id());
  auto origin = _item->_position;

  _controls[0] = game_world->add_object(_asset, glm::vec3(asset->_bounding_box.second.x + 1.f, origin.y, origin.z), glm::vec3(0.25f, 0.25f, 0.25f), EntityProperties { .light_affects=false }, &_control_gw_idx[0]);
  _controls[1] = game_world->add_object(_asset, glm::vec3(origin.x, asset->_bounding_box.second.y + 1.f, origin.z), glm::vec3(0.25f, 0.25f, 0.25f), EntityProperties { .light_affects=false }, &_control_gw_idx[1]);
  _controls[2] = game_world->add_object(_asset, glm::vec3(origin.x, origin.y, asset->_bounding_box.second.z + 1.f), glm::vec3(0.25f, 0.25f, 0.25f), EntityProperties { .light_affects=false }, &_control_gw_idx[2]);
}

SelectedItem::~SelectedItem()
{
  static GameWorld* game_world = Engine::inst()->get_gameworld_instance();
  for (int i = 0; i < 3; ++i)
    game_world->remove_object(_control_gw_idx[i]);
}

void SelectedItem::poll()
{

}