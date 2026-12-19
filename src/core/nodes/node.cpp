#include "node.h"
#include "core/input/input.h"
#include <memory>

void Node::UpdateTree(float delta) {
  Update(delta);

  for (const auto &child : children) {
    child->UpdateTree(delta);
  }
}

void Node::DrawTree() {
  Draw();

  for (const auto &child : children) {
    child->DrawTree();
  }
}

void Node::InputUpdateTree(Input &input) {
  InputUpdate(input);

  for (const auto &child : children) {
    child->InputUpdateTree(input);
  }
}
