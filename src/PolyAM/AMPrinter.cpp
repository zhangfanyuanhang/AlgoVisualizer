

#include "PolyAM/AMPrinter.h"
#include "PolyAM/AMPlaneSlicer.h"
#include "PolyGUI/poly_gui.h"
#include "PolyAM/AMVolume.h"


namespace polyam{
    std::unique_ptr<AMPrinter> g_printer = std::make_unique<AMPrinter>();

    AMPrinter::AMPrinter()
    {
        m_menuGUI = std::make_unique<polygui::MenuBar>();
        m_tree = std::make_unique<AMTree<AMEntity>>("AMRoot");
        m_mouseEvent = std::make_unique<polygui::MouseEvent>();
        m_currentNode = nullptr;
    }
    AMEntity* AMPrinter::addEntity(std::unique_ptr<AMEntity>& entity, const std::string& name, AMEntity* parent)
    {
        AMEntity* am_entity = nullptr;
        if(nullptr == parent){
            am_entity = m_tree->addNode(entity, name, m_tree->getRoot())->m_entity.get();
        }else{
            am_entity = m_tree->addNode(entity, name, parent->getTreeNode())->m_entity.get();
        }
       return am_entity;
    }
    void AMPrinter::clearEntity(AMEntity* parent){
        m_tree->clearNode(parent->getTreeNode());
    }
    void AMPrinter::draw(){
        m_tree->render();
        auto selected = m_tree->getSelectedNode();
        if(nullptr != m_currentNode && nullptr != m_currentNode->m_entity 
            && ALGO_TYPE::SURFACE_SLICER == m_currentNode->m_entity->getAlgoType() ){
            ;// 选择切曲面，不进行其它操作
        }else{
            m_currentNode = selected;
        }
        if(nullptr != m_currentNode){
             m_mouseEvent->run(m_currentNode);
             if(nullptr != m_currentNode->m_entity){
                m_currentNode->m_entity->draw();
             }
             m_menuGUI->draw(m_currentNode->m_entity.get());  
        }else{
            m_menuGUI->draw(nullptr);
        }
    }
    AMEntity* AMPrinter::getSelectedEntity()
    {
        return m_tree->getSelectedNode()->m_entity.get();
    }
}


