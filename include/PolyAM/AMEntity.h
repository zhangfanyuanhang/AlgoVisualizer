#pragma once

#ifndef POLYAM_AMENTITY_H
#define POLYAM_AMENTITY_H

#include <string>
#include <map>
#include <any>
#include "PolyGUI/AMEntityGui.h"
#include "PolyGUI/algo_gui.h"
#include "AMUtils.h"
#include "AMAlgo.h"


namespace polyam {

    template<typename T>
    class AMTreeNode;

    class AMEntity {
    public:
        AMEntity(std::string name);
        virtual ~AMEntity() = default;
    
        virtual std::string getName() const {return m_name;};

        virtual void setProperty(const std::string& name, const std::any& value);
        virtual std::any getProperty(const std::string& name);
       
        virtual void regesterAlgo(ALGO_TYPE algo_type) = 0;
        virtual void setTreeNode(AMTreeNode<AMEntity>* node){m_node=node;};
        virtual  AMTreeNode<AMEntity>* getTreeNode(){return m_node;};
        
        virtual ENTITY_TYPE getType() = 0;
        virtual ALGO_TYPE getAlgoType();
        virtual void setEnabled(bool enable) = 0;
        virtual bool isEnabled() = 0;
        virtual void remove() = 0;
        void run() {if(nullptr!=m_algo) m_algo->run();};
        void draw();
    protected:
        std::string m_name;
        std::map<std::string, std::any> m_properties;
        std::unique_ptr<polygui::AMEntityGui> m_gui;
        AMTreeNode<AMEntity>* m_node = nullptr;
        std::unique_ptr<AMAlgo> m_algo;

        // std::unique_ptr<polygui::MouseEvent> m_mouseEvent;

    };
}  // namespace polycore

#endif // AM_PRINT_H