#pragma once
#include <Eigen/Core>

namespace csCore {
namespace eigenUtils {

/// @brief check if a matrix is a valid 2D rotation matrix, i.e., det(R) = 1 and R*R^T = I, within a tolerance (each
/// coefficient of R*R^T - I and det(R) - 1 below precision); false if a coefficient is not finite
/// @param rot the rotation matrix
/// @param precision the tolerance
/// @throw if rot is not a 2x2 matrix or precision < 0 (DEBUG only)
template <class Derived>
bool isValidRotationMatrix2D(
    Eigen::MatrixBase<Derived> const &rot,
    typename Derived::Scalar precision = Eigen::NumTraits<typename Derived::Scalar>::dummy_precision());

/// @brief check if a matrix is a valid 3D rotation matrix, i.e., det(R) = 1 and R*R^T = I, within a tolerance (each
/// coefficient of R*R^T - I and det(R) - 1 below precision); false if a coefficient is not finite
/// @param rot the rotation matrix
/// @param precision the tolerance
/// @throw if rot is not a 3x3 matrix or precision < 0 (DEBUG only)
template <class Derived>
bool isValidRotationMatrix3D(
    Eigen::MatrixBase<Derived> const &rot,
    typename Derived::Scalar precision = Eigen::NumTraits<typename Derived::Scalar>::dummy_precision());

/// @brief the 2D rotation matrix nearest to rot in the Frobenius norm (orthogonal Procrustes): R = [c -s; s c] with
/// (c, s) the direction of (rot(0,0) + rot(1,1), rot(1,0) - rot(0,1)). Meant to remove the drift of a matrix that is a
/// rotation up to rounding or noise (e.g. after many products): a valid rotation comes back within a few epsilon
/// @param rot the matrix, a rotation up to a perturbation: det(rot) > 0 (a reflection has no nearest rotation worth
/// returning)
/// @throw if rot is not a 2x2 matrix or det(rot) <= 0 or not finite (DEBUG only)
template <class Derived>
Eigen::Matrix<typename Derived::Scalar, 2, 2> nearestRotationMatrix2D(Eigen::MatrixBase<Derived> const &rot);

/// @brief the 3D rotation matrix nearest to rot in the Frobenius norm (orthogonal Procrustes): rot = U S V^T (SVD),
/// R = U diag(1, 1, det(U V^T)) V^T. Meant to remove the drift of a matrix that is a rotation up to rounding or noise
/// (e.g. after many products): a valid rotation comes back within a few epsilon
/// @param rot the matrix, a rotation up to a perturbation: det(rot) > 0 (a reflection has no nearest rotation worth
/// returning)
/// @throw if rot is not a 3x3 matrix or det(rot) <= 0 or not finite (DEBUG only)
template <class Derived>
Eigen::Matrix<typename Derived::Scalar, 3, 3> nearestRotationMatrix3D(Eigen::MatrixBase<Derived> const &rot);

} // namespace eigenUtils
} // namespace csCore
