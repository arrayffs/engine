#pragma once

#include "Ray.h"

#include <optional>

namespace raycast {
  Ray screen_to_ray(glm::vec2 ndc, const glm::mat4& inv_view_proj);
  std::optional<float> intersect_aabb(const Ray& ray, glm::vec3 box_min, glm::vec3 box_max);
  std::optional<float> closest_param_on_line(const Ray& ray, glm::vec3 line_point, glm::vec3 line_dir);
} // !namespace raycast