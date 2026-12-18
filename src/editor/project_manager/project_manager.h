#pragma once
#include <iostream>
#include <fstream>
#include "project.h"

class ProjectManager {
    public:
        ~ProjectManager();
        ProjectManager();

        void GetAllProjects();
        void CreateProject();
        void LoadProject();
        void SaveProject();
        int CountProjects();


}