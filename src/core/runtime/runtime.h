#pragma once
#include "core/input/input.h"
#include "core/nodes/viewport.h"
#include "core/resources/scene.h"
#include "raylib.h"
#include <string>

class Runtime {
public:
  Input input;
  void Start(const Scene &scene, Viewport &viewport);
  void BeginWindow(int width, int height, std::string title, int targetFPS);
  void Run();
  RenderTexture2D RunEmbedded(float delta, int viewX, int viewY);
  void Shutdown();
  Node *runtimeScene = nullptr;
  Viewport *mainView = nullptr;
};
