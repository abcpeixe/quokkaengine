#include "core/runtime/runtime.h"
#include "core/input/input.h"

void Runtime::Start(const Scene &scene) { runtimeScene = scene.GetRoot(); }

void Runtime::Run(float delta, Input &input) {
  runtimeScene->UpdateTree(delta);
  runtimeScene->DrawTree();
  runtimeScene->InputUpdateTree(input);
};

void Runtime::Shutdown() {}
