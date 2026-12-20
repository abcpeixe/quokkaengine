#pragma once
#include "core/input/input.h"
#include "core/resources/scene.h"

class Runtime {
public:
  void Start(const Scene &scene);
  void Run(float delta, Input &input);
  void Shutdown();
  Node *runtimeScene = nullptr;
};
