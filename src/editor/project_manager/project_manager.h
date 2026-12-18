#pragma once
#include "project.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <optional>

class ProjectManager {
public:
  // TODO: remover esse construtor quebra galho
  ProjectManager();
  ~ProjectManager();

  void SetProjectsFolder(std::string folderName);
  std::vector<Project> GetAllProjects();
  bool CreateProject(std::string s);
  void CreateProject();
  std::optional<Project> LoadProject(int id);
  void SaveProject();
  void DeleteProject(int id);
  void CleanCurrentProject();
  void ParseProjects();
  void ParseProject(std::string t, int n, int w, int h, int f, bool e);

  std::optional<Project> getCurrentProject();

  std::string projectsFolder = "";

private:
  std::vector<Project> projects;
  std::optional<Project> currentProject;

  // NOTE: quebra galho por enquanto, pois se fechar a aplicacao o counter
  // reseta, precisa de persistencia se quisermos usar sequencial
  int id_count;
};
