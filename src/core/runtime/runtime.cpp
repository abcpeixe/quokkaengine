#include "core/runtime/runtime.h"
#include "core/input/input.h"
#include "core/nodes/viewport.h"
#include "raylib.h"

void Runtime::Start(const Scene &scene, Viewport &viewport) {
  runtimeScene = scene.GetRoot();
  mainView = &viewport;
}

void Runtime::BeginWindow(int width, int height, std::string title,
                          int targetFPS) {
  InitWindow(width, height, title.c_str());
  SetTargetFPS(targetFPS);
  SetExitKey(KEY_NULL);
  mainView->StartView(width, height, DARKGRAY);
}

void Runtime::Run() {
  float delta = GetFrameTime();
  ClearBackground(DARKGRAY);
  input.Update();
  runtimeScene->InputUpdateTree(input);
  runtimeScene->UpdateTree(delta);
  BeginDrawing();
  runtimeScene->DrawTree();
  EndDrawing();
};

RenderTexture2D Runtime::RunEmbedded(float delta, int viewX, int viewY) {
  input.Update();
  runtimeScene->InputUpdateTree(input);
  runtimeScene->UpdateTree(delta);
  mainView->Resize(viewX, viewY);
  mainView->BeginRenderView();
  runtimeScene->DrawTree();
  mainView->EndRenderView();
  return mainView->GetRenderTexture();
}

void Runtime::Shutdown() { CloseWindow(); }
