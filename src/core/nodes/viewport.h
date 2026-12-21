#pragma once
#include "core/nodes/node2d.h"
#include "raylib.h"

class Viewport : public Node2D {
public:
  using Node2D::Node2D;
  void StartView(int w, int h, Color bgColor);
  int width = 0;
  int height = 0;

  void Resize(int w, int h);

  Color backgroundColor = DARKGRAY;

  void BeginRenderView();
  void EndRenderView();

  void Unload();

  Texture2D GetTexture() const;

  const RenderTexture2D &GetRenderTexture() const { return renderTexture; };

private:
  RenderTexture2D renderTexture = {};

  bool initialized = false;
};
