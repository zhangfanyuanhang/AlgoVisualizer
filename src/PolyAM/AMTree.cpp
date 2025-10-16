#include "PolyAM/AMTree.h"
#include "PolyGUI/tree_view.h"


namespace polyam{

    template struct AMTreeNode<AMEntity>;
    template class AMTree<AMEntity>;

template<typename T>
    AMTree<T>::AMTree(std::string root_name)
    {
        m_root = std::make_unique<AMTreeNode<T>>();
        m_root->m_name = root_name;
        m_root->m_entity = nullptr;
        m_root->m_parent = nullptr;
        m_root->m_children.clear();

        m_view = std::make_unique<polygui::TreeView<T>>(this);
    }
    template<typename T>
    AMTree<T>::~AMTree(){

    }
    template<typename T>
    std::string AMTree<T>::getNodeLabel(AMTreeNode<T>* node){
        return node->m_name;
    }
    template<typename T>
    AMTreeNode<T>* AMTree<T>::getRoot(){
        return m_root.get();
    }
    template<typename T>
    AMTreeNode<T>* AMTree<T>::getParent( AMTreeNode<T>* node) {
            return node->m_parent;
    }
    template<typename T>
    void AMTree<T>::render()
    {
        m_view->render();

    }
    template<typename T>
    AMTreeNode<T>* AMTree<T>::getSelectedNode()
    {
        return m_view->getSelectedNode();
    }
    
    template<typename T>
    AMTreeNode<T>* AMTree<T>::addNode(std::unique_ptr<T>& entity, const std::string& name, AMTreeNode<T>* parent)
    {
        m_nodes.push_back(std::make_unique<AMTreeNode<T>>());
        std::unique_ptr<AMTreeNode<T>>& node = m_nodes.back();
        node->m_name = name;
        node->m_entity = std::move(entity);
        node->m_entity->setTreeNode(node.get());
        node->m_parent = parent;
        parent->m_children.push_back(node.get());
        
        return m_nodes.back().get();
    }

    template<typename T>
    void AMTree<T>::clearNode(AMTreeNode<T>* parent){
        if(parent == nullptr || parent->m_children.empty())
            return;
        for(auto& child : parent->m_children){
            clearNode(child);
            parent->m_children.clear();
        }
    }
}
