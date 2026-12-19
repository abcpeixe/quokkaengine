#pragma once
#include "core/input/input.h"
#include <memory.h>
#include <memory>
#include <string>
#include <vector>

class Node {
public:
  std::string name;
  explicit Node(const std::string &name) : name(name) {}
  virtual ~Node() = default;

  template <typename T> T *AddChild(std::unique_ptr<T> child) {
    T *raw = child.get();
    child->parent = this;
    children.push_back(std::move(child));
    return raw;
  }

  virtual void Update(float /*delta*/) {};
  virtual void Draw() {};
  virtual void InputUpdate(Input &input) {};

  virtual void UpdateTree(float delta);
  virtual void DrawTree();
  virtual void InputUpdateTree(Input &input);

  Node *GetParent() const { return parent; }
  const std::vector<std::unique_ptr<Node>> &GetChildren() const {
    return children;
  }

private:
  Node *parent = nullptr;
  std::vector<std::unique_ptr<Node>> children;
};
