#pragma once

namespace Flakeditor
{
    class EUIProjectManager
    {   public:
        bool show = false;
        char project_path[255];
        void handleProjectManager();
    };
}