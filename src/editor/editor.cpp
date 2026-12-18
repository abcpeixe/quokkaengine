#include "editor/editor.h"
#include "imgui.h"

Editor::Editor() {
  projectManager = ProjectManager();
}

void Editor::Draw() {

  ImGuiViewport *viewport =
      ImGui::GetMainViewport(); // não confundir com o viewport da engine que
                                // vai ser criado ainda

  ImGui::SetNextWindowPos(viewport->Pos);
  ImGui::SetNextWindowSize(ImVec2(250, viewport->Size.y));

  ImGui::Begin("Projects", nullptr,
               ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                   ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);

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
    std::string saveText = "Save Project ##" + std::to_string(project.GetId());

    if (ImGui::Button(saveText.c_str())) {
      projectManager.SaveProject(project.GetId());
    };

    ImGui::Spacing();
  }

  ImGui::End();
}

Editor::~Editor() {}
