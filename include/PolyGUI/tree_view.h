#pragma once

#ifndef POLYGUI_TREE_VIEW_H
#define POLYGUI_TREE_VIEW_H

#include "imgui/imgui.h"
#include "PolyAM/AMTree.h"
#include <set>

namespace polygui{
    template <typename T>
    class TreeView
    {
    public:
        // 构造函数需要一个数据源
        TreeView(polyam::AMTree<T>* dataSource);

        // 在 ImGui 窗口中渲染整个树
        void render();

        // 获取当前选中的节点，如果没有则返回 nullptr
        polyam::AMTreeNode<T>* getSelectedNode() const;

        // 获取所有选中的节点
        const std::list<polyam::AMTreeNode<T>*>& getSelectedNodes() const {return m_selectedNodes;};

        // 以编程方式设置选中的节点（单选）
        void setSelectedNode(polyam::AMTreeNode<T>* node);

        // 以编程方式添加选中的节点（多选）
        void addSelectedNode(polyam::AMTreeNode<T>* node);

        // 以编程方式移除选中的节点
        void removeSelectedNode(polyam::AMTreeNode<T>* node);

        // 清除选择
        void clearSelection();

    private:
        // 递归函数，用于绘制每个节点及其子节点
        void drawNode(polyam::AMTreeNode<T>* node);

        polyam::AMTree<T>* m_dataSource; // 指向数据源
        polyam::AMTreeNode<T>* m_selectedNode;   
        std::list<polyam::AMTreeNode<T>*> m_selectedNodes; // 多选支持
        
        
        };

}
#endif