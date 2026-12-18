#pragma once
#include "project.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

class ProjectManager {
public:
  // TODO: remover esse construtor quebra galho
  ProjectManager();
  ~ProjectManager();

  void SetProjectsFolder(std::string folderName);
  std::vector<Project> GetAllProjects();
  bool CreateProject(std::string s);
  void CreateProject();
  void LoadProject();
  void SaveProject(int id);
  void DeleteProject(int id);

  std::string projectsFolder = "";

private:
  std::vector<Project> projects;

  // NOTE: quebra galho por enquanto, pois se fechar a aplicacao o counter
  // reseta, precisa de persistencia se quisermos usar sequencial
  int id_count;
};
