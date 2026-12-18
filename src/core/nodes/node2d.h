#pragma once

#include "core/nodes/node.h"
#include <raylib.h>

class Node2D : public Node {
public:
  using Node::Node;
  Vector2 position = {0.0f, 0.0f};
  float rotation = 0.0f;
  Vector2 scale = {0.0f, 0.0f};

  Vector2 GetGlobalPosition() const;
  float GetGlobalRotation() const;

  void Translate(const Vector2 &offset) {
    position.x += offset.x;
    position.y += offset.y;
  };

  void Rotate(float radians) { rotation = rotation + radians; };

  bool visible = true;

  bool IsVisible() { return visible; }

  void Draw() override {};
  void DrawTree() override;

  void Update(float delta) override { Node::Update(delta); };
};
