#pragma warning (disable: 4100 4267)

#include <Engine.h>

#include <Utility/Logger.h>
#include <Lighting/Program.h>
#include <Lighting/Raycast/Raycast.h>

bool Engine::init()
{
  Logger::message("Engine", "Initialized");

  AssetManager* am = AssetManager::inst();
  auto asset = am->load_asset("res/Models/skybox_v1.obj");
  if (!asset.has_value()) 
    return false;

  _skybox = _world.add_object(asset.value(), glm::vec3(0.f), glm::vec3(0.25f), EntityProperties { .hoverable=false, .light_affects=false }, nullptr);
 
  return true;
}

bool Engine::shutdown()
{
  Logger::message("Engine", "Shutting down gracefully...");

  return true;
}

bool Engine::draw_frame()
{
  _window.new_frame();
  _proj = glm::perspective(
    glm::radians(45.f),
    (float)_window.width() / (float)_window.height(),
    0.1f, 100.f
  );

  static Raycast* raycast = Raycast::inst();

  static Program program = Program("res/Shaders/3d.vs", "res/Shaders/3d.fs");
  static int program_id = program.get_id();
  
  program.bind();

  int u_model = glGetUniformLocation(program_id, "u_model");
  glUniformMatrix4fv(u_model, 1, GL_FALSE, glm::value_ptr(_model));
  
  int u_proj = glGetUniformLocation(program_id, "u_proj");
  glUniformMatrix4fv(u_proj, 1, GL_FALSE, glm::value_ptr(_proj));
  
  int u_view = glGetUniformLocation(program_id, "u_view");
  glUniformMatrix4fv(u_view, 1, GL_FALSE, glm::value_ptr(_view));

  int u_hovered = glGetUniformLocation(program_id, "u_hovered");

  int u_light_color = glGetUniformLocation(program_id, "u_light_color");
  glm::vec3 light_color = glm::vec3(1.f);
  glUniform3fv(u_light_color, 1, glm::value_ptr(light_color));

  int u_light_source = glGetUniformLocation(program_id, "u_light_source");
  glm::vec3 light_source = glm::vec3(5.f, 5.f, 5.f);
  glUniform3fv(u_light_source, 1, glm::value_ptr(light_source));

  if (_main_camera) {
    int u_camera_position = glGetUniformLocation(program_id, "u_camera_position");
    glUniform3fv(u_camera_position, 1, glm::value_ptr(_main_camera->get_position()));
  }

  static BaseObject* hovered_object = raycast->get_hovered_object(_window.calc_ndc());
  static unsigned int frame_count{ 0 };
  ++frame_count;
  if (frame_count % 5 == 0) {
    hovered_object = raycast->get_hovered_object(_window.calc_ndc());
  }

  ObjectTransforms transforms = {
    .u_position = glGetUniformLocation(program_id, "u_position"),
    .u_scale = glGetUniformLocation(program_id, "u_scale"),
    .u_light_affects = glGetUniformLocation(program_id, "u_light_affects"),

    .program_id=program_id
  };

  for (BaseObject* obj : _world._objects) {
    if (!obj) continue;

    glUniform1i(u_hovered, obj == hovered_object ? 1 : 0);
    obj->render(transforms);
  }

  static UI* ui = _window.get_ui_handle();

  ui->prepare_frame();
  for (auto& layer : _ui_layers) {
    layer();
  }
  ui->complete_frame();

  _window.render();
  _window.poll_events();

  return !_window.should_close();
}

void Engine::register_ui_layer(std::function<void()> function)
{
  _ui_layers.push_back(std::move(function));
}
