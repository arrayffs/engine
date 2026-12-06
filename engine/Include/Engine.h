#ifndef _ENGINE_H_
#define _ENGINE_H_

#include <Utility/Singleton.h>
#include <Asset/AssetManager.h>
#include <GameWorld/GameWorld.h>
#include <Window/Window.h>
#include <Utility/Logger.h>
#include <CorePlugin/Camera/Camera.h>

#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include <utility>

class Engine
  : public Singleton<Engine>
{
protected:
  bool _running { false };
  AssetManager* _asset_manager  { AssetManager::inst() };
  Window _window  { };
  GameWorld _world  { };
  Camera* _main_camera { nullptr };
  BaseObject* _skybox{ nullptr };

  glm::mat4 _model = glm::mat4(1.f);
  glm::mat4 _view = glm::lookAt(
    glm::vec3(2.f, 2.f, 2.f),
    glm::vec3(0.f, 0.f, 0.f),
    glm::vec3(0.f, 1.f, 0.f)
  );

  glm::mat4 _proj = glm::perspective(glm::radians(45.f), 16.f / 9.f, 0.1f, 100.f);
  std::vector<std::function<void()>> _ui_layers{ };

public:
  glm::mat4& get_model()  { return _model; }
  glm::mat4& get_view()   { return _view; }
  const glm::mat4& get_proj()   const { return _proj; }
  glm::mat4 get_inverse_view_proj() { return glm::inverse(get_proj() * get_view()); }
  
  Window* get_window_instance() { return &_window; }
  GameWorld* get_gameworld_instance() { return &_world; }

  void set_main_camera(Camera* camera) {
    _main_camera = camera;
  }

  void set_view(const glm::mat4& view) { _view = view; }
  void set_proj(const glm::mat4& proj) { _proj = proj; }

  bool init();
  bool shutdown();

  bool draw_frame();

  void register_ui_layer(std::function<void()> function);
};

#endif // !_ENGINE_H_