
#pragma once

# ifndef PolyGUI_MENUBAR_H
# define PolyGUI_MENUBAR_H

#include <string>
#include <windows.h>
#include <filesystem>
#include <imgui/imgui.h>
#include "am_gui.h"


namespace polyam {
    class AMEntity;
}

namespace polygui {

class MenuBar :public AMGUI
{
public:
    MenuBar() = default;
    ~MenuBar() override = default;
    void draw() override;
    void show(bool is_show) override;
    void draw(polyam::AMEntity* entity);
private:
     bool m_showPolyscope = false;
     bool m_showStructure = false;
     bool m_showSurfaceOffset = false;
    // Create the ImGui menu bar
    void createImGuiMenuBar();
    void createAlgoMenuItems(polyam::AMEntity* entity);
};

} // namespace polygui

# endif // PolyGUI_MENUBAR_H