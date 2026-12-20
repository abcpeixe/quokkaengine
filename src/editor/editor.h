#pragma once
#include "core/input/input.h"
#include "core/nodes/node.h"
#include "core/nodes/viewport.h"
#include "core/resources/scene.h"
#include "core/runtime/runtime.h"
#include "project_manager/project.h"
#include "project_manager/project_manager.h"
#include <cstddef>
#include <iostream>
#include <optional>
#include <ostream>
#include <raylib.h>
#include <string>
#include <fstream>

class Editor {
public:
  Editor(Scene firstOpenScene);

  Scene openScene;
  Node *selectedNode = openScene.root.get();

  void Draw(Viewport &viewport, Input &input, Runtime &runtime, Scene &scene);
  bool OpenProject(const std::string &name);
  void PlayProject() { std::cout << projectName << std::endl; };
  ~Editor();

  bool gameRunning = false;

  Scene &GetOpenScene() { return openScene; }

private:
  ProjectManager projectManager;

  std::optional<Project> currentProject;

  char projectName[128] = "Project 1";
};
