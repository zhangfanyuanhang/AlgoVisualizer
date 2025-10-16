
#pragma once

#ifndef AM_GUI_H
#define AM_GUI_H

#include <string>
#include <windows.h>

#include <filesystem>
#include <imgui/imgui.h>
#include <polyscope/polyscope.h>

namespace polygui{

    class AMGUI  {
    public:
        AMGUI() = default;
        AMGUI(const std::string& name) : m_name(name) {}
        virtual ~AMGUI() = default;
        virtual void draw() = 0;
        virtual void show(bool is_show) = 0;

    protected:
        std::string m_name;
        bool m_show = true;
    };
}

#endif // AM_GUI_H