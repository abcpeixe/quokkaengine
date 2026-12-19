#include "core/input/input.h"
#include "core/nodes/raycasting_camera.h"
#include "core/nodes/viewport.h"
#include "core/resources/map_2d.h"
#include "core/scene.h"
#include "editor/editor.h"
#include "raylib.h"
#include "runtime/runtime.h"
#include <imgui.h>
#include <memory>
#include <raylib.h>
#include <rlImGui.h>
#include <string>

int main() {

  std::string base = GetApplicationDirectory();

  Map2D map = loadMapFromImage(base + "map.png");

  Scene mainScene;

  Viewport *viewport =
      mainScene.root->AddChild(std::make_unique<Viewport>("MainViewport"));
  RaycastingCamera *raycastingCamera =
      viewport->AddChild(std::make_unique<RaycastingCamera>("Camera"));

  raycastingCamera->viewport = viewport;
  raycastingCamera->map = &map;

  Runtime runtime;

  InitWindow(800, 800, "quokka engine");
  SetTargetFPS(60);
  SetExitKey(KEY_NULL);
  rlImGuiSetup(true);
  ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  Editor editor;
  Input input;

  runtime.Start(mainScene);
  while (!WindowShouldClose()) {
    input.Update();
    float delta = GetFrameTime();
    BeginDrawing();
    ClearBackground(DARKGRAY);
    rlImGuiBegin();
    editor.Draw(*viewport, input, runtime, mainScene);
    rlImGuiEnd();
    EndDrawing();
  };
  runtime.Shutdown();
  CloseWindow();

  return 0;
}
