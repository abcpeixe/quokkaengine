#pragma once
#include <iostream>
#include <fstream>
#include "project.h"
#include <vector>
#include <string>
#include <filesystem>
#include <nlohmann/json.hpp>

class ProjectManager {
    public:
        // TODO: remover esse construtor quebra galho
        ProjectManager();
        ~ProjectManager();

        std::vector<Project> GetAllProjects();
        bool CreateProject(std::string s);
        void CreateProject();
        void LoadProject();
        void SaveProject(int id);
        void DeleteProject(int id);

    private:
        std::vector<Project> projects;

        // NOTE: quebra galho por enquanto, pois se fechar a aplicacao o counter reseta, precisa de persistencia se quisermos usar sequencial
        int id_count;
};