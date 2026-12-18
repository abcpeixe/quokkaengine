#include "project_manager.h"

// TODO: quebra galho absurdo, sai daqui id count
ProjectManager::ProjectManager() { id_count = 1; }
ProjectManager::~ProjectManager() {}

void ProjectManager::CreateProject(std::string s)
{
    Project newProject = Project(id_count, s);
    projects.push_back(newProject);

    // TODO: remover isso o mais breve possivel
    id_count++;
}

void ProjectManager::CreateProject()
{
    Project newProject = Project(id_count);
    projects.push_back(newProject);

    // TODO: remover isso o mais breve possivel
    id_count++;
}

void ProjectManager::DeleteProject(int id)
{ 
    int pPos = -1;
    for(int i=0; i<projects.size(); i++)
    {
        if (projects[i].GetId() == id) { pPos = i; }
    }
    
    if (pPos == -1) { std::cout << "This Project doesn't exists.\n"; }
    else { projects.erase(projects.begin() + pPos); }
}

std::vector<Project> ProjectManager::GetAllProjects()
{
    for(int i=0; i<projects.size(); i++)
    {
        std::cout << projects[i].About() << "\n\n";
    }

    return projects;
}