#pragma once
#include <iostream>
#include <ostream>
#include <raylib.h>
#include <string>
#include <vector>

class Editor {
public:
  void Draw();

  bool OpenProject(const std::string &name);
  void PlayProject() { std::cout << projectName << std::endl; };
  ~Editor();

private:
  std::vector<std::string> projects;

  std::string currentProject;

  char projectName[128] = "";
};
