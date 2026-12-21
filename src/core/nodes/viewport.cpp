#include "core/nodes/viewport.h"
#include "raylib.h"

void Viewport::StartView(int w, int h, Color bgColor) {
  backgroundColor = bgColor;
  Resize(w, h);
}

void Viewport::Resize(int w, int h) {
  if (w <= 0 || h <= 0)
    return;

  if (width == w && height == h)
    return;

  if (initialized) {
    UnloadRenderTexture(renderTexture);
  }

  renderTexture = LoadRenderTexture(w, h);

  width = w;
  height = h;
  initialized = true;
}

void Viewport::BeginRenderView() {
  if (!initialized)
    return;

  BeginTextureMode(renderTexture);
  ClearBackground(DARKGRAY);
}

void Viewport::EndRenderView() { EndTextureMode(); }

void Viewport::Unload() {
  if (!initialized)
    return;

  UnloadRenderTexture(renderTexture);

  renderTexture = {};
  width = 0;
  height = 0;
  initialized = false;
}

Texture2D Viewport::GetTexture() const { return renderTexture.texture; };
