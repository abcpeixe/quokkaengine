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
  Editor editor;
  Input input;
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
}

void RunGame() {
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
  Editor editor;
  Input input;
  runtime.Start(mainScene);
  DisableCursor();
  while (!WindowShouldClose()) {
    viewport->Resize(GetScreenWidth(), GetScreenHeight());
    input.Update();
    float delta = GetFrameTime();
    runtime.Run(delta, input);
    BeginDrawing();
    ClearBackground(DARKGRAY);

    Texture2D viewportTexture = viewport->GetRenderTexture().texture;
    Rectangle source = {0, 0, (float)viewportTexture.width,
                        -(float)viewportTexture.height};
    Rectangle dest = {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()};
    DrawTexturePro(viewportTexture, source, dest, {0, 0}, 0, WHITE);
    EndDrawing();
  };
  runtime.Shutdown();
  CloseWindow();
}

int main() {
  // RunEditor();
  RunEditor();
  return 0;
}
