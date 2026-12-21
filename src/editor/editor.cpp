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

void Editor::Draw(float delta, Input &input, Runtime &runtime, Scene &scene,
                  Viewport &viewport) {

  if (currentProject) {
    ImGuiViewport *igViewport =
        ImGui::GetMainViewport(); // não confundir com o viewport da engine que
                                  // vai ser criado ainda

    ImGuiID dockId = ImGui::GetID("My Dockspace");
    if (ImGui::DockBuilderGetNode(dockId) == nullptr) {
      ImGui::DockBuilderAddNode(dockId, ImGuiDockNodeFlags_DockSpace);
      ImGui::DockBuilderSetNodeSize(dockId, igViewport->Size);

      ImGuiID dock_id_main = dockId;
      ImGuiID dock_id_left = 0;
      ImGuiID dock_id_left_top = 0;
      ImGuiID dock_id_left_bottom = 0;
      ImGuiID dock_id_bottom = 0;

      ImGui::DockBuilderSplitNode(dock_id_main, ImGuiDir_Left, 0.20f,
                                  &dock_id_left, &dock_id_main);
      ImGui::DockBuilderSplitNode(dock_id_left, ImGuiDir_Up, 0.50f,
                                  &dock_id_left_top, &dock_id_left_bottom);
      ImGui::DockBuilderSplitNode(dock_id_main, ImGuiDir_Down, 0.30f,
                                  &dock_id_bottom, &dock_id_main);

      ImGui::DockBuilderDockWindow("Game", dock_id_main);
      ImGui::DockBuilderDockWindow("Inspector", dock_id_left_top);
      ImGui::DockBuilderDockWindow("Scene", dock_id_left_bottom);
      ImGui::DockBuilderDockWindow("FileSystem", dock_id_bottom);
      ImGui::DockBuilderDockWindow("Terminal", dock_id_bottom);
      ImGui::DockBuilderDockWindow("Project", dock_id_bottom);

      ImGui::DockBuilderFinish(dockId);
    }
    ImGui::DockSpaceOverViewport(dockId, igViewport,
                                 ImGuiDockNodeFlags_PassthruCentralNode);

    ImGui::Begin("Inspector");
    DrawInspector(selectedNode);
    ImGui::End();

    // o jogo crasha se rodar sem embedded porque a raylib só suporta uma janela
    // por processo mas a lógica já está aqui, mais pra frente substituir por
    // opengl e sdl
    ImGui::Begin("Game");
    if (input.IsActionJustPressed("PlayGame")) {
      if (runEmbedded) {
        gameRunning = true;
        runtime.Start(scene, viewport);
      } else {
        gameRunning = true;
        runtime.BeginWindow(800, 600, projectName, 60);
      }
    }
    if (input.IsActionJustPressed("StopRuntime")) {
      if (runEmbedded) {
        gameRunning = false;
        ShowCursor();
      }
    }
    if (gameRunning) {
      if (runEmbedded) {
        ImVec2 avail = ImGui::GetWindowSize();
        RenderTexture2D texture = runtime.RunEmbedded(delta, avail.x, avail.y);
        rlImGuiImageRenderTextureFit(&texture, true);
        if (ImGui::IsWindowFocused()) {
          DisableCursor();
        }
      } else {
        runtime.Run();
      }
    }
    ImGui::End();

    ImGui::Begin("Scene");
    DrawSceneTreeNode(*openScene.root, selectedNode);
    ImGui::End();

    if (ImGui::Begin("FileSystem")) {
    };
    ImGui::End();

    if (ImGui::Begin("Terminal")) {
    };
    ImGui::End();

    if (ImGui::Begin("Project")) {
      ImGui::Checkbox("Run embedded", &runEmbedded);
    };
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
    }
    ImGui::End();
  }
}

Editor::~Editor() {}
