#ifndef POLY_VECTOR_H
#define POLY_VECTOR_H

#include <Eigen/Dense>
#include <Eigen/Core>
#include <glm/glm.hpp>

namespace polycore {

    using  Vector3d = Eigen::Vector3d;  ///< 3D vector type
    using  Point3d = Vector3d;   ///< 3D point type

    using Vector3i = Eigen::Vector3i;  ///< 3D vector type
    using Point3i = Vector3i;   ///< 3D point type

    using Vector2d = Eigen::Vector2d;  ///< 2D vector type
    using Point2d = Vector2d;   ///< 2D point type

    using Vector2i = Eigen::Vector2i;  ///< 2D vector type
    using Point2i = Vector2i;   ///< 2D point type

    using Matrix3d = Eigen::Matrix3d;
    // using  Vector3d = glm::vector3f;  ///< 3D vector type
    // using  Point3d = Vector3d;   ///< 3D point type

    // using Vector3i = glm::Vector3i;  ///< 3D vector type
    // using Point3i = Vector3i;   ///< 3D point type

    // using Vector2d = glm::Vector2d;  ///< 2D vector type
    // using Point2d = Vector2d;   ///< 2D point type

    // using Vector2i = glm::Vector2i;  ///< 2D vector type
    // using Point2i = Vector2i;   ///< 2D point type
}

#endif // POLY_VECTOR_H