#pragma once

#include <Utility/Singleton.h>
#include <GameWorld/GameWorld.h>

class Selector final
  : public Singleton<Selector>
{
private:
  enum Axis: unsigned int
  {
    X, Y, Z
  };

  BaseObject* _selected_object { nullptr };
  std::vector<std::pair<BaseObject*, size_t>> _controls = std::vector<std::pair<BaseObject*, size_t>>(3, std::pair{ nullptr, 0 });
  AssetIdentifier _selector_asset{ };
public:
  void poll();
  void render_controls();

  inline void set_selected(BaseObject* object) { _selected_object = object; }
  inline BaseObject* get_selected() const { return _selected_object; }

private:
  void on_click();

  void handle_selected();
  void handle_unselected();
};