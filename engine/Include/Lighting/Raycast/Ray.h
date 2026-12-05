#pragma once

#include <glm/glm.hpp>

struct Ray
{
  glm::vec3 origin;
  glm::vec3 direction;
  glm::vec3 inverse_direction;
};