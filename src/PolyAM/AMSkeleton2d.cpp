
#include "PolyAM/AMSkeleton2d.h"
#include "PolyAlgo/Skeleton2d.h"
#include "PolyGUI/poly_gui.h"
#include "PolyAM/PolyRegion.h"
#include "PolyAM/PolyRoute.h"
#include "PolyGui/AMSkeleton2dGui.h"
#include "PolyAlgo/skeleton_param.h"
#include "PolyAlgo/skeleton_data.h"
#include "PolyAM/AMPrinter.h"


namespace polyam{

    AMSkeleton2D::AMSkeleton2D(AMEntity* entity) : AMSkeleton(entity)
    {
        auto region = dynamic_cast<PolyRegion*>(m_entity);
        m_skeleton = std::make_unique<polyalgo::Skeleton2D>(region->getPolygon());
        m_gui = std::make_unique<polygui::AMSkeleton2DGui>(entity->getName(),entity);
    }

    void AMSkeleton2D::draw() 
    {
        m_gui->draw();
    }
    void AMSkeleton2D::show(bool isShow,int index)
    {
        m_gui->show(isShow);
    }
     void AMSkeleton2D::run() 
    {
        polygui::g_logger->addLog("Tree Node name:  %s \n", m_entity->getName().c_str());
        polygui::g_logger->addLog("Start Skeleton \n");
        
        std::string name = "Skeleton2D_";

        auto am_skeleton2d_param = dynamic_cast<const AMSkeleton2DParam*>(m_gui->getParam());
        std::unique_ptr<polyalgo::AlgoParam> skeleton_param = std::make_unique<polyalgo::Skeleton2DParam>();
        polyalgo::Skeleton2DParam* skeleton2d_param = dynamic_cast<polyalgo::Skeleton2DParam*>(skeleton_param.get());
        skeleton2d_param->m_prune_factor = am_skeleton2d_param->m_prune_factor;

        std::unique_ptr<polyalgo::AlgoData> skeleton_data = nullptr;
        m_skeleton->execute(skeleton_param,skeleton_data);
        auto skeleton2d_data = dynamic_cast<polyalgo::Skeleton2DData*>(skeleton_data.get());
        std::vector<std::unique_ptr<polycore::Polyline>> polylines;
        skeleton2d_data->getData(polylines);
        for(int i=0;i<polylines.size();i++)
        {
            std::string region_name = name + std::to_string(i);
            std::string poly_name = m_entity->getName() + "_" + region_name;

            std::unique_ptr<AMEntity> am_route = std::make_unique<PolyRoute>(poly_name, polylines[i]);
            AMEntity* entity = g_printer->addEntity(am_route,poly_name,m_entity);
        }
        polygui::g_logger->addLog("End Skeleton \n"); 
    }
    ALGO_TYPE AMSkeleton2D::getType() const 
    {
        return ALGO_TYPE::SKELETON2D;
    }
    
}