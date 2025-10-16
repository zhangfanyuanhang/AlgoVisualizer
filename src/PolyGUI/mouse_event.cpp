
#include "PolyGUI/poly_gui.h"
#include "PolyGUI/mouse_event.h"
#include "imgui/imgui.h"  
#include "PolyAM/AMTree.h"
#include "PolyAM/AMEntity.h"

namespace polygui{

    // MouseEvent::MouseEvent(polycore::AMTreeNode<polycore::AMEntity>* node):m_node(node){
    //     m_scrollValue = -1.;
    // }
    MouseEvent::MouseEvent()
    {
        m_scrollValue=-1;
        m_info = "Current Selected: ";
    }
    void MouseEvent::run(polyam::AMTreeNode<polyam::AMEntity>* node){ 
        if(nullptr == node) return ;

        browseNode(node);

        enableNode(node);

        if(node->m_isDeleted) {
            deleteNode(node);
            auto parent = node->m_parent;
            if(nullptr != parent) {
                auto& siblings = parent->m_children;
                siblings.erase(std::remove(siblings.begin(), siblings.end(), node), siblings.end());
            }
            
        }
            
    }
    void MouseEvent::browseNode(polyam::AMTreeNode<polyam::AMEntity>* node){

        if(nullptr == node) return ;

        size_t n = node->m_children.size();
        if(0 == n) return;
        
        ImGuiIO& io = ImGui::GetIO();  
            // Check for Ctrl+Mouse Wheel  
            if (io.KeyCtrl && !io.WantCaptureMouse) { 

                if(m_scrollValue < 0)
                {
                    for (auto& child : node->m_children) { 
                        polyam::AMTree<polyam::AMEntity>::traverse(child, [](polyam::AMTreeNode<polyam::AMEntity>* node){
                            if(node->m_entity->isEnabled()){
                                node->m_entity->setEnabled(false);
                            }
                        });
                    }
                }
                                
                polyscope::state::doDefaultMouseInteraction = false;
                double yoffset = io.MouseWheel;  
                if (yoffset != 0) {  
                    // Convert scroll to numeric value  
                     m_scrollValue += yoffset; // Adjust multiplier as needed
                     if (m_scrollValue < 0)
                         m_scrollValue = 0;

                     if(n <= m_scrollValue)
                        m_scrollValue = n - 1;
                    
                    polygui::g_infos =  m_info + node->m_children[m_scrollValue]->m_name;
                    for(size_t i = 0; i < n; i++){
                        bool isEnabled = (i == m_scrollValue);
                        
                        polyam::AMTree<polyam::AMEntity>::traverse( node->m_children[i], [isEnabled](polyam::AMTreeNode<polyam::AMEntity>* node){
                        if(node->m_entity->isEnabled() != isEnabled){
                            node->m_entity->setEnabled(isEnabled);
                        }
                    });
                    }
                    
                }  
            }else{
                polygui::g_infos.clear();
                if(false == polyscope::state::doDefaultMouseInteraction)
                {
                    polyscope::state::doDefaultMouseInteraction = true;
                    m_scrollValue = -1;
                     for (auto& child : node->m_children) {
                        polyam::AMTree<polyam::AMEntity>::traverse(child, [](polyam::AMTreeNode<polyam::AMEntity>* node){
                            if(!node->m_entity->isEnabled()){
                                node->m_entity->setEnabled(true);
                            }
                        });
                    }
                }
            } 
    }

    void MouseEvent::enableNode(polyam::AMTreeNode<polyam::AMEntity>* node)
    {
        if(nullptr == node->m_entity) return;
       
        node->m_entity->setEnabled(node->m_isEnable);
        if(node->m_entity->getType() == polyam::ENTITY_TYPE::AM_LAYER){
            for(auto& child : node->m_children){
                child->m_entity->setEnabled(node->m_isEnable);
            }
        }
    }
    void MouseEvent::deleteNode(polyam::AMTreeNode<polyam::AMEntity>* node)
    {
        for(auto& child : node->m_children){
            deleteNode(child);
        }
        node->m_children.clear();
        node->m_entity->remove();
        
    }
}