#include "runtime/runtime.h"
#include "raylib.h"

void Runtime::Start(const Scene &scene) { runtimeScene = scene.GetRoot(); }

void Runtime::Run(float delta) {
  runtimeScene->UpdateTree(delta);
  runtimeScene->DrawTree();
};

void Runtime::Shutdown() {}
