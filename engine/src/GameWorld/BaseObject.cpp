#include <GameWorld/BaseObject.h>
#include <Utility/GLConfig.h>
#include <Lighting/Raycast/Raycast.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>

void BaseObject::render(int u_position, int u_scale, int program_id)
{
  static AssetManager* asset_manager = AssetManager::inst();
  
  glUniform3fv(u_position, 1, glm::value_ptr(_position));
  glUniform3fv(u_scale, 1, glm::value_ptr(_scale));
  if (auto* asset = asset_manager->get(_asset_id))
    asset->draw(_position, program_id);
}
