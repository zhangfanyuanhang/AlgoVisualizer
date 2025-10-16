#include "PolyAM/AMSurfaceSlicer.h"
#include "PolyAM/AMMesh.h"
#include "PolyCore/tri_mesh.h"
#include "PolyGUI/poly_gui.h"
#include "PolyUtils/poly_utils.h"
#include "PolyAM/AMPrinter.h"
#include "PolyAlgo/algo_data.h"
#include "PolyAlgo/algo_param.h"
#include "PolyGUI/AMSurfaceSlicerGui.h"
#include "PolyAlgo/surface_slicer.h"
#include "PolyAlgo/slice_param.h"
#include "PolyAM/AMLayer.h"
#include "PolyAM/MeshRegion.h"


namespace polyam {

    AMSurfaceSlicer::AMSurfaceSlicer(AMEntity* entity) : AMLayerSlicer(entity) {
        auto mesh = dynamic_cast<AMMesh*>(m_entity);
        auto tri_mesh = dynamic_cast<polycore::TriMesh*>(mesh->getMesh());
        m_slicer = std::make_unique<polyalgo::SurfaceSlicer>(tri_mesh);
        m_gui = std::make_unique<polygui::AMSurfaceSlicerGui>(entity->getName(),entity);
    }
    void AMSurfaceSlicer::show(bool isShow,int index)
    {
        m_gui->show(isShow);
    }
    void AMSurfaceSlicer::draw() 
    {
        m_gui->draw();
    }
    void AMSurfaceSlicer::run(){

        polygui::g_logger->addLog("Tree Node name:  %s \n", m_entity->getName().c_str());

        polygui::g_logger->addLog("Start SurfaceSlice \n");
    
        auto surface_slice_param = dynamic_cast<const AMSurfaceSliceParam*>(m_gui->getParam());
        int num = int(surface_slice_param->m_end_height - surface_slice_param->m_start_height)/surface_slice_param->m_thickness;
        int max_num = polyutils::getMaxBitsNum(num);
        polycore::PolyMesh* slice_mesh = static_cast<polycore::PolyMesh*>(surface_slice_param->m_surface);
        
        double distance = surface_slice_param->m_start_height;
        std::string mesh_name,layer_prefix("Layer"),region_prefix("Region"),layer_name,region_name;
        while (distance < surface_slice_param->m_end_height) {
            distance += surface_slice_param->m_thickness;
            
            if(nullptr == surface_slice_param->m_surface){
                polygui::g_logger->addLog("Surface slice mesh is nullptr \n");
                continue;
            }
           
            
             std::unique_ptr<polyalgo::SliceParam> param = std::make_unique<polyalgo::SurfaceSliceParam>(slice_mesh);
             std::unique_ptr<polyalgo::SliceData> slice_data;
             m_slicer->slice(param,slice_data);

            if(nullptr != slice_data)
            {
                layer_name = m_entity->getName() + "_" + layer_prefix  + polyutils::formatInteger(m_entity->getTreeNode()->m_children.size(),max_num);
                std::unique_ptr<AMEntity> layer = std::make_unique<AMLayer>(layer_name);
                AMEntity* layer_entity = g_printer->addEntity(layer,layer_name,m_entity);
                std::vector<std::unique_ptr<polycore::PolyGeom>> meshes;
                slice_data->getData(meshes);
                std::vector<size_t> region_indices;
                
                int region_max_num = polyutils::getMaxBitsNum(meshes.size());
                for(int i=0;i<meshes.size();i++){
                    region_name = region_prefix + polyutils::formatInteger(i,region_max_num);
                    mesh_name = layer_name + "_" + region_name;
                    auto mesh = std::unique_ptr<polycore::PolyMesh>(dynamic_cast<polycore::PolyMesh*>(meshes[i].release()));
                    std::unique_ptr<AMEntity> mesh_region = std::make_unique<MeshRegion>(mesh_name, mesh);

                    AMEntity* entity = g_printer->addEntity(mesh_region,mesh_name,layer_entity);
                }
            }
        }
        polygui::g_logger->addLog("End SurfaceSlice \n");  
 }
}