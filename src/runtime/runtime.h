#pragma once
#include "core/scene.h"
#include <cstddef>

class Runtime {
public:
  void Start(const Scene &scene);
  void Run(float delta);
  void Shutdown();
  Node *runtimeScene = nullptr;
};
