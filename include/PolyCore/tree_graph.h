#ifndef TREEGRAPH_H
#define TREEGRAPH_H

#include <vector>

namespace polycore {
    class TreeNode {
    public:
        TreeNode* parent;
        std::vector<TreeNode*> children;
        void* data;
    };

    class TreeGraph {
    public:
        TreeNode* tree;
        void* graph;
    };
}  // namespace polycore

#endif // TREEGRAPH_H