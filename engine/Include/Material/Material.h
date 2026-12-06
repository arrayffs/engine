#ifndef _MATERIAL_H_
#define _MATERIAL_H_

#include <string>

#include "Texture.h"
#include <assimp/scene.h>
#include <glm/glm.hpp>

typedef unsigned long UNIQUE_MAT_ID;

class Material
{
public:
  UNIQUE_MAT_ID _id{ };

  glm::vec3 _diffuse  { glm::vec3(1.f) };
  glm::vec3 _ambient  { glm::vec3(0.f) };
  glm::vec3 _specular { glm::vec3(0.f) };
  glm::vec3 _emissive { glm::vec3(0.f) };

  float _shininess    { 0.f };
  float _opacity      { 1.f };

  Texture _diffuse_tex;
  Texture _specular_tex;
  Texture _normal_tex;

  Material() = default;

  Material(
    UNIQUE_MAT_ID id,
    const glm::vec3& diffuse,
    const glm::vec3& ambient,
    const glm::vec3& specular,
    const glm::vec3& emissive,
    float shininess,
    float opacity,
    Texture diffuse_tex = {},
    Texture specular_tex = {},
    Texture normal_tex = {})
    : _id(id),
      _diffuse(diffuse),
      _ambient(ambient),
      _specular(specular),
      _emissive(emissive),
      _shininess(shininess),
      _opacity(opacity),
      _diffuse_tex(std::move(diffuse_tex)),
      _specular_tex(std::move(specular_tex)),
      _normal_tex(std::move(normal_tex))
  { }

  Material(aiMaterial* mat);

  bool is_valid() { return _id != 0; }

  static UNIQUE_MAT_ID generate_hash(const glm::vec3& diffuse, const glm::vec3& ambient, const glm::vec3& specular, const glm::vec3& emissive);
  UNIQUE_MAT_ID generate_hash();

  void bind(int prog_id);
};

#endif // !_MATERIAL_H_