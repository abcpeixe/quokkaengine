#include "core/input/input.h"
#include "core/nodes/raycasting_camera.h"
#include "core/nodes/viewport.h"
#include "core/resources/map_2d.h"
#include "core/resources/scene.h"
#include "core/runtime/runtime.h"
#include "editor/editor.h"
#include "raylib.h"
#include <imgui.h>
#include <memory>
#include <raylib.h>
#include <rlImGui.h>
#include <string>
#include <utility>

void RunEditor() {

  // (cena hardcoded) isso aqui devia sair do main depois, já que uma cena
  // pertenceria a um jogo

  std::string base = GetApplicationDirectory();

  Map2D map = loadMapFromImage(base + "map.png");

  Scene mainScene;

  Viewport *viewport =
      mainScene.root->AddChild(std::make_unique<Viewport>("MainViewport"));
  RaycastingCamera *raycastingCamera =
      viewport->AddChild(std::make_unique<RaycastingCamera>("Camera"));

  raycastingCamera->viewport = viewport;
  raycastingCamera->map = &map;

  // ---------------------------------------------------------------
  Runtime runtime;

  InitWindow(800, 600, "quokka engine");
  SetTargetFPS(60);
  SetExitKey(KEY_NULL);
  rlImGuiSetup(true);
  ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  Editor editor(std::move(mainScene));
  Input editorInput;
  while (!WindowShouldClose()) {
    editorInput.Update();
    float delta = GetFrameTime();
    BeginDrawing();
    ClearBackground(DARKGRAY);
    rlImGuiBegin();
    editor.Draw(delta, editorInput, runtime, editor.GetOpenScene(), *viewport);
    rlImGuiEnd();
    EndDrawing();
  };
  runtime.Shutdown();
  CloseWindow();
}

int main() {
  RunEditor();
  return 0;
}
