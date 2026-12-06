#include <Lighting/Raycast/Raycast.h>
#include <Lighting/Raycast/Math.h>

#include <GameWorld/GameWorld.h>
#include <Engine.h>

#include <glm/ext.hpp>


BaseObject* Raycast::get_hovered_object(glm::vec2 ndc)
{
  static auto* engine = Engine::inst();
  static auto* world = engine->get_gameworld_instance();
  static auto* asset_manager = AssetManager::inst();
  
  Ray ray = raycast::screen_to_ray(ndc, engine->get_inverse_view_proj());

  BaseObject* closest{ nullptr };
  float closest_t{ std::numeric_limits<float>::max() };

  for (auto object : world->_objects) {
    if (!object) continue;
    if (!object->_properties.hoverable) continue;

    Asset* asset = asset_manager->get(object->get_id());
    glm::vec3 position = object->_position;
    auto intersect = raycast::intersect_aabb(ray, asset->_bounding_box.first + position, asset->_bounding_box.second + position);
    if (!intersect.has_value()) continue;

    if (intersect.value() < closest_t) {
      closest_t = intersect.value();
      closest = object;
    }
  }

  return closest;
}