#pragma once

#include <glm/glm.hpp>
#include <GameWorld/BaseObject.h>

class LightSource
  : public BaseObject
{
protected:
  float _intensity{ };
public:
  LightSource() = default;
  LightSource(glm::vec3 position, float intensity)
  {
    _position = position;
    _intensity = intensity;
  }
  
  void set_intensity(float intensity) { _intensity = intensity; }
  float get_intensity() const { return _intensity; }
};