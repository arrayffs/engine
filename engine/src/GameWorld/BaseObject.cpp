#include <GameWorld/BaseObject.h>
#include <Utility/GLConfig.h>
#include <Lighting/Raycast/Raycast.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>

void BaseObject::render(const ObjectTransforms& transforms)
{
  static AssetManager* asset_manager = AssetManager::inst();
  
  glUniform3fv(transforms.u_position, 1, glm::value_ptr(_position));
  glUniform3fv(transforms.u_scale, 1, glm::value_ptr(_scale));
  glUniform1i(transforms.u_light_affects, _properties.light_affects ? 1 : 0);
  if (auto* asset = asset_manager->get(_asset_id))
    asset->draw(_position, transforms.program_id);
}
