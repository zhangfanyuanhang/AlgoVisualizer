
#pragma once

#ifndef POLYAM_AMPRINTER_H
#define POLYAM_AMPRINTER_H

#include "AMSlicer.h"
#include "AMMesh.h"
#include "PolyCore/poly_mesh.h"
#include "AMEntity.h"
#include "AMTree.h"
#include "PolyGUI/menu_bar.h"
#include "PolyGUI/mouse_event.h"

namespace polyam{

    class AMPrinter { 
        public:
        AMPrinter();
        ~AMPrinter() = default;

        void draw();
        AMEntity* addEntity(std::unique_ptr<AMEntity>& entity, const std::string& name, AMEntity* parent);
        void clearEntity(AMEntity* parent);
        AMEntity* getSelectedEntity();
    public:
        std::unique_ptr<polygui::MenuBar> m_menuGUI;
        std::unique_ptr<AMTree<AMEntity>> m_tree;
        std::unique_ptr<polygui::MouseEvent> m_mouseEvent;
        polyam::AMTreeNode<polyam::AMEntity>* m_currentNode;
    };

    extern std::unique_ptr<AMPrinter> g_printer;
}

#endif
