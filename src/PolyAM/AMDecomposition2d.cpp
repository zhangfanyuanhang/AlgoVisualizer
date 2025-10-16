
#include "PolyAM/AMDecomposition2d.h"
#include "PolyGUI/AMDecomposition2dGui.h"
#include "PolyGUI/poly_gui.h"
#include "PolyAM/PolyRegion.h"
#include "PolyAM/AMPrinter.h"
#include "PolyAM/AMParameter.h"
#include "PolyAlgo/decomposition_param.h"
#include "PolyAlgo/decomposition_data.h"



namespace polyam{

    AMDecomposition2D::AMDecomposition2D(AMEntity* entity) : AMDecomposition(entity)
    {
        auto region = dynamic_cast<PolyRegion*>(m_entity);
        m_decomposition = std::make_unique<polyalgo::Decomposition2D>(region->getPolygon());
        m_gui = std::make_unique<polygui::AMDecomposition2DGui>(entity->getName(),entity);
    }

    void AMDecomposition2D::draw() 
    {
        m_gui->draw();
    }
    void AMDecomposition2D::show(bool isShow,int index)
    {
        m_gui->show(isShow);
    }
     void AMDecomposition2D::run() 
    {
        std::string name = "Decomposition2D_";

        polygui::g_logger->addLog("Tree Node name:  %s \n", m_entity->getName().c_str());
        polygui::g_logger->addLog("Start Decoposition. \n");
            
        std::unique_ptr<polyalgo::AlgoParam> decomp_param = std::make_unique<polyalgo::Decomposition2DParam>();
        polyalgo::Decomposition2DParam* decomp2d_param = dynamic_cast<polyalgo::Decomposition2DParam*>(decomp_param.get());
        auto am_decomp2d_param = dynamic_cast<const AMDecomposition2DParam*>(m_gui->getParam());
        decomp2d_param->m_decomp_factor = am_decomp2d_param->m_decomp_factor;

        std::unique_ptr<polyalgo::AlgoData> decomp_data = nullptr;
        m_decomposition->execute(decomp_param,decomp_data);
        auto decomp2d_data = dynamic_cast<polyalgo::Decomposition2DData*>(decomp_data.get());
        std::vector<std::unique_ptr<polycore::Polygon>> polygons;
        decomp2d_data->getData(polygons);
        for(int i=0;i<polygons.size();i++)
        {
            std::string region_name = name + std::to_string(i);
            std::string poly_name = m_entity->getName() + "_" + region_name;

            std::unique_ptr<AMEntity> am_region = std::make_unique<PolyRegion>(poly_name, polygons[i]);
            AMEntity* entity = g_printer->addEntity(am_region,region_name,m_entity);
        }
         polygui::g_logger->addLog("End Decoposition. \n"); 
    }
    ALGO_TYPE AMDecomposition2D::getType() const 
    {
        return ALGO_TYPE::DECOMPOSITION2D;
    }
    
}