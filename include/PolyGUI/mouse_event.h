
#pragma once 

#ifndef POLYGUI_MOUSE_EVENT_H
#define POLYGUI_MOUSE_EVENT_H

#include "polyscope/polyscope.h"



namespace polyam{
    template<typename T>
    class AMTreeNode;

    class AMEntity;

}

namespace polygui{

    class MouseEvent{
        public:
        //MouseEvent(polycore::AMTreeNode<polycore::AMEntity>* node):m_node(node){m_scrollValue=-1;};
         MouseEvent();
        ~MouseEvent() = default;

        void run( polyam::AMTreeNode<polyam::AMEntity>* node);

    private:
        void browseNode(polyam::AMTreeNode<polyam::AMEntity>* node);
        void enableNode(polyam::AMTreeNode<polyam::AMEntity>* node);
        void deleteNode(polyam::AMTreeNode<polyam::AMEntity>* node);
    private:
        // polycore::AMTreeNode<polycore::AMEntity>* m_node;
        float m_scrollValue;
        std::string m_info;
    };
   
}

#endif