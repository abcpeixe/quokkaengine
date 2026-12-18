#include "project_manager.h"
#include <filesystem>
#include <iostream>
#include <ostream>

using json = nlohmann::json;

// TODO: quebra galho absurdo, sai daqui id count
ProjectManager::ProjectManager() { id_count = 1; }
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

  // TODO: remover isso o mais breve possivel
  id_count++;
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
    projects.erase(projects.begin() + pPos);
  }
}

void ProjectManager::SetProjectsFolder(std::string folderName) {
  projectsFolder = folderName;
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

void ProjectManager::SaveProject(int id) {
  int pPos = -1;
  for (int i = 0; i < projects.size(); i++) {
    if (projects[i].GetId() == id) {
      pPos = i;
    }
  }

  if (pPos != -1) {
    json objToSave = {{"name", projects[pPos].GetName()},
                      {"id", projects[pPos].GetId()},
                      {"fps", projects[pPos].GetFPS()},
                      {"scr_width", projects[pPos].GetWidth()},
                      {"scr_height", projects[pPos].GetHeight()},
                      {"runEmbedded", projects[pPos].GetEmbedded()}};

    // TODO: validacao
    std::filesystem::path finalPath =
        std::filesystem::path(projectsFolder) / "settings.json";

    std::ofstream file(finalPath);
    file << objToSave;
    file.close();
  }
}
