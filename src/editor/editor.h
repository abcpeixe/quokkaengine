#pragma once
#include "core/input/input.h"
#include "core/nodes/node.h"
#include "core/nodes/viewport.h"
#include "core/resources/scene.h"
#include "core/runtime/runtime.h"
#include "project_manager/project.h"
#include "project_manager/project_manager.h"
#include <cstddef>
#include <fstream>
#include <iostream>
#include <optional>
#include <ostream>
#include <raylib.h>
#include <string>

class Editor {
public:
  Editor(Scene firstOpenScene);

  Scene openScene;
  Node *selectedNode = openScene.root.get();

  void Draw(float delta, Input &input, Runtime &runtime, Scene &scene,
            Viewport &viewport);
  bool OpenProject(const std::string &name);
  void PlayProject() { std::cout << projectName << std::endl; };
  ~Editor();

  bool gameRunning = false;

  Scene &GetOpenScene() { return openScene; }

private:
  bool runEmbedded = true;

  ProjectManager projectManager;

  std::optional<Project> currentProject;

  char projectName[128] = "Project 1";
};
