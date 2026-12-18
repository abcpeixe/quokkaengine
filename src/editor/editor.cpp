#include "editor/editor.h"
#include "editor/core/file_dialog.h"
#include "imgui.h"
#include <optional>
#include <string>

Editor::Editor() { projectManager = ProjectManager(); }

void Editor::Draw() {

  ImGuiViewport *viewport =
      ImGui::GetMainViewport(); // não confundir com o viewport da engine que
                                // vai ser criado ainda

  ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

  ImGui::Begin("Projects", nullptr);

  if (projectManager.projectsFolder.empty()) {
    if (ImGui::Button("Choose the projects folder")) {
      std::optional<std::string> result = FileDialog::SelectFolder();
      if (result.has_value()) {
        projectManager.SetProjectsFolder(*result);
      }
    }; // filepicker aqui
  } else {

    ImGui::InputText("-", projectName, sizeof(projectName));

    // TODO: ajustar esse input para nao criar projeto com nome vazio
    if (ImGui::Button("Create Project")) {
      projectManager.CreateProject(projectName);
    };

    ImGui::Separator();
    ImGui::Text("Projects");
    for (Project project : projectManager.GetAllProjects()) {
      if (ImGui::Button(project.GetName().c_str())) {
        currentProject = project;
      }

      // TODO: Fazer essa conversao de forma mais facil ne :P
      std::string saveText =
          "Save Project ##" + std::to_string(project.GetId());

      if (ImGui::Button(saveText.c_str())) {
        projectManager.SaveProject(project.GetId());
      };

      ImGui::Spacing();
    }
  }

  ImGui::End();
}

Editor::~Editor() {}
