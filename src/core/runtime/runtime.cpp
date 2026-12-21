#include "core/runtime/runtime.h"
#include "core/input/input.h"
#include "raylib.h"

void Runtime::Start(const Scene &scene) { runtimeScene = scene.GetRoot(); }

void Runtime::BeginWindow(int width, int height, std::string title,
                          int targetFPS) {
  InitWindow(width, height, title.c_str());
  SetTargetFPS(targetFPS);
  SetExitKey(KEY_NULL);
}

void Runtime::Run(float delta) {
  input.Update();
  runtimeScene->UpdateTree(delta);
  runtimeScene->DrawTree();
  runtimeScene->InputUpdateTree(input);
};

void Runtime::Shutdown() {}
