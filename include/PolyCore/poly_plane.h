#ifndef POLY_PLANE_H
#define POLY_PLANE_H

#include "poly_vector.h"
#include <array>
#include "poly_geom.h"

namespace polycore {

/**
 * @class PolyPlane
 * @brief Represents a 3D plane in point-normal or normal-intercept form
 */
class PolyPlane :public PolyGeom {
public:
    /**
     * @brief Default constructor (creates XY plane)
     */
    PolyPlane();

    PolyPlane(const std::array<float,3>& point, const std::array<float,3>& normal);

    /**
     * @brief Construct plane using point-normal form
     * @param point A point on the plane
     * @param normal Normal vector of the plane
     */
    PolyPlane(const Point3d& point, const Vector3d& normal);

    /**
     * @brief Construct plane using normal-intercept form
     * @param normal Normal vector of the plane
     * @param intercept Intercept value (d in the plane equation ax+by+cz+d=0)
     */
    PolyPlane(const Vector3d& normal, double intercept);
    PolyPlane(const std::array<float,3>& normal, double intercept);
    /**
     * @brief Get the normal vector of the plane
     * @return Normalized normal vector
     */
    const Vector3d& getNormal() const {return m_normal;};

    /**
     * @brief Get the intercept value (d)
     * @return Plane intercept value
     */
    double getIntercept() const;

    /**
     * @brief Get the closest point on the plane to the origin
     * @return The closest point to the origin on the plane
     */
    Point3d getClosestPointToOrigin() const;

    /**
     * @brief Calculate distance from a point to the plane
     * @param point The point to calculate distance from
     * @return Signed distance to the plane
     */
    double distanceToPoint(const Point3d& point) const;

    std::pair<Vector3d, Vector3d> getBaseVectors() const;

    std::string toString() const;

    virtual void registerGeom(const std::string& name) override;
    virtual void updateVertices() override;
    Matrix3d getFrameMatrix(Vector3d first_dir = Vector3d::UnitY()) const;
private:
    Vector3d m_normal; ///< Unit normal vector of the plane
    double m_d;      ///< Intercept value (d in ax+by+cz+d=0)
};

} // namespace polycore

#endif // POLY_PLANE_H