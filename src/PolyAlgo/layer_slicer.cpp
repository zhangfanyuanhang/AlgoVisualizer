#include "PolyAlgo/layer_slicer.h"


namespace polyalgo {
    // LayerSlicer::LayerSlicer(): Slicer() {
    // }

    void LayerSlicer::spliteContourWithPlane(
    std::vector<std::tuple<std::vector<polycore::Point3d>,
    std::vector<std::vector<size_t>>,
    std::vector<polycore::Point3d>>>& new_contours)
    {
        connectContourEdges();

        polycore::PolyPlane& plane = computePlane();

        auto origin = plane.getClosestPointToOrigin();
        const auto& base_vectors = plane.getBaseVectors();
        std::vector<polycore::Point2d> projected_points;
        for (const auto& pt : m_contour_points) {
            polycore::Vector3d vec = pt - origin;
            double x = vec.dot(base_vectors.first);
            double y = vec.dot(base_vectors.second);
            projected_points.emplace_back(x, y);
        }

             
        std::map<int, std::vector<size_t>> contour_map;
        buildContourMap(projected_points, contour_map);

        flattenContourMap(contour_map);

        auto outer_contour_map = filterOuterContours(contour_map);

        adjustContourDirection(projected_points,outer_contour_map);


        for (const auto& [parent, children] : outer_contour_map) {
            std::vector<polycore::Point3d> new_points;
            std::vector<std::vector<size_t>> new_edges;
            std::vector<polycore::Point3d> new_directions;
  
            new_edges.push_back({});
            for (const auto& idx : m_contour_edges[parent]) {
                new_points.push_back(m_contour_points[idx.first]);
                new_edges.back().push_back(new_points.size() - 1);
                new_directions.push_back(m_points_direction[idx.first]);
            }
            if(m_contour_edges[parent].size()){
                if( m_contour_points[m_contour_edges[parent].front().first] == m_contour_points[m_contour_edges[parent].back().second])
                    new_edges.back().push_back(new_edges.back().front());
            }

            for (const auto& child : children) {
                new_edges.push_back({});
                for (const auto& idx : m_contour_edges[child]) {
                    new_points.push_back(m_contour_points[idx.first]);
                    new_edges.back().push_back(new_points.size() - 1);
                    new_directions.push_back(m_points_direction[idx.first]);
                }
                if(m_contour_edges[child].size()){
                    if( m_contour_points[m_contour_edges[child].front().first] == m_contour_points[m_contour_edges[child].back().second])
                        new_edges.back().push_back(new_edges.back().front());
                }
            }
            new_contours.emplace_back(new_points, new_edges, new_directions);
        }
    }
    void LayerSlicer::connectContourEdges()
    {
        std::vector<size_t> open_indices;
        std::list<std::list<std::pair<size_t, size_t>>> list_open_indices;
        for (size_t i = 0; i < m_contour_edges.size(); ++i) {
            auto& edge = m_contour_edges[i];
            if (!edge.empty()){
                if (edge.front().first != edge.back().second) {
                    open_indices.push_back(i);
                   list_open_indices.push_back(std::list<std::pair<size_t, size_t>>());
                   std::copy(edge.begin(), edge.end(), std::back_inserter(list_open_indices.back()));
                }
            } 
        }
        size_t cur_size = list_open_indices.size();
        if(cur_size)
        {
            size_t size = cur_size;
            do
            {
                size = list_open_indices.size();
                for(auto iter = list_open_indices.begin(); iter != list_open_indices.end();++iter)
                {
                    for(auto it = list_open_indices.begin(); it != list_open_indices.end();)
                    {
                        if(iter == it) 
                        {
                            ++it;
                            continue;
                        }
                        if((m_contour_points[iter->front().first] - m_contour_points[it->back().second]).norm() < 2.f)
                        {
                            std::copy(it->rbegin(), it->rend(), std::front_inserter(*iter));
                            it = list_open_indices.erase(it);
                        }else if((m_contour_points[iter->front().first] - m_contour_points[it->front().first]).norm() < 2.f)
                        {
                            for(auto it_it = it->begin(); it_it != it->end(); ++it_it)
                                std::swap(it_it->first, it_it->second);
                            std::copy(it->begin(), it->end(), std::front_inserter(*iter));
                            it = list_open_indices.erase(it);
                        }else if((m_contour_points[iter->back().second] - m_contour_points[it->back().second]).norm() < 2.f)
                        {
                            for(auto it_it = it->begin(); it_it != it->end(); ++it_it)
                                std::swap(it_it->first, it_it->second);
                            std::copy(it->rbegin(), it->rend(), std::back_inserter(*iter));
                            it = list_open_indices.erase(it);
                        }else if((m_contour_points[iter->back().second] - m_contour_points[it->front().first]).norm() < 2.f)
                        {
                            std::copy(it->begin(), it->end(), std::back_inserter(*iter));
                            it = list_open_indices.erase(it);
                        }
                        else
                        {
                            ++it;
                        }
                    }
                }
            }while(size != list_open_indices.size() && !list_open_indices.empty());
        }
        if(cur_size != list_open_indices.size()) {
            for(int i = 0; i < open_indices.size(); ++i){
                m_contour_edges[open_indices[i]].clear();
            }
            m_contour_edges.erase(
            std::remove_if(m_contour_edges.begin(), m_contour_edges.end(),
                        [](const std::vector<std::pair<size_t, size_t>>& v){ return v.empty(); }),
            m_contour_edges.end());

            for(auto& contour : list_open_indices) {
                if(contour.empty()) continue;
                m_contour_edges.emplace_back();
               std::copy(contour.begin(),contour.end(),std::back_inserter(m_contour_edges.back()));
            }
        }
        
    }
    polycore::PolyPlane LayerSlicer::computePlane() 
    {
      
        if (m_contour_points.empty()) return polycore::PolyPlane();
  
        polycore::Point3d centroid(0, 0, 0);
        for (const auto& pt : m_contour_points) centroid += pt;
        centroid /= static_cast<double>(m_contour_points.size());

        Eigen::Matrix3d cov = Eigen::Matrix3d::Zero();
        for (const auto& pt : m_contour_points) {
            Eigen::Vector3d centered = pt - centroid;
            cov += centered * centered.transpose();
        }
        cov /= static_cast<double>(m_contour_points.size());
     
        Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d> eig(cov);
        Eigen::Vector3d normal = eig.eigenvectors().col(0);

        return polycore::PolyPlane(centroid, normal);
    }
    
 
    bool LayerSlicer::pointInPolygon(const polycore::Point2d& pt, const std::vector<std::pair<size_t, size_t>>& indices,
                            const std::vector<polycore::Point2d>& points) {
        int cnt = 0;
        for (size_t i = 0; i < indices.size(); ++i) {
            const auto& a = points[indices[i].first];
            const auto& b = points[indices[i].second];
            if (((a.y() > pt.y()) != (b.y() > pt.y())) &&
                (pt.x() < (b.x() - a.x()) * (pt.y() - a.y()) / ((b.y() - a.y()) + 1e-12) + a.x()))
                cnt++;
        }
        return cnt % 2 == 1;
    }
   
    double LayerSlicer::signedArea(const std::vector<polycore::Point2d>& projected_points,const std::vector<std::pair<size_t, size_t>>& edges)
    {
       
        double area = 0.0;
        const int n =edges.size();
        if (n > 2) 
        {
            if(edges.front().first != edges.back().second) {
                return area;
            }
            for (int i = 0, j = n - 1; i < n; j = i++) {
                int pi = edges[i].first;
                int pj = edges[j].first;
                area += projected_points[pj].x() * projected_points[pi].y()
                    - projected_points[pi].x() * projected_points[pj].y();
            }
        }
        return area * 0.5;
    }
    void LayerSlicer::buildContourMap(const std::vector<polycore::Point2d>& projected_points,std::map<int, std::vector<size_t>>& contour_map)
    {
        std::list<std::pair<double, size_t>> area_ids;
        for (size_t k = 0; k < m_contour_edges.size(); ++k)
        {
            double area = signedArea(projected_points, m_contour_edges[k]);
            area_ids.push_back(std::make_pair(area, k));
        }
        area_ids.sort([](const std::pair<double,size_t>& a,
            const std::pair<double,size_t>& b)
        {
            return std::abs(a.first) > std::abs(b.first);
        });

        while(!area_ids.empty()) {
            auto [area, id] = area_ids.front();
            contour_map[id] = std::vector<size_t>();
            area_ids.pop_front();

            for(auto it = area_ids.begin(); it != area_ids.end();) {
                if (std::abs(it->first) < std::abs(area)) {
                    auto& edges = m_contour_edges[it->second];
                    if (point_in_polygon(projected_points[edges.front().first], m_contour_edges[id], projected_points)) {
                        contour_map[id].push_back(it->second);
                        it = area_ids.erase(it);
                    } else {
                        ++it;
                    }

                } else {
                    ++it;
                }

            }
        };
    } 

    void LayerSlicer::flattenContourMap(std::map<int, std::vector<size_t>>& contour_map) {
        for (auto& [parent, children] : contour_map) {
            std::set<size_t> indirect;
            for (size_t c : children) {
                for (size_t gc : contour_map[c]) {
                    indirect.insert(gc);
                }
            }
            std::vector<size_t> direct;
            for (size_t c : children) {
                if (indirect.count(c) == 0) direct.push_back(c);
            }
            children = std::move(direct);
        }
    }
    
    std::map<int, std::vector<size_t>> LayerSlicer::filterOuterContours(const std::map<int, std::vector<size_t>>& contour_map) {
        std::set<size_t> all_children;
        for (const auto& [parent, children] : contour_map) {
            all_children.insert(children.begin(), children.end());
        }
        std::map<int, std::vector<size_t>> outer_contour_map;
        for (const auto& [parent, children] : contour_map) {
            if (all_children.count(parent) == 0) {
                outer_contour_map[parent] = children;
            }
        }
        return outer_contour_map;
    }

    void LayerSlicer::adjustContourDirection(const std::vector<polycore::Point2d>& contour_points,
        const std::map<int, std::vector<size_t>>& contour_map)
    {
        for (const auto& [parent, children] : contour_map) {
            
            if (signedArea(contour_points, m_contour_edges[parent]) < 0) {
                std::reverse(m_contour_edges[parent].begin(), m_contour_edges[parent].end());
                for (auto& e : m_contour_edges[parent]) std::swap(e.first, e.second);
            }
            
            for (auto child : children) {
                if (signedArea(contour_points, m_contour_edges[child]) > 0) {
                    std::reverse(m_contour_edges[child].begin(), m_contour_edges[child].end());
                    for (auto& e : m_contour_edges[child]) std::swap(e.first, e.second);
                }
            }
        }
    }


    bool LayerSlicer::on_segment(const polycore::Point2d& p,
                        const polycore::Point2d& a,
                        const polycore::Point2d& b,
                        double eps)
    {
        // 先做跨立实验的变体，再比较距离
        if (std::min(a.x(), b.x()) - eps > p.x() || p.x() > std::max(a.x(), b.x()) + eps)
            return false;
        if (std::min(a.y(), b.y()) - eps > p.y() || p.y() > std::max(a.y(), b.y()) + eps)
            return false;

        // 向量叉积 == 共线
        double cross = (b.x() - a.x()) * (p.y() - a.y()) - (b.y() - a.y()) * (p.x() - a.x());
        return std::abs(cross) < eps;
    }


    int LayerSlicer::point_in_polygon(const polycore::Point2d& p,
                     const std::vector<std::pair<size_t, size_t>>& indices,
                     const std::vector<polycore::Point2d>& points,
                     double eps)
    {
        if (indices.empty()) return 0; 

        const int n = static_cast<int>(indices.size());
        if (n < 2) return 0; 

        bool boundary = false;
        for (int i = 0; i < n; ++i)
        {
            const polycore::Point2d& cur  = points[indices[i].first];//poly[i];
            const polycore::Point2d& next = points[indices[i].second];//poly[(i + 1) % n];

            if (std::abs(cur.x() - p.x()) < eps && std::abs(cur.y() - p.y()) < eps)
                return -1; 

            if (on_segment(p, cur, next, eps))
                return -1; 
        }

        
        int cnt = 0;
        for (int i = 0, j = n - 1; i < n; j = i++)
        {
            const polycore::Point2d& a = points[indices[i].first];//poly[i];
            const polycore::Point2d& b = points[indices[j].first];//poly[j];

            const bool y_ok = (a.y() > p.y()) != (b.y() > p.y());

            
            if (std::abs(a.y() - p.y()) < eps && std::abs(b.y() - p.y()) < eps)
                continue;

            if (y_ok)
            {
                double x_intersect =
                    (b.x() - a.x()) * (p.y() - a.y()) / (b.y() - a.y()) + a.x();
                if (std::abs(x_intersect - p.x()) < eps)
                    return -1;            
                if (p.x() <= x_intersect + eps)
                    ++cnt;                
            }
        }
        return (cnt & 1) ? 1 : 0; 
    }

}