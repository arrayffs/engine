#include "AssetPicker.h"

#include <Engine.h>
#include <imgui.h>
#include <filesystem>

namespace editor::ui::widgets
{
  typedef std::string FileName;
  typedef std::string FilePath;
  typedef std::pair<FileName, FilePath> FileDescriptor;

  void discover_assets(std::vector<FileDescriptor>& asset_list, const std::filesystem::path& root)
  {
    for (const auto& dir_entry : std::filesystem::recursive_directory_iterator{ root })
      if (!dir_entry.is_directory() && dir_entry.path().extension().string() == ".obj")
        asset_list.push_back({ dir_entry.path().stem().string(), dir_entry.path().string() });
  }

  void asset_picker(bool* open)
  {
    ImGui::Begin("AssetPicker", open);
    
    static Engine* engine = Engine::inst();
    static AssetManager* asset_manager = AssetManager::inst();
    static GameWorld* game_world = engine->get_gameworld_instance();
    
    static std::vector<std::pair<std::string, std::string>> known_asset_paths{ };

    if (ImGui::Button("Add Asset")) {
      known_asset_paths = {};
      discover_assets(known_asset_paths, "res/Models/");

      ImGui::OpenPopup("Add Asset");
    }

    if (ImGui::BeginPopup("Add Asset")) {
      ImGui::Text("Available Assets (%i): ", known_asset_paths.size());
      for (auto& path: known_asset_paths)
      if (ImGui::Button(path.first.c_str())) {
        asset_manager->load_asset(path.second);
        ImGui::CloseCurrentPopup();
      }

      ImGui::EndPopup();
    }

    ImGui::Separator();
    ImGui::Text("Loaded Assets:");
    auto assets = asset_manager->get_loaded();
    for (auto& asset : assets) {
      constexpr size_t asset_prefix_len = 11;     // res/Models/
      constexpr size_t asset_suffix_len = 4;      // .obj

      if (ImGui::Button(asset.first.substr(asset_prefix_len, asset.first.size() - asset_prefix_len - asset_suffix_len).c_str())) {
        game_world->add_object(asset.second, { 0.f, 0.f, 0.f });
      }
    }
    
    ImGui::End();
  }

} // !namespace editor::ui::widgets