#include "PolyGUI/tree_view.h"


namespace polygui
{
    template class TreeView<polyam::AMEntity>;
    template <typename T>
    TreeView<T>::TreeView(polyam::AMTree<T>* dataSource)
        : m_dataSource(dataSource), m_selectedNode(nullptr)
    {
        // 确保数据源不为空
        IM_ASSERT(m_dataSource != nullptr);
    }
    template <typename T>
    void TreeView<T>::render()
    {
        if (!m_dataSource) return;
        // 获取并遍历所有根节点
        ImGui::Begin("AMTree View");
        drawNode(m_dataSource->getRoot());
        ImGui::End();
    }
    template <typename T>
    polyam::AMTreeNode<T>* TreeView<T>::getSelectedNode() const
    {
        return m_selectedNode;
    }
    
    // template <typename T>
    // const std::list<polyam::AMTreeNode<T>*>& TreeView<T>::getSelectedNodes() const
    // {
    //     return m_selectedNodes;
    // }
    
    template <typename T>
    void TreeView<T>::setSelectedNode(polyam::AMTreeNode<T>* node)
    {
        m_selectedNode = node;
        m_selectedNodes.clear();
        if (node) {
            m_selectedNodes.push_back(node);
        }
    }
    
    template <typename T>
    void TreeView<T>::addSelectedNode(polyam::AMTreeNode<T>* node)
    {
        if (node) {
            m_selectedNodes.push_back(node);
        }
    }
    
    template <typename T>
    void TreeView<T>::removeSelectedNode(polyam::AMTreeNode<T>* node)
    {
        if (node) {
            auto iter = std::find(m_selectedNodes.begin(), m_selectedNodes.end(), node);
            if (iter != m_selectedNodes.end()) {
                m_selectedNodes.erase(iter);
            }
        }
    }
    
    template <typename T>
    void TreeView<T>::clearSelection()
    {
        m_selectedNode = nullptr;
        m_selectedNodes.clear();
    }
    template <typename T>
    void TreeView<T>::drawNode(polyam::AMTreeNode<T>* node)
    {
        // 1. 获取节点信息
        std::string label = m_dataSource->getNodeLabel(node);
        auto children = m_dataSource->getChildren(node);
        bool is_leaf = children.empty();

        // 2. 设置 TreeNode 的标志 (Flags)
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow;// | ImGuiTreeNodeFlags_SpanAvailWidth;
        if (is_leaf)
        {
            flags |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
        }
        auto iter = std::find(m_selectedNodes.begin(), m_selectedNodes.end(), node);
        if (iter != m_selectedNodes.end())
        {
            flags |= ImGuiTreeNodeFlags_Selected;
        }

        bool is_open = false;

        // 3. 绘制 TreeNode
        // 使用节点指针作为唯一ID，这是常见且高效的做法
     
        is_open = ImGui::TreeNodeEx((void*)node, flags, "%s", label.c_str());

        // 4. 处理用户交互
        if (ImGui::IsItemClicked())
        {
            // 检查 Ctrl 键是否被按下
            bool isCtrlPressed = ImGui::GetIO().KeyCtrl;
            
            if (isCtrlPressed) {
                // Ctrl 键被按下，执行多选逻辑
                auto iter = std::find(m_selectedNodes.begin(), m_selectedNodes.end(), node);
                if (iter != m_selectedNodes.end()) {
                    // 节点已在选中列表中，移除它
                    m_selectedNodes.erase(iter);
                    // 如果这是当前选中的节点，更新 m_selectedNode
                    if (m_selectedNode == node) {
                        m_selectedNode = nullptr;
                    }
                } else {
                    // 节点不在选中列表中，添加它
                    m_selectedNodes.push_back(node);
                    // 更新当前选中节点为最新选中的节点
                    m_selectedNode = node;
                }
            } else {
                // 没有按下 Ctrl 键，使用单选逻辑
                m_selectedNode = node;
                m_selectedNodes.clear();
                m_selectedNodes.push_back(node);
            }
        }
        ImGui::SetItemAllowOverlap();
        if(nullptr != node->m_entity){
            std::string cb_name("##") ;
            cb_name += node->m_entity->getName() + "_checkbox";
            ImGui::SameLine();
            const float frame_height = ImGui::GetFrameHeight();
            const float offset_x = ImGui::GetContentRegionAvail().x - frame_height;
            ImGui::SameLine(offset_x);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(1, 1));
            ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.0f, 1.0f, 0.0f, 1.0f)); 
            ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(1.0f, 0.0f, 0.0f, 1.0f)); 
            ImGui::Checkbox(cb_name.c_str(), &node->m_isEnable);
            ImGui::PopStyleVar(); // 恢复两个修改的样式变量
            ImGui::PopStyleColor(2);

            
            // Button configuration to match checkbox size and be red
            ImGui::SameLine(); // Ensure the button is on the same line
            // Push button-specific styles
            std::string del_name("X##") ;
            del_name += node->m_entity->getName() + "_delete";
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(1, 1)); // Match checkbox padding
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(1.0f, 0.0f, 0.0f, 1.0f)); // Red background
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(1.0f, 0.3f, 0.3f, 1.0f)); // Lighter red on hover
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.8f, 0.0f, 0.0f, 1.0f)); // Darker red when active
            // Create button with size matching the checkbox frame height
            if (ImGui::Button(del_name.c_str(), ImVec2(frame_height-5.0f, frame_height-5.0f))) {
                node->m_isDeleted = true;
            }
            ImGui::PopStyleColor(3);
            ImGui::PopStyleVar(); 

        } 

        // 5. 递归绘制子节点
        if (is_open && !is_leaf)
        {
            for (polyam::AMTreeNode<T>* child : children)
            {
                drawNode(child);
            }
            ImGui::TreePop();
        }

     
    }

}