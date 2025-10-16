
#include "PolyAlgo/decomposition2d.h"
#include "PolyCore/poly_gon2d.h"
#include "PolyAlgo/decomposition_data.h"
#include "PolyAlgo/decomposition_param.h"


namespace polyalgo {


    Decomposition2D::Decomposition2D(const void* persistent):Decomposition(persistent)
    {
        m_skeleton = std::make_unique<Skeleton2D>(persistent);
    }
    
    void Decomposition2D::execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) 
    {
        const polycore::Polygon2D* polygon = static_cast<polycore::Polygon2D*>(m_geom);
    
        std::unique_ptr<AlgoParam> skel_param = std::make_unique<Skeleton2DParam>();
        static_cast<Skeleton2DParam*>(skel_param.get())->m_prune_factor = static_cast<Decomposition2DParam*>(param.get())->m_decomp_factor;
        
        std::vector<std::pair<size_t,size_t>> decomp_edges;
        m_skeleton->decomposition(skel_param, decomp_edges);


        std::unique_ptr<Decomposition2DData> decomp_data = std::make_unique<Decomposition2DData>();
        getDecompPolygon(const_cast<Decomposition2DData*>(decomp_data.get()),decomp_edges);
        data = std::move(decomp_data);

    }

    void Decomposition2D::setData(const void* data) 
    {

    }

    void Decomposition2D::getDecompPolygon(Decomposition2DData* decomp_data,
        const std::vector<std::pair<size_t,size_t>>& decomp_edges)
    {
    
        const polycore::Polygon2D* polygon = static_cast<polycore::Polygon2D*>(m_geom);
        const auto &contour_edges = polygon->getContourEdges();

        std::set<size_t> decomp_set;
        for (size_t i = 0; i < decomp_edges.size(); i++) {
            decomp_set.insert(decomp_edges[i].first);
            decomp_set.insert(decomp_edges[i].second); 
        }

        std::list<std::list<std::pair<size_t,size_t>>> contours;

        std::list<std::pair<size_t,size_t>> all_edges;
        for (size_t i = 0; i < contour_edges.size(); i++) {
            all_edges.push_back({contour_edges[i][0],contour_edges[i][1]}); 
        }
        while (!all_edges.empty()) {

            std::list<std::pair<size_t,size_t>> poly_deges;
            poly_deges.push_back(all_edges.front());
            all_edges.pop_front();

            while (!all_edges.empty()) { 
                if(decomp_set.find(poly_deges.back().second) == decomp_set.end())
                {
                    auto it = std::find_if(all_edges.begin(), all_edges.end(),
                    [poly_deges](const std::pair<size_t,size_t>& edge)->bool{
                        return edge.first == poly_deges.back().second;
                    });

                    if(it == all_edges.end()){
                        break;
                    }else{ 
                        poly_deges.push_back(*it);
                        all_edges.erase(it);
                    }
                }else{
                    break;
                }
            }
            while (!all_edges.empty()) { 
                if(decomp_set.find(poly_deges.front().first) == decomp_set.end())
                {
                    auto it = std::find_if(all_edges.begin(), all_edges.end(),
                    [poly_deges](const std::pair<size_t,size_t>& edge)->bool{
                        return edge.second == poly_deges.front().first;
                    });
                    if(it == all_edges.end()){
                        break;
                    }else{ 
                        poly_deges.push_front(*it);
                        all_edges.erase(it);
                    }
                }else{
                    break;
                }
            }
            contours.push_back(poly_deges);
        }


        for (size_t i = 0; i < decomp_edges.size(); i++) {
            all_edges.push_back(decomp_edges[i]);
            all_edges.push_back({decomp_edges[i].second,decomp_edges[i].first}); 
        }
        while (!all_edges.empty())
        {
            auto edge = all_edges.front();
            all_edges.pop_front();
           
            for(auto& contour:contours){
                if (edge.second == contour.front().first) {
                    contour.push_front(edge);
                    break;
                }
            }
        }

        std::vector<std::list<std::pair<size_t,size_t>>> result;
        while(!contours.empty()){
            result.push_back(contours.front());
            contours.pop_front();
            if(result.back().front().first == result.back().back().second){
                continue;
            }
            bool flag = true;
            while(flag){ 
                flag = false;
                for(auto iter = contours.begin(); iter != contours.end(); ++iter){
                    if(iter->front().first == result.back().back().second){
                        std::copy(iter->begin(), iter->end(), std::back_inserter(result.back()));
                        contours.erase(iter);
                        flag = true;
                        break;
                    } 
                }
            }
            
        }

        getDecompCountours(decomp_data,result);
    }

    void Decomposition2D::getDecompCountours(Decomposition2DData* decomp_data,
        const std::vector<std::list<std::pair<size_t,size_t>>>& contours)
    {
        const polycore::Polygon2D* polygon = static_cast<polycore::Polygon2D*>(m_geom);
        const auto &contour_points = polygon->getContourPoints2D();
        //const auto &contour_edges = polygon->getContourEdges();       
        std::copy(contour_points.begin(), contour_points.end(), std::back_inserter(decomp_data->m_vertices));
        
        decomp_data->m_plane = polygon->getPlane();
        
        //std::vector<std::vector<std::pair<size_t,size_t>>> ply_edges;
        //decomp_data->m_contours.push_back(ply_edges);

        for (auto iter = contours.begin(); iter != contours.end(); ++iter)
        {
            if(iter->empty())
                continue;
            
            decomp_data->m_contours.push_back( std::vector<std::vector<std::pair<size_t,size_t>>>());
            decomp_data->m_contours.back().push_back(std::vector<std::pair<size_t,size_t>>());
            for(auto& edge: *iter){
                // int fid =  decomp_data->m_vertices.size();
                // decomp_data->m_vertices.push_back(contour_points[edge.first]);
                // int sid =  decomp_data->m_vertices.size();
                // decomp_data->m_vertices.push_back(contour_points[edge.second]);
                // decomp_data->m_contours.back().back().push_back(std::make_pair(fid, sid));

                decomp_data->m_contours.back().back().push_back(std::make_pair(edge.first, edge.second));
            }
           
        }

    }

    void Decomposition2D::getDecompCountours(Decomposition2DData* decomp_data,
        const std::list<std::list<std::pair<size_t,size_t>>>& contours)
    {
        const polycore::Polygon2D* polygon = static_cast<polycore::Polygon2D*>(m_geom);
        const auto &contour_points = polygon->getContourPoints2D();
        //const auto &contour_edges = polygon->getContourEdges();
      
        std::copy(contour_points.begin(), contour_points.end(), std::back_inserter(decomp_data->m_vertices));
        decomp_data->m_plane = polygon->getPlane();
        
        std::vector<std::vector<std::pair<size_t,size_t>>> ply_edges;
        decomp_data->m_contours.push_back(ply_edges);

        for (auto iter = contours.begin(); iter != contours.end(); ++iter)
        {
            if(iter->empty())
                continue;

            decomp_data->m_contours.back().push_back(std::vector<std::pair<size_t,size_t>>());
            for(auto& edge: *iter){
                decomp_data->m_contours.back().back().push_back(std::make_pair(edge.first, edge.second));
            }
           
        }

    }
}