#pragma once

#include <vector>
#include <memory>
#include <unordered_map>

#include <Utility/Singleton.h>
#include "Material.h"

class MaterialVendor final
  : public Singleton<MaterialVendor>
{
protected:
  std::unordered_map<UNIQUE_MAT_ID, std::unique_ptr<Material>> _mats;

public:

  std::optional<UNIQUE_MAT_ID> load_asset(aiMaterial* mat)
  {
    UNIQUE_MAT_ID hash = Material::generate_hash(mat);
    //if (auto it = _loaded.find(asset_name); it != _loaded.end())
    //  return it->second;


    Material material = Material(mat);
    if (!material.is_valid())
      return std::nullopt;

    _mats.push_back(std::make_unique<Material>(std::move(material)));
    return _loaded[material._id] = _assets.size() - 1;
  }
};
