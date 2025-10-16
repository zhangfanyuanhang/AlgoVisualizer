#pragma once

#ifndef POLYAM_AMTREE_H
#define POLYAM_AMTREE_H

#include <vector>
#include <memory>
#include "AMentity.h"


namespace polygui {
    template <typename T>
    class TreeView;
}

namespace polyam
{ 
    template <typename T>
    struct AMTreeNode
    {
        std::string m_name;
        std::unique_ptr<T> m_entity;
        AMTreeNode<T>* m_parent;
        std::vector<AMTreeNode<T>*> m_children;

        bool m_isEnable = true;
        bool m_isDeleted = false;
        
    };

    template <typename T>
    class AMTree 
    {
    
    public:
        AMTree(std::string root_name);
        ~AMTree();

        void render();
        AMTreeNode<T>* getSelectedNode();
        const std::list<AMTreeNode<T>*>& getSelectedNodes() const
        {
            return m_view->getSelectedNodes();
        }
       

        std::string getNodeLabel(AMTreeNode<T>* node);
        AMTreeNode<T>* getRoot();
        AMTreeNode<T>* getParent( AMTreeNode<T>* node);
        std::vector<AMTreeNode<T>*> getChildren( AMTreeNode<T>* node){return node->m_children;}  ;
        AMTreeNode<T>* addNode(std::unique_ptr<T>& entity, const std::string& name, AMTreeNode<T>* parent);
        void clearNode(AMTreeNode<T>* parent);
        static void traverse(AMTreeNode<T>* node,std::function<void(AMTreeNode<T>*)> func)
        {
            if (node == nullptr) return;
            func(node);
            for (auto& child : node->m_children) {
                traverse(child, func);
            }
        }
    private:
        std::unique_ptr<AMTreeNode<T>> m_root;
        std::vector<std::unique_ptr<AMTreeNode<T>>> m_nodes;
        std::unique_ptr<polygui::TreeView<T>> m_view;
         
    };

}


#endif