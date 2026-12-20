#pragma once
#include "core/input/input.h"
#include "core/nodes/viewport.h"
#include "core/resources/scene.h"
#include "core/runtime/runtime.h"
#include "project_manager/project.h"
#include "project_manager/project_manager.h"
#include <iostream>
#include <optional>
#include <ostream>
#include <raylib.h>
#include <string>

class Editor {
public:
  Editor();

  void Draw(Viewport &viewport, Input &input, Runtime &runtime, Scene &scene);
  bool OpenProject(const std::string &name);
  void PlayProject() { std::cout << projectName << std::endl; };
  ~Editor();

  bool gameRunning = false;

private:
  ProjectManager projectManager;

  std::optional<Project> currentProject;

  char projectName[128] = "Project 1";
};
