
#include "PolyAM/AMSurfaceOffset.h"
#include "PolyGUI/AMSurfaceOffsetGui.h"
#include "PolyAlgo/surface_offset.h"
#include "PolyAM/AMMesh.h"
#include "PolyCore/tri_mesh.h"
#include "PolyGUI/poly_gui.h"
#include "PolyUtils/poly_utils.h"
#include "PolyAM/AMPrinter.h"
#include "PolyAlgo/algo_data.h"
#include "PolyAlgo/algo_param.h"




namespace polyam {

    AMSurfaceOffset::AMSurfaceOffset(AMEntity* entity) : AMOffset(entity)
    {
        auto mesh = dynamic_cast<AMMesh*>(m_entity);
        //auto tri_mesh = dynamic_cast<TriMesh*>(mesh->getMesh());
        m_offset = std::make_unique<polyalgo::SurfaceOffset>(mesh->getMesh());
        m_gui = std::make_unique<polygui::AMSurfaceOffsetGui>(entity->getName(),entity);
    }

    void AMSurfaceOffset::draw() 
    {
        m_gui->draw();
    }
    void AMSurfaceOffset::show(bool isShow,int index)
    {
        m_gui->show(isShow);
    }
     void AMSurfaceOffset::run() 
    {
        polygui::g_logger->addLog("Tree Node name:  %s \n", m_entity->getName().c_str());

            polygui::g_logger->addLog("Start SurfaceOffset \n");
            
            auto am_offset_param = dynamic_cast<const AMSurfaceOffsetParam*>(m_gui->getParam());
            double distance = am_offset_param->m_start_height;
            std::unique_ptr<polyalgo::AlgoParam> offset_param = std::make_unique<polyalgo::SurfaceOffsetParam>(distance);
            polyalgo::SurfaceOffsetParam* surface_offset_param = dynamic_cast<polyalgo::SurfaceOffsetParam*>(offset_param.get());
            surface_offset_param->m_voxel_size = am_offset_param->m_voxel_size;
            surface_offset_param->m_band_width = am_offset_param->m_band_width;

            while (distance < am_offset_param->m_end_height) {
                distance += am_offset_param->m_offset_step;
                surface_offset_param->m_offset = distance;
                std::unique_ptr<polyalgo::AlgoData> offset_data = nullptr;
                m_offset->execute(offset_param,offset_data);
                if(nullptr != offset_data)
                {
                    auto tmp_data = dynamic_cast<polyalgo::SurfaceOffsetData*>(offset_data.get());
                    std::unique_ptr<polycore::PolyMesh> positive_mesh,negative_mesh;
                    tmp_data->getData(positive_mesh,negative_mesh);
                    if(nullptr == positive_mesh)
                    {
                        polygui::g_logger->addLog("offset data is nullptr \n");
                        continue;

                    }else{
                        std::unique_ptr<AMEntity> am_mesh = std::make_unique<AMMesh>(positive_mesh->getName(), positive_mesh);
                        AMEntity* entity = g_printer->addEntity(am_mesh,am_mesh->getName(),m_entity);
                    }
                    if(nullptr != negative_mesh)
                    {
                        std::unique_ptr<AMEntity> am_mesh = std::make_unique<AMMesh>(negative_mesh->getName(), negative_mesh);
                        AMEntity* entity = g_printer->addEntity(am_mesh,am_mesh->getName(),m_entity);
                    }
                                        
                }
            }
        polygui::g_logger->addLog("End SurfaceOffset \n"); 
    }
    ALGO_TYPE AMSurfaceOffset::getType() const 
    {
        return ALGO_TYPE::SURTACE_OFFSET;
    }

}