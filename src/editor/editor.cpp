#include "editor/editor.h"
#include "imgui.h"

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
  if (ImGui::Button("Create Project")) {
  };
  ImGui::Separator();
  ImGui::Text("Projects");
  for (const auto &project : projects) {
    if (ImGui::Button(project.c_str())) {
      currentProject = project;
    }
  }

  ImGui::End();
}

Editor::~Editor() {}
