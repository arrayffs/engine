#include <Lighting/Raycast/Math.h>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/component_wise.hpp>

namespace raycast {
  Ray screen_to_ray(glm::vec2 ndc, const glm::mat4& inv_view_proj)
  {
    glm::vec4 near_clip(ndc.x, ndc.y, -1.f, 1.f);
    glm::vec4 far_clip(ndc.x, ndc.y, 1.f, 1.f);

    glm::vec4 n = inv_view_proj * near_clip;
    glm::vec4 f = inv_view_proj * far_clip;

    n /= n.w;
    f /= f.w;

    glm::vec3 direction = glm::normalize(glm::vec3(f - n));
    return {
      .origin= glm::vec3(n),
      .direction=direction,
      .inverse_direction=1.f / direction
    };
  }

  std::optional<float> intersect_aabb(const Ray& ray, glm::vec3 box_min, glm::vec3 box_max)
  {
    glm::vec3 t1 = (box_min - ray.origin) * ray.inverse_direction;
    glm::vec3 t2 = (box_max - ray.origin) * ray.inverse_direction;

    float t_enter = glm::compMax(glm::min(t1, t2));
    float t_exit = glm::compMin(glm::max(t1, t2));

    if (t_enter > t_exit || t_exit < 0.f)
      return std::nullopt;

    return t_enter >= 0.f ? t_enter : t_exit;
  }

  std::optional<float> closest_param_on_line(const Ray& ray, glm::vec3 line_point, glm::vec3 line_dir)
  {
    /*
    * A => line_point
    * u => line_dir
    * s => solved for line
    * 
    * o => ray.origin
    * r => ray.direction
    * t => solved for ray
    * 
    * explanation: https://claude.ai/artifact/DkA4LQN3AZAeJAQ2eWFuhE
    */

    glm::vec3 w = line_point - ray.origin;
    float b = glm::dot(line_dir, ray.direction);
    float d = glm::dot(line_dir, w);
    float e = glm::dot(ray.direction, w);

    float den = 1 - b * b;
    if (den < 1e-4f) return std::nullopt; // ray parallel to axis
    
    float s = (b * e - d) / den;
    float t = e + b * s;
    if (t < 0) return std::nullopt; // closest point behind camera

    return s;
  }

} // !namespace raycast