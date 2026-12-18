#include "project_manager.h"
#include <filesystem>
#include <iostream>
#include <ostream>

using json = nlohmann::json;

// TODO: quebra galho absurdo, sai daqui id count
ProjectManager::ProjectManager() {
   id_count = 1;
}
ProjectManager::~ProjectManager() {}

bool ProjectManager::CreateProject(std::string s) {
  bool canBeCreated = true;
  if (projectsFolder.empty()) {
    canBeCreated = false;
    std::cout << "Set projects folder first!" << std::endl;
  };

  for (int i = 0; i < projects.size(); i++) {
    if (s == projects[i].GetName()) {
      canBeCreated = false;
    } // comentar oq isso faz
  }

  if (canBeCreated == true) {
    Project newProject = Project(id_count, s);
    projects.push_back(newProject);

    std::filesystem::create_directory(std::filesystem::path(projectsFolder) / newProject.GetName());

    LoadProject(newProject.GetId());

  } else {
    return false;
  }

  // TODO: remover isso o mais breve possivel
  id_count++;
  return true;
}

void ProjectManager::CreateProject() {
  Project newProject = Project(id_count);
  projects.push_back(newProject);

  std::filesystem::create_directory(std::filesystem::path(projectsFolder) / newProject.GetName());

  LoadProject(newProject.GetId());

  // TODO: remover isso o mais breve possivel
  id_count++;
}

//Project::Project(std::string t, int n, int w, int h, int f, bool e)
void ProjectManager::ParseProject(std::string t, int n, int w, int h, int f, bool e) {
  Project nP = Project(t, n, w, h, f, e);
  projects.push_back(nP);
  id_count++;
}

void ProjectManager::ParseProjects() {
  for(auto const& dir_entry : std::filesystem::directory_iterator{projectsFolder})
   {
    std::filesystem::path fPath =
      std::filesystem::path(projectsFolder) / dir_entry / "project.json";
    std::cout << fPath;
    std::ifstream f(fPath);
    json data = json::parse(f);
    ParseProject(data["name"].get<std::string>(), data["id"].get<int>(), data["scr_width"].get<int>(), data["scr_height"].get<int>(), data["fps"].get<int>(), data["runEmbedded"].get<bool>());
   }
}

void ProjectManager::DeleteProject(int id) {
  int pPos = -1;
  for (int i = 0; i < projects.size(); i++) {
    if (projects[i].GetId() == id) {
      pPos = i;
    }
  }

  if (pPos == -1) {
    std::cout << "This Project doesn't exists.\n";
  } else {
    std::filesystem::remove_all(std::filesystem::path(projectsFolder) / projects[pPos].GetName());
    std::cout << projects[pPos].GetName() << "\n";
    projects.erase(projects.begin() + pPos);
  }
}

std::optional<Project> ProjectManager::getCurrentProject() {
  if (currentProject) { return currentProject; }
  else { return std::nullopt; }
}

std::optional<Project> ProjectManager::LoadProject(int id) {
  int pPos = -1;
  for (int i = 0; i < projects.size(); i++) {
    if (projects[i].GetId() == id) {
      pPos = i;
    }
  }

  if (pPos != -1) {
    currentProject = projects[pPos];
    return projects[pPos];
  }
  return std::nullopt;
}

void ProjectManager::SetProjectsFolder(std::string folderName) {
  projectsFolder = folderName;
}

void ProjectManager::CleanCurrentProject()
{
  currentProject = std::nullopt;
}

std::vector<Project> ProjectManager::GetAllProjects()

{
  // NOTE: isso aqui printa de um em um para validar se existem ou nao
  // for(int i=0; i<projects.size(); i++)
  // {
  //     std::cout << projects[i].About() << "\n\n";
  // }

  return projects;
}

void ProjectManager::SaveProject() {
  if(currentProject.has_value())
  {
      json objToSave = {{"name", currentProject.value().GetName()},
                    {"id", currentProject.value().GetId()},
                    {"fps", currentProject.value().GetFPS()},
                    {"scr_width", currentProject.value().GetWidth()},
                    {"scr_height", currentProject.value().GetHeight()},
                    {"runEmbedded", currentProject.value().GetEmbedded()}};

  // TODO: validacao
  std::filesystem::path finalPath =
      std::filesystem::path(projectsFolder) / currentProject.value().GetName() / "project.json";

  std::ofstream file(finalPath);
  file << objToSave;
  file.close();

  }
}
