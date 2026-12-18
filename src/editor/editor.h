#pragma once
#include <iostream>
#include <ostream>
#include <raylib.h>
#include <string>
#include <vector>
#include "project_manager/project.h"
#include "project_manager/project_manager.h"
#include <optional>
#include <cstring>

class Editor {
public:

  Editor();

  void Draw();
  bool OpenProject(const std::string &name);
  void PlayProject() { std::cout << projectName << std::endl; };
  ~Editor();

private:
  ProjectManager projectManager;

  std::optional<Project> currentProject;

  char projectName[128] = "Project 1";
};
