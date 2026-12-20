#pragma once
#include "core/input/input.h"
#include "core/resources/scene.h"

class Runtime {
public:
  Input input;
  void Start(const Scene &scene);
  void Run(float delta);
  void Shutdown();
  Node *runtimeScene = nullptr;
};
