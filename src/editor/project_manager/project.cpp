#include "project.h"

Project::Project(int n)
{
    id = n;
    std::string pName = "Project #" + std::to_string(n);
    name = pName;
    fps = 60;
    SCR_WIDTH = 800;
    SCR_HEIGHT = 600;
    runEmbedded = true;

    std::cout << pName << " has been created.\n"; 
}

Project::Project(int n, std::string pName)
{
    id = n;
    name = pName;
    fps = 60;
    SCR_WIDTH = 800;
    SCR_HEIGHT = 600;
    runEmbedded = true;

    std::cout << pName << " has been created.\n"; 
}

Project::Project(std::string t, int n, int w, int h, int f, bool e)
{
    name = t;
    id = n;
    SCR_WIDTH = w;
    SCR_HEIGHT = h;
    fps = f;
    runEmbedded = e;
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

int Project::GetId()
{
    return id;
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

std::string Project::About()
{
    return "Name: " + name + "\nFps: " + std::to_string(fps) + "\n" + std::to_string(SCR_WIDTH) + "x" + std::to_string(SCR_HEIGHT) + "\nEmbedded: " + std::to_string(runEmbedded) + "\n";
}
