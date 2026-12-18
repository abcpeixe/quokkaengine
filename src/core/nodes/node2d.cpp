#include "core/nodes/node2d.h"
#include "raylib.h"
#include <cmath>

Vector2 Node2D::GetGlobalPosition() const {
  auto parent2D = dynamic_cast<Node2D *>(GetParent());

  if (!parent2D)
    return position;

  float cosR = cosf(parent2D->GetGlobalRotation());
  float sinR = sinf(parent2D->GetGlobalRotation());

  return {
      parent2D->GetGlobalPosition().x + position.x * cosR - position.y * sinR,
      parent2D->GetGlobalPosition().y + position.x * sinR + position.y * cosR};
}

float Node2D::GetGlobalRotation() const {
  auto parent2D = dynamic_cast<Node2D *>(GetParent());

  if (!parent2D)
    return rotation;

  return parent2D->GetGlobalRotation() + rotation;
}

void Node2D::DrawTree() {
  if (!visible) {
    return;
  }
  Draw();

  for (const auto &child : Node2D::GetChildren()) {
    Node2D *node2d = dynamic_cast<Node2D *>(child.get());
    if (node2d != nullptr) {
      node2d->DrawTree();
    }
  }
}
