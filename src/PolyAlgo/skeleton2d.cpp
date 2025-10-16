# include "PolyAlgo/Skeleton2D.h"


namespace polyalgo {

    Skeleton2D::Skeleton2D(const void * persistent) : Skeleton(persistent) {

    }
    
    void Skeleton2D::execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data)
    {
        m_param = static_cast<Skeleton2DParam*>(param.get());
            
        constructPolygon();
        constructVoronoi();

        constructSkeletonEdges();
        constructSkeletonVertices();

        while(pruneSkeletonEdges()){
            constructSkeletonVertices();
        }
        
        constructSkeletonBranches();
        
        std::unique_ptr<Skeleton2DData> skeleton_data = std::make_unique<Skeleton2DData>();
        convertSkeleton(skeleton_data.get());
       
        //constructSupportEdges(skeleton_data.get());
        
        data = std::move(skeleton_data);
    }
    void Skeleton2D::setData(const void* polygon) 
    {
        m_geom = const_cast<void*>(polygon);
   
    }
    void Skeleton2D::decomposition(const std::unique_ptr<AlgoParam>& param,std::vector<std::pair<size_t,size_t>>& decomp_edges)
    {
         m_param = static_cast<Skeleton2DParam*>(param.get());
            
        constructPolygon();
        constructVoronoi();

        constructSkeletonEdges();
        constructSkeletonVertices();

        while(pruneSkeletonEdges()){
            constructSkeletonVertices();
        }

        constructSupportEdges(decomp_edges);
       
    }
    void Skeleton2D::constructPolygon()
    {
        m_polygons2i.clear();

        polycore::Polygon2D* polygon = static_cast<polycore::Polygon2D*>(m_geom);
        const auto &points = polygon->getContourPoints2D();
        const auto &edges = polygon->getContourIndex();
        if(edges.size() > 1){
             m_polygons2i.inners().resize(edges.size()-1);
        }
        for(int i=0;i<edges.size();i++){
            for(int j=0;j<edges[i].size();j++){
                auto& segm = edges[i][j];
                Point2i point(MM2UM(points[edges[i][j]].x()),MM2UM(points[edges[i][j]].y()));
                if(0 == i){
                    boost::geometry::append(m_polygons2i.outer(), point);
                }else{
                    boost::geometry::append(m_polygons2i.inners()[i-1], point);
                }
            }
        }

    }
    void Skeleton2D::constructVoronoi()
    {
        m_voronoiDiagram.clear();
        m_sourcePoint.clear();

        polycore::Polygon2D* polygon = static_cast<polycore::Polygon2D*>(m_geom);
        const auto &points = polygon->getContourPoints2D();
        const auto &edges = polygon->getContourEdges();

        boost::polygon::voronoi_builder<int64_t, boost::polygon::detail::my_voronoi_ctype_traits<int64_t>> voronoi_builder;
        for(int i=0;i<edges.size();i++){
           size_t id = voronoi_builder.insert_segment(MM2UM(points[edges[i][0]].x()),MM2UM(points[edges[i][0]].y()),
            MM2UM(points[edges[i][1]].x()),MM2UM(points[edges[i][1]].y()));

            m_sourcePoint[id] = {edges[i][0],edges[i][1]};
        }
        voronoi_builder.construct(&m_voronoiDiagram);

    }
    void Skeleton2D::constructSkeletonEdges()
    {
        for (voronoi_diagram::const_edge_iterator edge_iter = m_voronoiDiagram.edges().begin();
				edge_iter < m_voronoiDiagram.edges().end(); edge_iter++)
        {
            
            if(SKEL_EDGE == edge_iter->color())
                continue;

            edge_iter->color(SKEL_UNKNOWN);
            if (edge_iter->is_primary() && edge_iter->is_finite())
            {
                const voronoi_vertex* vt0 = edge_iter->vertex0();
                const voronoi_vertex* vt1 = edge_iter->vertex1();
                Point2i pt0({ (int64_t)vt0->x(), (int64_t)vt0->y() });
                Point2i pt1({ (int64_t)vt1->x(), (int64_t)vt1->y() });
                if (!boost::geometry::within(pt0, m_polygons2i) || !boost::geometry::within(pt1, m_polygons2i))
                    continue;

                
                edge_iter->color(SKEL_EDGE);
                edge_iter->twin()->color(SKEL_EDGE);
            }            
        }
    }

    void Skeleton2D::constructSkeletonVertices()
    {
        for (voronoi_diagram::const_vertex_iterator vertex_iter = m_voronoiDiagram.vertices().begin()
				; vertex_iter < m_voronoiDiagram.vertices().end(); vertex_iter++)
        {
            
            vertex_iter->color(SKEL_UNKNOWN);
            const voronoi_edge* edge = vertex_iter->incident_edge();
            size_t count = 0;
             do {
                    if (SKEL_EDGE == edge->color())
                    {
                        ++count;
                    }
                    edge = edge->rot_next();
            } while (edge != vertex_iter->incident_edge());

            if (1 == count)
            {
                vertex_iter->color(SKEL_VERTEX_END);
            }
            if (2 == count)
            {
                vertex_iter->color(SKEL_VERTEX_SKL);
            }
            if (2 < count)
            {
                vertex_iter->color(SKEL_VERTEX_FORK);
            }
        }
    }
    bool Skeleton2D::pruneSkeletonEdges()
    {
        std::vector<const voronoi_vertex*> end_vertex;
        bool is_prune = false;
        for (voronoi_diagram::const_vertex_iterator vertex_iter = m_voronoiDiagram.vertices().begin()
				; vertex_iter < m_voronoiDiagram.vertices().end(); vertex_iter++)
        {
            if(SKEL_VERTEX_FORK == vertex_iter->color()){
                is_prune = true;
            }
            if(SKEL_VERTEX_END == vertex_iter->color()){
                end_vertex.push_back(&(*vertex_iter));
            }
        }
        if(is_prune)
        {
            is_prune = false;
            int size = end_vertex.size();
            if(size > 0 ){
                std::vector<std::vector<const voronoi_edge*>> end_branch;
                end_branch.resize(size);
                for(int i=0;i<end_vertex.size();i++){
                    travelSkeletonEndEdges(end_vertex[i],end_branch[i]);
                }

                for(int i=0;i<end_branch.size();i++){ 

                    double len = getBranchLength(end_branch[i]);
                    double radius = getVertexRadius(end_branch[i].back()->vertex0());
                    double ratio = len / radius;
                    if(ratio <= m_param->m_prune_factor){
                        for(int j=0;j<end_branch[i].size();j++){
                            end_branch[i][j]->color(SKEL_UNKNOWN);
                            end_branch[i][j]->twin()->color(SKEL_UNKNOWN);
                            is_prune = true;
                        }
                    }
                }
            }
        }
        return is_prune;
    }
    double Skeleton2D::getBranchLength(const std::vector<const voronoi_edge*>& branch)
    {
        double sum = 0.0;
        polycore::Vector2d p0,p1;
        for (const auto edge : branch) {
            p0 << edge->vertex0()->x(), edge->vertex0()->y();
            p1 << edge->vertex1()->x(), edge->vertex1()->y();
            sum += (p1 - p0).norm();
        }
        return sum;
    }
    double Skeleton2D::getVertexRadius(const voronoi_vertex* vertex)
    {
        polycore::Polygon2D* polygon = static_cast<polycore::Polygon2D*>(m_geom);
        const auto &contour_points = polygon->getContourPoints2D();

        const voronoi_edge* edge = vertex->incident_edge();
        polycore::Point2d point(vertex->x(),vertex->y());
        std::size_t index = edge->cell()->source_index();
        polycore::Point2d closest_point;
        return pointToLineSegmentDistance(point,contour_points[m_sourcePoint[index].first],
            contour_points[m_sourcePoint[index].second],closest_point);
     
    }
    void Skeleton2D::travelSkeletonEndEdges(const voronoi_vertex* vertex,std::vector<const voronoi_edge*>& edges)
    {
        if(SKEL_VERTEX_FORK == vertex->color())
            return ;

        const voronoi_edge* edge = vertex->incident_edge();
       do {
                if (SKEL_EDGE == edge->color())
                {
                    if (edges.empty() || (std::find(edges.begin(), edges.end(), edge) == edges.end() 
                    && std::find(edges.begin(), edges.end(), edge->twin()) == edges.end()))
                    {
                        edges.push_back(edge);
                        travelSkeletonEndEdges(edge->vertex0(), edges);
                    }
                }
                edge = edge->rot_next();
        } while (edge != vertex->incident_edge());
    }
    void Skeleton2D::constructSkeletonBranches()
    {
        m_branches.clear();
        //! 遍历分支
        std::map<const voronoi_vertex*, bool> vertex_flag;
        std::map<const voronoi_edge*, bool> edge_flag;
        for (voronoi_diagram::const_vertex_iterator vertex_iter = m_voronoiDiagram.vertices().begin()
            ; vertex_iter < m_voronoiDiagram.vertices().end(); vertex_iter++)
        {
            const voronoi_vertex* vt = &*vertex_iter;
            if (SKEL_UNKNOWN == vt->color())
                continue;
            if (vertex_flag[vt])
                continue;

            std::deque<const voronoi_vertex*> branch;
            branch.push_back(vt);
            vertex_flag[vt] = true;
            // 向后遍历
            while (true)
            {
                vt = branch.back();
                const voronoi_edge* edge = vt->incident_edge();
                bool have = false;
                do
                {
                    if (edge->is_primary() && edge->is_finite())
                    {
                        const voronoi_vertex* nvt = edge->vertex1();
                        if (SKEL_UNKNOWN != nvt->color())
                        {
                            if (SKEL_VERTEX_FORK == nvt->color() || SKEL_VERTEX_END == nvt->color())
                            {
                                if (branch.back() != nvt)
                                {
                                    branch.push_back(nvt);
                                    have = true;
                                }
                                vertex_flag[nvt] = true;
                                break;
                            }
                            else {
                                if (!vertex_flag[nvt])
                                {
                                    branch.push_back(nvt);
                                    vertex_flag[nvt] = true;
                                    have = true;
                                    break;
                                }
                            }
                        }
                    }
                    edge = edge->rot_next();
                } while (edge != vt->incident_edge());
                if (!have)
                {
                    break;
                }
                if (branch.back() == branch.front())
                {
                    break;
                }
                if (SKEL_VERTEX_END == branch.back()->color() || SKEL_VERTEX_FORK == branch.back()->color())
                {
                    break;
                }
            }
            // 向前遍历
            while (true)
            {
                if (SKEL_VERTEX_END == branch.front()->color() || SKEL_VERTEX_FORK == branch.front()->color())
                {
                    break;
                }
                if (branch.back() == branch.front())
                {
                    break;
                }

                vt = branch.front();
                const voronoi_edge* edge = vt->incident_edge()->rot_next();
                edge_flag[edge] = true;
                bool have = false;
                do
                {
                    if (edge->is_primary() && edge->is_finite())
                    {
                        const voronoi_vertex* nvt = edge->vertex1();
                        if (SKEL_UNKNOWN != nvt->color())
                        {
                            if (SKEL_VERTEX_FORK == nvt->color() || SKEL_VERTEX_END == nvt->color())
                            {
                                if (nvt != branch.front())
                                {
                                    branch.push_front(nvt);
                                    have = true;
                                }
                                vertex_flag[nvt] = true;
                                break;
                            }
                            else {
                                if (vertex_flag[nvt])
                                {
                                    if (nvt == branch.back())
                                        branch.push_front(nvt);
                                }
                                else {
                                    if (nvt != branch.front())
                                    {
                                        branch.push_front(nvt);
                                        have = true;
                                    }
                                    vertex_flag[nvt] = true;
                                    break;
                                }
                            }
                        }
                    }
                    edge = edge->rot_next();
                } while (edge != vt->incident_edge()->rot_next());
                if (!have)
                {
                    break;
                }
            }
            m_branches.push_back(branch);
        }
    }
    void Skeleton2D::constructSupportEdges(std::vector<std::pair<size_t,size_t>>& support_edges)
    {
         for (voronoi_diagram::const_vertex_iterator vertex_iter = m_voronoiDiagram.vertices().begin()
            ; vertex_iter < m_voronoiDiagram.vertices().end(); vertex_iter++)
        {
            if(SKEL_VERTEX_FORK == vertex_iter->color()){
                std::set<size_t> support_vertexs;
                getForkSupportVertex(&*vertex_iter,support_vertexs);
                getForkSupportEdges(&*vertex_iter,support_vertexs,support_edges);
               
            }
        }
    }
    void Skeleton2D::constructSupportEdges(Skeleton2DData* skeletonData)
    {
        polycore::Polygon2D* polygon = static_cast<polycore::Polygon2D*>(m_geom);
         const auto &contour_points = polygon->getContourPoints2D();
        skeletonData->branches.clear();
        skeletonData->vertices.clear();
        skeletonData->plane = polygon->getPlane();

        std::vector<std::pair<size_t,size_t>> support_edges;
        constructSupportEdges(support_edges);
        for(int i=0;i<support_edges.size();++i){

            skeletonData->branches.push_back(std::vector<int>());
            skeletonData->branches.back().push_back(skeletonData->vertices.size());
            skeletonData->vertices.push_back(contour_points[support_edges[i].first]);
            skeletonData->branches.back().push_back(skeletonData->vertices.size());
            skeletonData->vertices.push_back(contour_points[support_edges[i].second]);
        }

    }
    void Skeleton2D::convertSkeleton(Skeleton2DData* skeletonData)
    {
        polycore::Polygon2D* polygon = static_cast<polycore::Polygon2D*>(m_geom);
        skeletonData->branches.clear();
        skeletonData->vertices.clear();
        skeletonData->plane = polygon->getPlane();

        std::map<const voronoi_vertex*, int> pt_id;

        for (auto& branch : m_branches)
        {
            std::vector<int> edges;
            for (auto& vt : branch)
            {
                auto iter = pt_id.find(vt);
                if (iter == pt_id.end())
                {
                    pt_id[vt] = skeletonData->vertices.size();
                    skeletonData->vertices.push_back(polycore::Vector2d(UM2MM(vt->x()),UM2MM(vt->y())));
                    edges.push_back(pt_id[vt]);
                }else{
                    edges.push_back(iter->second);
                }
            }
            skeletonData->branches.push_back(edges);
        }

    }
    void Skeleton2D::getForkSupportVertex(const voronoi_vertex* vertex,std::set<size_t>& supports)
    {
        const voronoi_edge* edge = vertex->incident_edge();
        do {
                if (SKEL_EDGE == edge->color())
                {
                    std::size_t index = edge->cell()->source_index();
                    std::size_t category = edge->cell()->source_category();
                    if(boost::polygon::SOURCE_CATEGORY_SINGLE_POINT == category || 
                    boost::polygon::SOURCE_CATEGORY_SEGMENT_START_POINT  == category ){
                        supports.insert(m_sourcePoint[index].first);
                    }
                    if(boost::polygon::SOURCE_CATEGORY_SEGMENT_END_POINT  == category){
                        supports.insert(m_sourcePoint[index].second);
                    }
                }
                edge = edge->rot_next();
        } while (edge != vertex->incident_edge());
    }
     void Skeleton2D::getForkSupportEdges(const voronoi_vertex* vertex,const std::set<size_t>& support_vertex,
        std::vector<std::pair<size_t,size_t>>& support_edges)
    {
        if(support_vertex.size() == 2)
        {
            for(auto it = support_vertex.begin(); it != support_vertex.end();++it)
            {
                support_edges.push_back({*it,*++it});
            }
        }
    }
    double Skeleton2D::pointToLineSegmentDistance(const polycore::Point2d& P,
        const polycore::Point2d& A,const polycore::Point2d& B,polycore::Point2d& closestPoint)
    {
        polycore::Vector2d AB = B - A;
        polycore::Vector2d AP = P - A;
        
        // 计算AP在AB上的投影长度（标量）
        double projection = AP.dot(AB);
        
        // 计算线段长度的平方
        double lenSquared = AB.squaredNorm();
        
        // 处理线段退化为点的情况
        if (lenSquared < 1e-12) {
            closestPoint = A;
            return (P - A).norm();
        }
        
        // 计算投影比例参数t
        double t = projection / lenSquared;
        
        // 根据t的值确定最近点位置
        if (t <= 0.0) {
            // 最近点是A
            closestPoint = A;
        } else if (t >= 1.0) {
            // 最近点是B
            closestPoint = B;
        } else {
            // 最近点在线段AB内部
            closestPoint = A + t * AB;
        }
        
        // 计算并返回最短距离
        return (P - closestPoint).norm();
    }

}