#pragma once
#include "core/input/input.h"
#include "core/resources/scene.h"
#include <string>

class Runtime {
public:
  Input input;
  void Start(const Scene &scene);
  void BeginWindow(int width, int height, std::string title, int targetFPS);
  void Run(float delta);
  void Shutdown();
  Node *runtimeScene = nullptr;
};
