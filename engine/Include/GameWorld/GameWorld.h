#pragma once

#include "BaseObject.h"
#include <Lighting/LightSource.h>



class GameWorld
{
protected:
  std::vector<size_t> _empty_idx;
public:
  
  std::vector<BaseObject*> _objects;
  LightSource _sun = LightSource { glm::vec3(0.f, 5.f, 0.f), 10.f };

  GameWorld() = default;
  ~GameWorld()
  {
    for (auto p : _objects)
      delete[] p;
  }

  BaseObject* add_object(AssetIdentifier asset, glm::vec3 position, glm::vec3 scale = glm::vec3(1.f), EntityProperties properties = EntityProperties{ }, size_t* out_idx = nullptr)
  {
    BaseObject* object = new BaseObject(asset);
    object->_position = position;
    object->_scale = scale;
    object->_properties = properties;

    if (_empty_idx.empty())
      _objects.push_back(object);
    else {
      _objects[_empty_idx[0]] = object;
      std::erase(_empty_idx, _empty_idx[0]);
    }

    if (out_idx) *out_idx = _objects.size() - 1;
    return object;
  }

  void remove_object(size_t idx)
  {
    delete _objects[idx];
    _objects[idx] = nullptr;
    _empty_idx.push_back(idx);
  }
};