#pragma once
#include "core/nodes/viewport.h"
#include "project_manager/project.h"
#include "project_manager/project_manager.h"
#include "runtime/runtime.h"
#include <iostream>
#include <optional>
#include <ostream>
#include <raylib.h>
#include <string>

class Editor {
public:
  Editor();

  void Draw(Viewport &viewport);
  bool OpenProject(const std::string &name);
  void PlayProject() { std::cout << projectName << std::endl; };
  ~Editor();

private:
  ProjectManager projectManager;

  std::optional<Project> currentProject;

  char projectName[128] = "Project 1";
};
