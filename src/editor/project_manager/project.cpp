#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

#include "project.h"

using json = nlohmann::json;

Project::Project(int n)
{
    std::string pName = "Project #" + std::to_string(n);
    name = pName;
    fps = 60;
    SCR_WIDTH = 800;
    SCR_WIDTH = 600;
    runEmbedded = true;

    std::cout << pName << " has been created.\n"; 
}

Project::Project(int n, std::string pName)
{
    name = pName;
    fps = 60;
    SCR_WIDTH = 800;
    SCR_WIDTH = 600;
    runEmbedded = true;

    std::cout << pName << " has been created.\n"; 
}

// getters
std::string Project::GetName()
{
    return name;
}

int Project::GetWidth()
{
    return SCR_WIDTH;
}

int Project::GetHeight()
{
    return SCR_HEIGHT;
}

bool Project::GetEmbedded()
{
    return runEmbedded;
}

int Project::GetFPS()
{
    return fps;
}

// setters
void Project::SetName(std::string pName)
{
    name = pName;
}

void Project::SetFPS(int f)
{
    fps = f;
}

void Project::SetWidth(int w)
{
    SCR_WIDTH = w;
}

void Project::SetHeight(int h)
{
    SCR_HEIGHT = h;
}

void Project::SetEmbedded(bool b)
{
    runEmbedded = b;
}