#include "core/input/input.h"
#include "core/nodes/node2d.h"
#include "core/nodes/viewport.h"
#include "core/resources/map_2d.h"
#include "raylib.h"

class RaycastingCamera : public Node2D {
public:
  Viewport *viewport = nullptr;

  using Node2D::Node2D;

  float fov = 60.0f;
  float renderDelay = 30;
  int precision = 128;

  float yShearingOffset = 0.0f;

  const Map2D *map = nullptr;

  virtual void Draw() override {
    if (!viewport)
      return;
    Vector2 resolution = {(float)viewport->width, (float)viewport->height};
    RayCasting(resolution);
  };

  virtual void InputUpdate(Input &input) override;

private:
  void RayCasting(Vector2 resolution);
};
