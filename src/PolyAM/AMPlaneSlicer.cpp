#include "PolyAM/AMPlaneSlicer.h"
#include "PolyAlgo/plane_slicer.h"
#include "PolyAM/PolyRegion.h"
#include "PolyGUI/poly_gui.h"
#include "PolyUtils/poly_utils.h"
#include "PolyAM/AMLayer.h"
#include "PolyAM/AMPrinter.h"
#include "PolyGUI/AMPlaneSlicerGui.h"



namespace polyam {

   AMPlaneSlicer::AMPlaneSlicer(AMEntity* entity) : AMLayerSlicer(entity) {
        auto mesh = dynamic_cast<AMMesh*>(m_entity);
        auto tri_mesh = dynamic_cast<polycore::TriMesh*>(mesh->getMesh());
        m_slicer = std::make_unique<polyalgo::PlaneSlicer>(tri_mesh);
        m_gui = std::make_unique<polygui::AMPlaneSlicerGui>(entity->getName(),entity);
    }
    void AMPlaneSlicer::show(bool isShow,int index)
    {
        m_gui->show(isShow);
    }
    void AMPlaneSlicer::draw() 
    {
        m_gui->draw();
    }
 void AMPlaneSlicer::run(){

   polygui::g_logger->addLog("Tree Node name:  %s \n", m_entity->getName().c_str());

    polygui::g_logger->addLog("Start PlaneSlice \n");
    
    auto plane_slice_param = dynamic_cast<const AMPlaneSliceParam*>(m_gui->getParam());
    int num = int(plane_slice_param->m_end_height - plane_slice_param->m_start_height)/plane_slice_param->m_thickness;
    int max_num = polyutils::getMaxBitsNum(num);

    polycore::PolyPlane plane(plane_slice_param->m_origin,plane_slice_param->m_direction);
    double intercept = plane.getIntercept();
    double distance = intercept + plane_slice_param->m_start_height;
    std::string poly_name,layer_prefix("Layer"),region_prefix("Region"),layer_name,region_name;
    while (distance < plane_slice_param->m_end_height) {
        distance += plane_slice_param->m_thickness;
         polycore::PolyPlane slice_plane(plane_slice_param->m_direction,-distance);
         polygui::g_logger->addLog("Slice Plane:  %s \n", slice_plane.toString().c_str());
        std::unique_ptr<polyalgo::SliceParam> param = std::make_unique<polyalgo::PlaneSliceParam>(slice_plane);
        std::unique_ptr<polyalgo::SliceData> slice_data;
        m_slicer->slice(param,slice_data);

        if(nullptr != slice_data)
        {
            layer_name = m_entity->getName() + "_" + layer_prefix  + polyutils::formatInteger(m_entity->getTreeNode()->m_children.size(),max_num);
            std::unique_ptr<AMEntity> layer = std::make_unique<AMLayer>(layer_name);
            AMEntity* layer_entity = g_printer->addEntity(layer,layer_name,m_entity);
            std::vector<std::unique_ptr<polycore::PolyGeom>> borders;
            slice_data->getData(borders);
            std::vector<size_t> region_indices;
            
            int region_max_num = polyutils::getMaxBitsNum(borders.size());
            for(int i=0;i<borders.size();i++){
                region_name = region_prefix + polyutils::formatInteger(i,region_max_num);
                poly_name = layer_name + "_" + region_name;
                
                // Convert borders[i] from std::unique_ptr<polycore::PolyGeom> to std::unique_ptr<polycore::Polygon>
                auto polygon = std::unique_ptr<polycore::Polygon>(dynamic_cast<polycore::Polygon*>(borders[i].release()));
                std::unique_ptr<AMEntity> curve_region = std::make_unique<PolyRegion>(poly_name, polygon);
                AMEntity* entity = g_printer->addEntity(curve_region,poly_name,layer_entity);
            }
        }
    }
   polygui::g_logger->addLog("End PlaneSlice \n");  
 }


}