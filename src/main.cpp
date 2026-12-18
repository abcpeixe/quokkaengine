#include "editor/editor.h"
#include "raylib.h"
#include <imgui.h>
#include <raylib.h>
#include <rlImGui.h>

int main() {

  InitWindow(800, 800, "quokka engine");
  SetTargetFPS(60);
  rlImGuiSetup(true);
  ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  Editor editor;

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(DARKGRAY);
    rlImGuiBegin();
    editor.Draw();
    rlImGuiEnd();
    EndDrawing();
  };
  CloseWindow();

  return 0;
}
