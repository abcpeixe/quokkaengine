#pragma once
#include <iostream>
#include <string>

class Project
{
    public:
        Project(int n);
        Project(int n, std::string pName);
        Project(std::string t, int n, int w, int h, int f, bool e);

        void SetName(std::string pName);
        void SetWidth(int w);
        void SetHeight(int h);
        void SetFPS(int f);
        void SetEmbedded(bool b);

        std::string GetName();
        int GetWidth();
        int GetHeight();
        int GetFPS();
        bool GetEmbedded();

        int GetId();

        std::string About();

    private:
        std::string name;
        int id;
        int fps;
        int SCR_WIDTH;
        int SCR_HEIGHT;
        bool runEmbedded;

};