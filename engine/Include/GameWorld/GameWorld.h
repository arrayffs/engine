#pragma once

#include "BaseObject.h"
#include <Lighting/LightSource.h>

class GameWorld
{
protected:
public:
  std::vector<BaseObject*> _objects;
  LightSource _sun = LightSource { glm::vec3(0.f, 5.f, 0.f), 10.f };

  GameWorld() = default;
  ~GameWorld()
  {
    for (auto p : _objects)
      delete[] p;
  }

  BaseObject* add_object(AssetIdentifier asset, glm::vec3 position, glm::vec3 scale = glm::vec3(1.f), size_t* out_idx = nullptr)
  {
    BaseObject* object = new BaseObject(asset);
    object->set_position(position);
    object->set_scale(scale);

    _objects.push_back(object);
    if (out_idx) *out_idx = _objects.size() - 1;
    return object;
  }

  void remove_object(size_t idx)
  {
    delete[] _objects[idx];
    _objects[idx] = nullptr;
  }
};