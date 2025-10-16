#include "PolyAlgo/surface_offset.h"
#include "PolyGUI/poly_gui.h"
#include "PolyCore/poly_line3d.h"

#include <queue>
#include <set>
#include <limits>

#include <openvdb/openvdb.h>
#include <openvdb/tools/LevelSetUtil.h>
#include <openvdb/tools/LevelSetRebuild.h>
#include <openvdb/tools/MeshToVolume.h>
#include <openvdb/tools/GridTransformer.h>
#include <openvdb/tools/ParticlesToLevelSet.h>
#include <chrono>
#include <oneapi/tbb/parallel_for.h>

#include <igl/AABB.h>
#include <igl/point_mesh_squared_distance.h>
#include <igl/boundary_loop.h>

#include <Eigen/Core>


namespace polyalgo {


    SurfaceOffset::SurfaceOffset(const void* mesh):Offset(mesh),
        m_offset_param(nullptr)
    {
        m_mesh = nullptr;
        if(nullptr != mesh ){
             m_mesh = static_cast<const polycore::PolyMesh*>(mesh);
        }
        // 初始化OpenVDB库
        openvdb::initialize();
        m_face_type = FACE_NONE;
        m_transform = nullptr;
        m_grid = nullptr;
        m_voxel_size = 0.0f;
        m_half_band_width = 0.0f;
        convert();
    }
    void SurfaceOffset::convert(){

        const Eigen::MatrixXd& vertices = m_mesh->getVertices();
        const Eigen::MatrixXi& faces = m_mesh->getFaces();

        int v_size = vertices.rows();
        int t_size = faces.rows();

        m_vertices.reserve(v_size);
        for (int i=0;i<v_size;i++) {
            m_vertices.emplace_back(Vec3s(vertices(i, 0), vertices(i, 1), vertices(i, 2)));
        }

        m_face_type = (FACE_TYPE)faces.cols();
        if(m_face_type == FACE_TRIANGLE ) {
            m_triangles.reserve(t_size);
           for (int i=0;i<t_size;i++) {
            m_triangles.emplace_back(Vec3I(faces(i, 0), faces(i, 1), faces(i, 2)));
        }
        } else if(m_face_type == FACE_QUAD) {
            m_quads.reserve(t_size);
           for (int i=0;i<t_size;i++) {
            m_quads.emplace_back(Vec4I(faces(i, 0), faces(i, 1), faces(i, 2), faces(i, 3)));
        }
        } else {
            polygui::g_logger->addLog("Error: Unsupported face size in mesh.\n");
        }
    }
    

    void SurfaceOffset::setData(const void* mesh)
    {
        if(nullptr != mesh ){
             m_mesh = static_cast<const polycore::PolyMesh*>(mesh);
             convert();
        }
    }
     void SurfaceOffset::execute(const std::unique_ptr<AlgoParam>& param, std::unique_ptr<AlgoData>& data) 
     {
         polygui::g_logger->addLog("offset start. \n");
        auto start = std::chrono::high_resolution_clock::now();
       
        m_offset_param = dynamic_cast<SurfaceOffsetParam*>(param.get());
        std::string name = m_mesh->getName() + "_offset_" + std::to_string(m_offset_param->m_offset);
        std::unique_ptr<SurfaceOffsetData> offset_data = std::make_unique<SurfaceOffsetData>(name);

        offset(offset_data);

        data = std::move(offset_data);

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    
        polygui::g_logger->addLog("Execute time %d ms. \n",duration);

         polygui::g_logger->addLog("offset end. \n");
     }
      void SurfaceOffset::offset(std::unique_ptr<SurfaceOffsetData>& data)
      {

            std::vector<Vec3s> outVertices;
            std::vector<Vec4I> outQuads;
            std::vector<Vec3I> outTrangles;

            // 精确，慢
            createTransform();
            createGrid();
            offsetMesh(outVertices, outQuads);

            // 粗糙，快
            // auto result = fastLargeOffset(m_vertices,m_triangles,m_offset_param->m_voxel_size,m_offset_param->m_offset);
            // openvdb::tools::volumeToMesh(
            //     *result,                  // 输入网格
            //     outVertices,             // 输出顶点
            //     outQuads,            // 输出三角形
            //     m_offset_param->m_offset                 // 等值面值（0表示提取零等值面）
            // );

            // convertToOffsetData(outVertices,outTrangles,outQuads,data);
           
           
            if(!m_mesh->isClosed()){
                Mesh closed_mesh;
                convertToCGALMesh(outVertices,outTrangles,outQuads,closed_mesh);
                Mesh no_closed_mesh,positive_mesh,negative_mesh;
                convertToCGALMesh(m_vertices,m_triangles,m_quads,no_closed_mesh);
                // getNoClosedOffsetMesh(closed_mesh,no_closed_mesh,positive_mesh,negative_mesh);
                getNoClosedOffsetMesh2(closed_mesh,no_closed_mesh,positive_mesh,negative_mesh);
                convertToOffsetData(positive_mesh,negative_mesh,data);
                
            }else{
                convertToOffsetData(outVertices,outTrangles,outQuads,data);
            }
            
      }
     void SurfaceOffset::offset(const std::unique_ptr<OffsetParam>& param,std::unique_ptr<OffsetData>& data)
     {
        polygui::g_logger->addLog("offset start. \n");
       
        std::string name = m_mesh->getName() + "_offset_" + std::to_string(m_offset_param->m_offset);
        std::unique_ptr<SurfaceOffsetData> offset_data = std::make_unique<SurfaceOffsetData>(name);
        
        createTransform();
        createGrid();
        std::vector<Vec3s> outVertices;
        std::vector<Vec4I> outQuads;
        offsetMesh(outVertices, outQuads);

        
        int v_size = outVertices.size();
        int f_size = outQuads.size();
        offset_data->m_positive_vertices.resize(v_size,3);
        offset_data->m_positive_faces.resize(f_size, 4);
        for(int i = 0; i < v_size; i++){
            offset_data->m_positive_vertices(i,0) = outVertices[i].x();
            offset_data->m_positive_vertices(i,1) = outVertices[i].y();
            offset_data->m_positive_vertices(i,2) =  outVertices[i].z();
        }
        for(int i = 0; i < f_size; i++){
            offset_data->m_positive_faces(i,0) = outQuads[i].x();
            offset_data->m_positive_faces(i,1) = outQuads[i].y();
            offset_data->m_positive_faces(i,2) = outQuads[i].z();
            offset_data->m_positive_faces(i,3) = outQuads[i].w();
        }

        data = std::move(offset_data);

        polygui::g_logger->addLog("offset end. \n");
     }
    void SurfaceOffset::createTransform()
    {
        if(m_voxel_size != m_offset_param->m_voxel_size) {
            m_voxel_size = m_offset_param->m_voxel_size;
            m_transform = openvdb::math::Transform::createLinearTransform(m_voxel_size);
        }
    }
    void SurfaceOffset::createGrid()
    {

        const float absOffset = std::abs(m_offset_param->m_offset);
        const float bandWidthInVoxels = m_offset_param->m_band_width + std::ceil(absOffset / m_voxel_size);
        const float safeHalfWidth = std::max(bandWidthInVoxels, 3.0f);
        if(m_half_band_width != safeHalfWidth){
            m_half_band_width = safeHalfWidth;

            if(!m_mesh->isClosed()){

                 polygui::g_logger->addLog("No Closed offset . \n");
                
                 m_grid = openvdb::tools::meshToUnsignedDistanceField<openvdb::FloatGrid>(
                    *m_transform,      // 坐标变换
                    m_vertices,       // 输入顶点
                    m_triangles,      // 输入三角形
                    m_quads,          // 输入四边形
                    3.f
                );
                m_grid->setGridClass(openvdb::GRID_LEVEL_SET);
            }else{
                // 将三角网格转换为水平集网格
                if(m_face_type == FACE_TRIANGLE) {
                    m_grid = openvdb::tools::meshToLevelSet<openvdb::FloatGrid>(
                        *m_transform,      // 坐标变换
                        m_vertices,       // 输入顶点
                        m_triangles,      // 输入三角形
                        safeHalfWidth     // 带宽（体素单位）
                    );
                } else if(m_face_type == FACE_QUAD) {
                    // 对于四边形网格，使用Vec4I
                    m_grid = openvdb::tools::meshToLevelSet<openvdb::FloatGrid>(
                        *m_transform,      // 坐标变换
                        m_vertices,       // 输入顶点
                        m_quads,      // 输入三角形
                        safeHalfWidth     // 带宽（体素单位）
                    );
                }
            }

            
        }
    }
    void SurfaceOffset::offsetMesh(std::vector<Vec3s>& outVertices,
        std::vector<Vec4I>& outQuads)
    {
        // 创建水平集滤波器并执行偏置操作
        openvdb::tools::LevelSetFilter<openvdb::FloatGrid> filter(*m_grid);
        filter.offset(-m_offset_param->m_offset);

        // 准备接收四边形数据（虽然我们只需要三角形）
        //std::vector<openvdb::Vec4I> outQuads;

        // 将水平集网格转换为三角网格
        openvdb::tools::volumeToMesh(
            *m_grid,                  // 输入网格
            outVertices,             // 输出顶点
            outQuads,            // 输出三角形
            0.0f                  // 等值面值（0表示提取零等值面）
        );

        
    }

openvdb::FloatGrid::Ptr SurfaceOffset::fastLargeOffset(
    const std::vector<openvdb::Vec3s>& points,
    const std::vector<openvdb::Vec3I>& triangles,
    float baseVoxelSize,
    float offsetDistance)
{
    openvdb::initialize();
   
    
    // 1. 确定降采样级别
    int downscaleFactor = std::max(1, static_cast<int>(offsetDistance / (3.0f * baseVoxelSize)));
    float coarseVoxelSize = baseVoxelSize * downscaleFactor;
    
    std::cout << "downscaleFactor: " << downscaleFactor 
              << " (coarseVoxelSize: " << coarseVoxelSize << ")" << std::endl;
    
    // 2. 在粗网格上生成SDF
    openvdb::math::Transform::Ptr coarseXform = 
        openvdb::math::Transform::createLinearTransform(coarseVoxelSize);
    
    openvdb::tools::QuadAndTriangleDataAdapter mesh(points, triangles);
    
    // 计算适当的窄带宽度
    int coarseHalfWidth = std::ceil(offsetDistance / coarseVoxelSize) + 2;
    
    std::cout << "coarseHalfWidth: " << coarseHalfWidth << std::endl;
    
    // 在粗网格上生成SDF
    auto coarseSdf = openvdb::tools::meshToVolume<openvdb::FloatGrid>(
        mesh, *coarseXform, coarseHalfWidth,coarseHalfWidth);
    
    // 3. 在粗网格上执行偏置
    float scaledOffset = offsetDistance / coarseVoxelSize;
    if (offsetDistance > 0)
            openvdb::tools::dilateActiveValues(coarseSdf->tree(), scaledOffset);
        else
            openvdb::tools::erodeActiveValues(coarseSdf->tree(), scaledOffset);
    
    // 4. 重建窄带（保持高质量）
    openvdb::tools::levelSetRebuild(*coarseSdf, 0.0f, 3);
    
    // 5. 如果降采样因子为1，直接返回
    if (downscaleFactor == 1) {
        return coarseSdf;
    }
    
    // 6. 升采样回原始分辨率
    openvdb::math::Transform::Ptr fineXform = 
        openvdb::math::Transform::createLinearTransform(baseVoxelSize);
    
    auto fineSdf = openvdb::FloatGrid::create();
    fineSdf->setTransform(fineXform);
    
    // 使用三次插值进行高质量升采样
    openvdb::Mat4R mat;
    mat.setIdentity();
    openvdb::tools::GridTransformer transformer(mat);

    transformer.transformGrid<openvdb::tools::QuadraticSampler, openvdb::FloatGrid>(*coarseSdf, *fineSdf);
    
    // 7. 重建窄带确保质量
    openvdb::tools::levelSetRebuild(*fineSdf, 0.0f, 3);
    

    return fineSdf;
}

    bool SurfaceOffset::convertToCGALMesh(const std::vector<Vec3s>& vertices, const std::vector<Vec3I>& triangles, const std::vector<Vec4I>& quads, Mesh& mesh)
    {
        // 清空输出网格
        mesh.clear();
        // 添加顶点
        std::map<size_t,vertex_descriptor> vertex_map;
        for(size_t i = 0; i < vertices.size(); i++){
            vertex_map[i] = mesh.add_vertex(Point_3(vertices[i].x(), vertices[i].y(), vertices[i].z()));
        }
        
        if(!triangles.empty()){
            // 添加三角面
            for (const auto& tri : triangles) {
                mesh.add_face(vertex_map[tri.x()],vertex_map[tri.y()],vertex_map[tri.z()]);
            }
        }else if(!quads.empty()){
            // 添加四边形面
            for (const auto& quad : quads) {
                mesh.add_face(vertex_map[quad.x()],vertex_map[quad.y()],vertex_map[quad.z()],vertex_map[quad.w()]);
            }
        }else{
            polygui::g_logger->addLog("Error: Unsupported face size in mesh.\n");
            return false;
        }
        // 执行三角剖分
        return PMP::triangulate_faces(mesh);

    }
    void SurfaceOffset::convertToOffsetData(std::vector<Vec3s>& vertices, std::vector<Vec3I>& triangles, std::vector<Vec4I>& quads,std::unique_ptr<SurfaceOffsetData>& data)
    {
        int v_size = vertices.size();
        int f_size = quads.size();
        data->m_positive_vertices.resize(v_size,3);
        
        for(int i = 0; i < v_size; i++){
            data->m_positive_vertices(i,0) = vertices[i].x();
            data->m_positive_vertices(i,1) = vertices[i].y();
            data->m_positive_vertices(i,2) =  vertices[i].z();
        }
        if(f_size){
                data->m_positive_faces.resize(f_size, 4);
                for(int i = 0; i < f_size; i++){
                data->m_positive_faces(i,0) = quads[i].x();
                data->m_positive_faces(i,1) = quads[i].y();
                data->m_positive_faces(i,2) = quads[i].z();
                data->m_positive_faces(i,3) = quads[i].w();
                }
        }
        f_size = triangles.size();
        if(f_size){
                data->m_positive_faces.resize(f_size, 3);
                for(int i = 0; i < f_size; i++){
                data->m_positive_faces(i,0) = triangles[i].x();
                data->m_positive_faces(i,1) = triangles[i].y();
                data->m_positive_faces(i,2) = triangles[i].z();
                }
        }   

    }
    void SurfaceOffset::convertToOffsetData(Mesh& mesh,std::unique_ptr<SurfaceOffsetData>& data)
    {
        int v_size = mesh.number_of_vertices();
        int f_size = mesh.number_of_faces();
        data->m_positive_vertices.resize(v_size,3);
        data->m_positive_faces.resize(f_size, 3);

        // 遍历所有顶点
        std::map<vertex_descriptor,int> vertex_map;
        int i = 0;
        for(vertex_descriptor vd : vertices(mesh)){
            data->m_positive_vertices(i,0) = mesh.point(vd).x();
            data->m_positive_vertices(i,1) = mesh.point(vd).y();
            data->m_positive_vertices(i,2) = mesh.point(vd).z();
            vertex_map[vd] = i;
            i++;
        }
        i=0;
        for(face_descriptor fd : faces(mesh)){
            auto half_edge = halfedge(fd,mesh);
            auto vertices_around_face = CGAL::vertices_around_face(half_edge,mesh);
            int j = 0;
            for(auto vertex : vertices_around_face){
                data->m_positive_faces(i,j++) = vertex_map[vertex];
                if(j >= 3) break;
            }
            ++i;
        }

    }
    void SurfaceOffset::convertToOffsetData(Mesh& positive_mesh,Mesh& negative_mesh,std::unique_ptr<SurfaceOffsetData>& data)
    {
        if(m_offset_param->m_offset > 0){
            int v_size = positive_mesh.number_of_vertices();
            int f_size = positive_mesh.number_of_faces();
            if(v_size != 0 && f_size != 0){
                data->m_positive_vertices.resize(v_size,3);
                data->m_positive_faces.resize(f_size, 3);
                
                // 遍历所有顶点
                std::map<vertex_descriptor,int> vertex_map;
                int i = 0;
                for(vertex_descriptor vd : vertices(positive_mesh)){
                    data->m_positive_vertices(i,0) = positive_mesh.point(vd).x();
                    data->m_positive_vertices(i,1) = positive_mesh.point(vd).y();
                    data->m_positive_vertices(i,2) = positive_mesh.point(vd).z();
                    vertex_map[vd] = i;
                    i++;
                }
    
                i=0;
                for(face_descriptor fd : faces(positive_mesh)){
                    auto half_edge = halfedge(fd,positive_mesh);
                    auto vertices_around_face = CGAL::vertices_around_face(half_edge,positive_mesh);
                    int j = 0;
                    for(auto vertex : vertices_around_face){
                        data->m_positive_faces(i,j++) = vertex_map[vertex];
                        if(j >= 3) break;
                    }
                    ++i;
                }
            } 
        }else{
            int v_size = negative_mesh.number_of_vertices();
            int f_size = negative_mesh.number_of_faces();
            if(v_size != 0 && f_size != 0){
                data->m_negative_vertices.resize(v_size,3);
                data->m_negative_faces.resize(f_size, 3);
                
                // 遍历所有顶点
                std::map<vertex_descriptor,int> negative_vertex_map;
                int i = 0;
                for(vertex_descriptor vd : vertices(negative_mesh)){
                    data->m_negative_vertices(i,0) = negative_mesh.point(vd).x();
                    data->m_negative_vertices(i,1) = negative_mesh.point(vd).y();
                    data->m_negative_vertices(i,2) = negative_mesh.point(vd).z();
                    negative_vertex_map[vd] = i;
                    i++;
                }
                i=0;
                for(face_descriptor fd : faces(negative_mesh)){
                    auto half_edge = halfedge(fd,negative_mesh);
                    auto vertices_around_face = CGAL::vertices_around_face(half_edge,negative_mesh);
                    int j = 0;
                    for(auto vertex : vertices_around_face){
                        data->m_negative_faces(i,j++) = negative_vertex_map[vertex];
                        if(j >= 3) break;
                    }
                    ++i;
                }
            }
        }
       
    }
    void SurfaceOffset::generateBoundaryTube(ParticleList& particles,
        float radius, float voxelSize,
        std::vector<openvdb::Vec3s>& outVertices,
        std::vector<openvdb::Vec4I>& outQuads)
    {
        const float halfWidth = 3.0f;
        openvdb::FloatGrid::Ptr ls = openvdb::createLevelSet<openvdb::FloatGrid>(voxelSize, halfWidth);
        openvdb::tools::ParticlesToLevelSet<openvdb::FloatGrid> raster(*ls);

        raster.setGrainSize(1);//a value of zero disables threading
        raster.rasterizeSpheres(particles);
        raster.finalize();
        openvdb::tools::volumeToMesh(
        *ls,                  // 输入网格
        outVertices,             // 输出顶点
        outQuads,            // 输出三角形
        0.f                  // 等值面值（0表示提取零等值面）
        );

    }
    void SurfaceOffset::getNoClosedOffsetMesh2(Mesh& closed_mesh, Mesh& no_closed_mesh, Mesh& positive_mesh, Mesh& negative_mesh)
    {
        // 提取边界线段
        std::vector<halfedge_descriptor> border_cycles;
        PMP::extract_boundary_cycles(no_closed_mesh, std::back_inserter(border_cycles));
        
        // 遍历每条边界半边，查找完整封闭边界
        std::map<halfedge_descriptor,Mesh> tube_mesh_map;
        const float radius = std::abs(m_offset_param->m_offset)*1.1;
        const float step = radius * 0.5;
        for (const auto& he : border_cycles) {
            halfedge_descriptor current_he = he;
            ParticleList particles;
            do {
                auto spt = no_closed_mesh.point(source(current_he, no_closed_mesh));
                auto ept = no_closed_mesh.point(target(current_he, no_closed_mesh));
                double distance = std::sqrt(CGAL::squared_distance(spt,ept));
                particles.add(Vec3s(spt.x(),spt.y(),spt.z()),radius);

                if(distance > step){
                    for(double t = 0; t < distance; t += step){
                        auto pt = spt + (ept - spt)*t/distance;
                        particles.add(Vec3s(pt.x(),pt.y(),pt.z()),radius);
                    }
                }
               
                current_he = next(current_he, no_closed_mesh);
            } while (current_he != he); // 回到起点时结束循环 
            particles.add(particles.pos(particles.size()-1),radius); 
            
            std::vector<Vec3s> outVertices;
            std::vector<Vec3I> outTris;
            std::vector<Vec4I> outQuads;
            generateBoundaryTube(particles,radius,1.0f,outVertices,outQuads);
            Mesh tube_mesh;
            convertToCGALMesh(outVertices,outTris,outQuads,tube_mesh);
            tube_mesh_map.insert(std::make_pair(he,tube_mesh));
        }
        for(auto& tube_mesh : tube_mesh_map){                       
            CGAL::Polygon_mesh_processing::split(closed_mesh,tube_mesh.second);
        }
       // 为closed_mesh构建面片AABB树
       FaceAABBTree face_aabb_tree(faces(closed_mesh).first, faces(closed_mesh).second,closed_mesh);
       face_aabb_tree.accelerate_distance_queries ();
       // 计算面片法向量
       std::map<halfedge_descriptor,face_descriptor> intersected_face_map;
       for(const auto& he : border_cycles){
           auto halfedge = opposite(he, no_closed_mesh);
           auto v0 = source(halfedge, no_closed_mesh);
           auto v1 = target(halfedge, no_closed_mesh);
           auto v2 = target(next(halfedge, no_closed_mesh), no_closed_mesh);
           Vector_3 normal = CGAL::cross_product(
               no_closed_mesh.point(v1) - no_closed_mesh.point(v0),
               no_closed_mesh.point(v2) - no_closed_mesh.point(v0)
           );
           normal = normal / std::sqrt(normal.squared_length());
           Ray_3 ray(no_closed_mesh.point(v0), normal);
           auto intersections = face_aabb_tree.any_intersected_primitive(ray);
           if(intersections.has_value()){
                intersected_face_map.insert(std::make_pair(he,intersections.value()));
           }
       }

       std::set<face_descriptor> detected_faces;
       for(auto& tube_mesh : tube_mesh_map){
            CGAL::Side_of_triangle_mesh<Mesh, Kernel> inside(tube_mesh.second);

            // 用于记录已访问的面片，避免重复处理
            std::set<face_descriptor> visited_faces;
            // 用于存储需要进一步检查的面片队列
            std::queue<face_descriptor> faces_to_check;
            
            faces_to_check.push(intersected_face_map[tube_mesh.first]);
            visited_faces.insert(intersected_face_map[tube_mesh.first]);

            while(!faces_to_check.empty()) {
                face_descriptor current_face = faces_to_check.front();
                faces_to_check.pop();
                
                // 计算当前面片的形心
                auto he = halfedge(current_face, closed_mesh);
                auto vertices_around_face = CGAL::vertices_around_face(he, closed_mesh);
                
                double centroid_x = 0.0;
                double centroid_y = 0.0;
                double centroid_z = 0.0;
                for(const auto& vertex : vertices_around_face) {
                    centroid_x = centroid_x + closed_mesh.point(vertex).x();
                    centroid_y = centroid_y + closed_mesh.point(vertex).y();
                    centroid_z = centroid_z + closed_mesh.point(vertex).z();
                }
                centroid_x = centroid_x / 3.0;
                centroid_y = centroid_y / 3.0;
                centroid_z = centroid_z / 3.0;
                Point_3 centroid(centroid_x, centroid_y, centroid_z);
                
                CGAL::Bounded_side res = inside(centroid);
                if(res == CGAL::ON_BOUNDED_SIDE ){
                    detected_faces.insert(current_face);
                    // 遍历当前面片的所有邻域面片
                    for(const auto& vertex : vertices_around_face) {
                        // 遍历该顶点的所有邻接面片
                        for(auto face_around_vertex : faces_around_target(halfedge(vertex, closed_mesh), closed_mesh)) {
                            if(face_around_vertex != closed_mesh.null_face() && 
                               visited_faces.find(face_around_vertex) == visited_faces.end()) {
                                
                                // 将邻域面片加入队列进行后续检查
                                faces_to_check.push(face_around_vertex);
                                visited_faces.insert(face_around_vertex);
                            }
                        }
                    }
                }
            }
        }
        
        for(auto fd : detected_faces){
            closed_mesh.remove_face(fd);
        }
        closed_mesh.collect_garbage();

        getPositiveNegativeOffsetMesh(closed_mesh,no_closed_mesh,positive_mesh,negative_mesh);
        
    }
    void SurfaceOffset::getPositiveNegativeOffsetMesh(Mesh& closed_mesh,Mesh& no_closed_mesh, Mesh& positive_mesh, Mesh& negative_mesh)
    {
        std::vector<Mesh> connected_components;
        CGAL::Polygon_mesh_processing::split_connected_components(closed_mesh,connected_components);
        if(connected_components.size() == 2){

            FaceAABBTree face_aabb_tree(faces(no_closed_mesh).first, faces(no_closed_mesh).second,no_closed_mesh);
            face_aabb_tree.accelerate_distance_queries ();
            
            auto& mesh = connected_components[0];
            auto he = mesh.halfedge(*(mesh.faces().first));
            
            double centroid_x = 0.0;
            double centroid_y = 0.0;
            double centroid_z = 0.0;
            for(const auto& vertex : CGAL::vertices_around_face(he, mesh)) {
                centroid_x = centroid_x + mesh.point(vertex).x();
                centroid_y = centroid_y + mesh.point(vertex).y();
                centroid_z = centroid_z + mesh.point(vertex).z();
            }
            centroid_x = centroid_x / 3.0;
            centroid_y = centroid_y / 3.0;
            centroid_z = centroid_z / 3.0;
            Point_3 centroid(centroid_x, centroid_y, centroid_z);
            auto closest_face = face_aabb_tree.closest_point_and_primitive(centroid);

            Vector_3 normal,no_closed_normal;
            {
                auto v0 = source(he, mesh);
                auto v1 = target(he, mesh);
                auto v2 = target(next(he, mesh), mesh);
                normal = CGAL::cross_product(
                    mesh.point(v1) - mesh.point(v0),
                    mesh.point(v2) - mesh.point(v0)
                );
            }
                      
            {
                auto he = no_closed_mesh.halfedge(closest_face.second);
                auto v0 = source(he, no_closed_mesh);
                auto v1 = target(he, no_closed_mesh);
                auto v2 = target(next(he, no_closed_mesh), no_closed_mesh);
                no_closed_normal = CGAL::cross_product(
                    no_closed_mesh.point(v1) - no_closed_mesh.point(v0),
                    no_closed_mesh.point(v2) - no_closed_mesh.point(v0)
                );
            }
            if(normal * no_closed_normal < 0){
                positive_mesh = mesh;
                negative_mesh = connected_components[1];
            }else{
                negative_mesh = mesh;
                positive_mesh = connected_components[1];
            }
            
            
        }else{
            polygui::g_logger->addLog("Error: Unsupported connected components size.\n");
            return;
        }

    }
    // void SurfaceOffset::getNoClosedOffsetMesh(Mesh& closed_mesh,Mesh& no_closed_mesh,Mesh& positive_mesh,Mesh& negative_mesh)
    // {
    //     // 为closed_mesh构建面片AABB树
    //     FaceAABBTree face_aabb_tree(faces(closed_mesh).first, faces(closed_mesh).second,closed_mesh);
    //     // 提取边界线段
    //     std::vector<halfedge_descriptor> border_cycles;
    //     PMP::extract_boundary_cycles(no_closed_mesh, std::back_inserter(border_cycles));
        
    //     // 遍历每条边界半边，查找完整封闭边界
    //     std::vector<Segment_3> boundary_segments;
    //     for (const auto& he : border_cycles) {
    //         halfedge_descriptor current_he = he;
    //         do {
    //             boundary_segments.push_back(Segment_3(no_closed_mesh.point(source(current_he, no_closed_mesh)),
    //             no_closed_mesh.point(target(current_he, no_closed_mesh))));
    //             current_he = next(current_he, no_closed_mesh);
    //         } while (current_he != he); // 回到起点时结束循环            
    //     }
        
    //     polygui::g_logger->addLog("Found %d boundary segments\n", boundary_segments.size());

    //     // 计算面片法向量
    //     std::vector<face_descriptor> intersected_face_descriptors;
    //     for(const auto& he : border_cycles){
    //         auto halfedge = opposite(he, no_closed_mesh);
    //         auto v0 = source(halfedge, no_closed_mesh);
    //         auto v1 = target(halfedge, no_closed_mesh);
    //         auto v2 = target(next(halfedge, no_closed_mesh), no_closed_mesh);
    //         Vector_3 normal = CGAL::cross_product(
    //             no_closed_mesh.point(v1) - no_closed_mesh.point(v0),
    //             no_closed_mesh.point(v2) - no_closed_mesh.point(v0)
    //         );
    //         normal = normal / std::sqrt(normal.squared_length());
    //         Ray_3 ray(no_closed_mesh.point(v0), normal);
    //         auto intersections = face_aabb_tree.any_intersected_primitive(ray);
    //         if(intersections.has_value()){
    //             intersected_face_descriptors.push_back(intersections.value());
    //         }
    //     }
        
    //     // 定义距离阈值A
    //     const double distance_threshold_A = m_offset_param->m_offset * m_offset_param->m_offset*2; // 可以根据需要调整这个值
        
    //     // 用于记录已访问的面片，避免重复处理
    //     std::set<face_descriptor> visited_faces;
    //     // 用于存储需要进一步检查的面片队列
    //     std::queue<face_descriptor> faces_to_check;
    //     std::set<face_descriptor> detected_faces;
    //     // 初始化队列
    //     for(face_descriptor fd : intersected_face_descriptors) {
    //         faces_to_check.push(fd);
    //         visited_faces.insert(fd);
    //     }
        
       
    //     while(!faces_to_check.empty()) {
    //         face_descriptor current_face = faces_to_check.front();
    //         faces_to_check.pop();
            
    //         // 计算当前面片的形心
    //         auto he = halfedge(current_face, closed_mesh);
    //         auto vertices_around_face = CGAL::vertices_around_face(he, closed_mesh);
            
    //         double centroid_x = 0.0;
    //         double centroid_y = 0.0;
    //         double centroid_z = 0.0;
    //         for(const auto& vertex : vertices_around_face) {
    //             centroid_x = centroid_x + closed_mesh.point(vertex).x();
    //             centroid_y = centroid_y + closed_mesh.point(vertex).y();
    //             centroid_z = centroid_z + closed_mesh.point(vertex).z();
    //         }
    //         centroid_x = centroid_x / 3.0;
    //         centroid_y = centroid_y / 3.0;
    //         centroid_z = centroid_z / 3.0;
    //         Point_3 centroid(centroid_x, centroid_y, centroid_z);
            
    //         SegmentAABBTree segment_aabb_tree(boundary_segments.begin(), boundary_segments.end());
    //         double min_distance = segment_aabb_tree.squared_distance(centroid);
           
    //         // 如果距离小于阈值A，继续检查邻域三角形
    //         if(min_distance <= distance_threshold_A) {
    //             detected_faces.insert(current_face);
    //             // 遍历当前面片的所有邻域面片
    //             for(const auto& vertex : vertices_around_face) {
    //                 // 遍历该顶点的所有邻接面片
    //                 for(auto face_around_vertex : faces_around_target(halfedge(vertex, closed_mesh), closed_mesh)) {
    //                     if(face_around_vertex != closed_mesh.null_face() && 
    //                        visited_faces.find(face_around_vertex) == visited_faces.end()) {
                            
    //                         // 将邻域面片加入队列进行后续检查
    //                         faces_to_check.push(face_around_vertex);
    //                         visited_faces.insert(face_around_vertex);
    //                     }
    //                 }
    //             }
    //         }
    //     }
        
    //     polygui::g_logger->addLog("Neighborhood traversal completed. Visited %d faces total\n", visited_faces.size());
        
    //     for(auto fd : detected_faces){
    //         closed_mesh.remove_face(fd);
    //         // auto he = halfedge(fd, closed_mesh);
    //         // auto vertices_around_face = CGAL::vertices_around_face(he, closed_mesh);
    //         // for(const auto& vertex : vertices_around_face){
    //         //     visited_vertex.insert(vertex);
    //         // }
    //     }
    //     closed_mesh.collect_garbage();
        
    // }
}