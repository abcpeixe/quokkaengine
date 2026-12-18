#include "editor/editor.h"
#include "core/nodes/viewport.h"
#include "editor/core/file_dialog.h"
#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"
#include <optional>
#include <string>

Editor::Editor() { projectManager = ProjectManager(); }

void Editor::Draw(Viewport &viewport) {

  ImGuiViewport *igViewport =
      ImGui::GetMainViewport(); // não confundir com o viewport da engine que
                                // vai ser criado ainda

  ImGuiID dockId = ImGui::DockSpaceOverViewport(
      0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

  ImGui::Begin("Projects", nullptr);

  if (projectManager.projectsFolder.empty()) {
    if (ImGui::Button("Choose the projects folder")) {
      std::optional<std::string> result = FileDialog::SelectFolder();
      if (result.has_value()) {
        projectManager.SetProjectsFolder(*result);
        projectManager.ParseProjects();
      }
    }; // filepicker aqui
  } else if(projectManager.getCurrentProject()==std::nullopt || projectManager.GetAllProjects().empty()) {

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
    if(ImGui::Button("Exit Project"))
    {
      projectManager.CleanCurrentProject();
      currentProject = std::nullopt;
    } if(ImGui::Button("Save Project"))
    {
      projectManager.SaveProject();
    } if(ImGui::Button("Delete Project"))
    {
      int id = projectManager.getCurrentProject().value().GetId();
      projectManager.DeleteProject(id);
      // std::cout << "ID EDITOR dlte:" << id << "\n";
      projectManager.CleanCurrentProject();
      currentProject = std::nullopt;
    }
  }

  ImGui::End();

  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
  ImGui::SetNextWindowDockID(dockId, ImGuiCond_FirstUseEver);
  ImGui::Begin("Game");

  ImVec2 avail = ImGui::GetContentRegionAvail();
  if (avail.x > 0 && avail.y > 0) {
    viewport.Resize((int)avail.x, (int)avail.y);
    rlImGuiImageRenderTextureFit(&viewport.GetRenderTexture(), true);
  }
  ImGui::End();
  ImGui::PopStyleVar();
}

Editor::~Editor() {}
