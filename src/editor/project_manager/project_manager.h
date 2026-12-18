#pragma once
#include <iostream>
#include <fstream>
#include "project.h"
#include <vector>
#include <string>

class ProjectManager {
    public:
        // TODO: remover esse construtor quebra galho
        ProjectManager();
        ~ProjectManager();

        std::vector<Project> GetAllProjects();
        void CreateProject(std::string s);
        void CreateProject();
        void LoadProject();
        void SaveProject();
        void DeleteProject(int id);

    private:
        std::vector<Project> projects;

        // NOTE: quebra galho por enquanto, pois se fechar a aplicacao o counter reseta, precisa de persistencia se quisermos usar sequencial
        int id_count;
};