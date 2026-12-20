#include "editor/editor.h"
#include "core/input/input.h"
#include "core/nodes/node.h"
#include "core/nodes/viewport.h"
#include "core/resources/scene.h"
#include "core/runtime/runtime.h"
#include "editor/core/file_dialog.h"
#include "editor/project_manager/project_manager.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "misc/cpp/imgui_stdlib.h"
#include "raylib.h"
#include "rlImGui.h"
#include <optional>
#include <string>

using json = nlohmann::json;

Editor::Editor(Scene firstOpenScene)
    : openScene(std::move(firstOpenScene)), projectManager() {}

static void DrawInspector(Node *&selected) {
  ImGui::PushItemWidth(-1);
  ImGui::InputText(" ", &selected->name);
  ImGui::PopItemWidth();
  ImGui::Separator();
}

static void DrawSceneTreeNode(Node &node, Node *&selected) {
  const auto &children = node.GetChildren();
  bool isLeaf = children.empty();

  ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_DefaultOpen |
                             ImGuiTreeNodeFlags_OpenOnArrow |
                             ImGuiTreeNodeFlags_SpanAvailWidth;

  if (isLeaf)
    flags |= ImGuiTreeNodeFlags_Leaf;
  if (selected == &node)
    flags |= ImGuiTreeNodeFlags_Selected;

  bool opened = ImGui::TreeNodeEx(&node, flags, node.name.c_str());

  if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen())
    selected = &node;

  if (opened) {
    for (const auto &child : children)
      DrawSceneTreeNode(*child, selected);
    ImGui::TreePop();
  }
}

void Editor::Draw(Viewport &viewport, Input &input, Runtime &runtime,
                  Scene &scene) {

  if (currentProject) {
    ImGuiViewport *igViewport =
        ImGui::GetMainViewport(); // não confundir com o viewport da engine que
                                  // vai ser criado ainda

    ImGuiID dockId = ImGui::GetID("My Dockspace");
    if (ImGui::DockBuilderGetNode(dockId) == nullptr) {
      ImGui::DockBuilderAddNode(dockId, ImGuiDockNodeFlags_DockSpace);
      ImGui::DockBuilderSetNodeSize(dockId, igViewport->Size);
      ImGuiID dock_id_left = 0;
      ImGuiID dock_id_main = dockId;
      ImGui::DockBuilderSplitNode(dock_id_main, ImGuiDir_Left, 0.20f,
                                  &dock_id_left, &dock_id_main);
      ImGuiID dock_id_left_top = 0;
      ImGuiID dock_id_left_bottom = 0;
      ImGui::DockBuilderSplitNode(dock_id_left, ImGuiDir_Up, 0.50f,
                                  &dock_id_left_top, &dock_id_left_bottom);
      ImGui::DockBuilderDockWindow("Game", dock_id_main);
      ImGui::DockBuilderDockWindow("Inspector", dock_id_left_bottom);
      ImGui::DockBuilderDockWindow("Scene", dock_id_left_bottom);
      ImGui::DockBuilderFinish(dockId);
    }
    ImGui::DockSpaceOverViewport(dockId, igViewport,
                                 ImGuiDockNodeFlags_PassthruCentralNode);

    ImGui::Begin("Inspector");
    DrawInspector(selectedNode);
    ImGui::End();

    ImGui::Begin("Game");
    if (input.IsActionJustPressed("PlayGame")) {
      gameRunning = true;
      runtime.Start(scene);
    }
    if (input.IsActionJustPressed("StopRuntime")) {
      gameRunning = false;
      runtime.Shutdown();
      ShowCursor();
    }
    if (gameRunning) {
      runtime.Run(GetFrameTime(), input);
      ImVec2 avail = ImGui::GetWindowSize();
      if (avail.x > 0 && avail.y > 0) {
        viewport.Resize((int)avail.x, (int)avail.y);
        rlImGuiImageRenderTextureFit(&viewport.GetRenderTexture(), true);
      }
      if (ImGui::IsWindowFocused()) {
        DisableCursor();
      }
    }
    ImGui::End();

    ImGui::Begin("Scene");
    DrawSceneTreeNode(*openScene.root, selectedNode);
    ImGui::End();

  } else {

    ImGui::Begin("Projects", nullptr);

    std::ifstream fin;
    std::string exePath = GetApplicationDirectory();
    std::string path = exePath + "settings.cfg";
    fin.open(path.c_str());
    if (bool(fin) == true && projectManager.projectsFolder.empty()) {
      std::ifstream f(path);
      json data = json::parse(f);
      projectManager.SetProjectsFolder(data["path"].get<std::string>());
      projectManager.ParseProjects();
    }

    if (projectManager.projectsFolder.empty()) {
      if (ImGui::Button("Choose the projects folder")) {
        std::optional<std::string> result = FileDialog::SelectFolder();
        if (result.has_value()) {
          // cria settings.cfg
          json cfgObj = {{"path", *result}};
          std::ofstream file(std::filesystem::u8path(exePath) / "settings.cfg");
          file << cfgObj;
          file.close();

          projectManager.SetProjectsFolder(*result);
          projectManager.ParseProjects();
        }
      }; // filepicker aqui
    } else if (projectManager.getCurrentProject() == std::nullopt ||
               projectManager.GetAllProjects().empty()) {

      ImGui::InputText("-", projectName, sizeof(projectName));

      // TODO: ajustar esse input para nao criar projeto com nome vazio
      if (ImGui::Button("Create Project")) {
        projectManager.CreateProject(projectName);
        projectManager.SaveProject();
        currentProject = projectManager.getCurrentProject();
      };

      ImGui::Separator();
      ImGui::Text("Projects");
      for (Project project : projectManager.GetAllProjects()) {
        if (ImGui::Button(project.GetName().c_str())) {
          currentProject = project;
          projectManager.LoadProject(project.GetId());

          // std::cout << "AQUI ESTA O EDITOR ID:" << project.GetId() << "\n";
        }

        // TODO: Fazer essa conversao de forma mais facil ne :P
        // std::string saveText =
        //     "Save Project ##" + std::to_string(project.GetId());

        // if (ImGui::Button(saveText.c_str())) {
        //   projectManager.SaveProject(project.GetId());
        // };

        ImGui::Spacing();
      }
    } else {
      if (ImGui::Button("Exit Project")) {
        projectManager.CleanCurrentProject();
        currentProject = std::nullopt;
      }
      if (ImGui::Button("Save Project")) {
        projectManager.SaveProject();
      }
      if (ImGui::Button("Delete Project")) {
        int id = projectManager.getCurrentProject().value().GetId();
        projectManager.DeleteProject(id);
        // std::cout << "ID EDITOR dlte:" << id << "\n";
        projectManager.CleanCurrentProject();
        currentProject = std::nullopt;
      }
    }

    ImGui::End();
  }
}

Editor::~Editor() {}
