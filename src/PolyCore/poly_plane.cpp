#include "PolyCore/poly_plane.h"
#include <iostream>
#include <iomanip>
#include <sstream>

namespace polycore {

PolyPlane::PolyPlane() 
    : m_normal(0, 0, 1), m_d(0) {}
PolyPlane::PolyPlane(const std::array<float,3>& point, const std::array<float,3>& normal)
{
    m_normal = Vector3d(normal[0], normal[1], normal[2]);
    m_d = -m_normal.dot(Point3d(point[0], point[1], point[2]));
}
PolyPlane::PolyPlane(const Point3d& point, const Vector3d& normal)
    : m_normal(normal.normalized()), m_d(-m_normal.dot(point)) {}

PolyPlane::PolyPlane(const Vector3d& normal, double intercept)
    : m_normal(normal.normalized()), m_d(intercept) {}

PolyPlane::PolyPlane(const std::array<float,3>& normal, double intercept)
    : m_d(intercept) {
        m_normal = Vector3d(normal[0], normal[1], normal[2]);
}

double PolyPlane::getIntercept() const { 
    return m_d; 
}
void PolyPlane::registerGeom(const std::string& name){
    m_name = name;
}
void PolyPlane::updateVertices()
{
    auto transform = m_structure->getTransform();
}
double PolyPlane::distanceToPoint(const Point3d& point) const {
    return m_normal.dot(point) + m_d;
}
Matrix3d PolyPlane::getFrameMatrix(Vector3d first_dir) const
{
    // 创建平面上的局部坐标系
    Vector3d uAxis, vAxis;
    
    Vector3d auxVector;
    if (m_normal.cross(first_dir).norm() > 1e-6) {
        auxVector = first_dir;
    } else {
        auxVector = Vector3d::UnitX();
    }
    
    // 计算u轴（与法向量和辅助向量垂直）
    uAxis = m_normal.cross(auxVector).normalized();
    
    // 计算v轴（与法向量和u轴垂直）
    vAxis = m_normal.cross(uAxis).normalized();

    Matrix3d frame;
    frame << uAxis, vAxis, m_normal;
    
    return frame;
}
Point3d PolyPlane::getClosestPointToOrigin() const {
    return Point3d(-m_d * m_normal.x(), 
                  -m_d * m_normal.y(), 
                  -m_d * m_normal.z());
}

std::pair<Vector3d, Vector3d> PolyPlane::getBaseVectors() const
{
    polycore::Vector3d basis1;
    if (std::abs(m_normal.x()) > std::abs(m_normal.z()))
        basis1 = polycore::Vector3d(-m_normal.y(), m_normal.x(), 0.0).normalized();
    else
        basis1 = polycore::Vector3d(0.0, -m_normal.z(), m_normal.y()).normalized();
    polycore::Vector3d basis2 = m_normal.cross(basis1).normalized();
    basis1 = basis2.cross(m_normal).normalized();
    return std::make_pair(basis1, basis2);
}

 std::string PolyPlane::toString() const{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(3) << m_normal.x() << "*x + " << m_normal.y()<< "*y + "<< m_normal.z()<< "*z + " << m_d<<" = 0";
    return oss.str();
 }
} // namespace polycore