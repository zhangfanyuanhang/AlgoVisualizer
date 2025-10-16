
#pragma once

#ifndef POLYGUI_LOG_GUI_H
#define POLYGUI_LOG_GUI_H

#include "imgui/imgui.h"
#include <mutex>
#include <vector>
#include <chrono>
#include <string>

namespace polygui{

    class LogGUI{
    public:
        LogGUI();
        ~LogGUI();

        void addLog(const char* fmt, ...) IM_FMTARGS(2);
        void draw(const char* title, bool* p_open = NULL);
    private:

         void clear();

         
        ImGuiTextBuffer     m_Buf;
        ImGuiTextFilter    m_Filter;
        ImVector<int>      m_LineOffsets; // Index to lines offset. We maintain this with AddLog() calls.
        bool               m_AutoScroll;  // Keep scrolling if already at the bottom.

       
       
    };
}


#endif
