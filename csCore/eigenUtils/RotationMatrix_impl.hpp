#pragma once
#include <Eigen/Dense>
#include <cmath>
#include <csCore/csCoreAssert.hpp>
#include <csCore/eigenUtils/MatrixShape_impl.hpp>
#include <csCore/eigenUtils/RotationMatrix.hpp>

namespace csCore {
namespace eigenUtils {

namespace _private {
template <Eigen::Index size, class Derived>
bool isValidRotationMatrix(Eigen::MatrixBase<Derived> const &rot, typename Derived::Scalar precision) {
  using S = typename Derived::Scalar;
  using std::abs;

  CSCORE_ASSERT_DEBUG(precision >= S(0), "precision needs to be non negative");

  Eigen::Matrix<S, size, size> const r = rot; // read once: an expression input is evaluated a single time

  // det(R) = 1 and R R^T = I (for a square matrix, R^T R = I follows); the comparisons are written so that a NaN fails
  if (!(abs(r.determinant() - S(1)) < precision)) {
    return false;
  }
  return (r * r.transpose() - Eigen::Matrix<S, size, size>::Identity()).isZero(precision);
}

} // namespace _private

template <class Derived>
bool isValidRotationMatrix2D(Eigen::MatrixBase<Derived> const &rot, typename Derived::Scalar precision) {
  CSCORE_ASSERT_DEBUG(
      csCore::eigenUtils::isSameSizeStaticOrDynamic(rot, (Eigen::Matrix<typename Derived::Scalar, 2, 2>())),
      "rot required to be 2x2");

  return _private::isValidRotationMatrix<2>(rot, precision);
}

template <class Derived>
bool isValidRotationMatrix3D(Eigen::MatrixBase<Derived> const &rot, typename Derived::Scalar precision) {
  CSCORE_ASSERT_DEBUG(
      csCore::eigenUtils::isSameSizeStaticOrDynamic(rot, (Eigen::Matrix<typename Derived::Scalar, 3, 3>())),
      "rot required to be 3x3");

  return _private::isValidRotationMatrix<3>(rot, precision);
}

template <class Derived>
Eigen::Matrix<typename Derived::Scalar, 2, 2> nearestRotationMatrix2D(Eigen::MatrixBase<Derived> const &rot) {
  using S = typename Derived::Scalar;
  using std::hypot;
  CSCORE_ASSERT_DEBUG(csCore::eigenUtils::isSameSizeStaticOrDynamic(rot, (Eigen::Matrix<S, 2, 2>())),
                      "rot required to be 2x2");

  Eigen::Matrix<S, 2, 2> const r = rot; // read once: an expression input is evaluated a single time
  CSCORE_ASSERT_DEBUG(r.allFinite() && r.determinant() > S(0), "rot required to be finite with det > 0");

  // R = [c -s; s c] maximizes trace(R^T rot) = c a + s b: (c, s) = (a, b) / |(a, b)|, and |(a, b)|^2 =
  // |rot|_F^2 + 2 det(rot) > 0
  S const a = r(0, 0) + r(1, 1);
  S const b = r(1, 0) - r(0, 1);
  S const n = hypot(a, b);
  S const c = a / n;
  S const s = b / n;
  Eigen::Matrix<S, 2, 2> out;
  out << c, -s, s, c;
  return out;
}

template <class Derived>
Eigen::Matrix<typename Derived::Scalar, 3, 3> nearestRotationMatrix3D(Eigen::MatrixBase<Derived> const &rot) {
  using S = typename Derived::Scalar;
  CSCORE_ASSERT_DEBUG(csCore::eigenUtils::isSameSizeStaticOrDynamic(rot, (Eigen::Matrix<S, 3, 3>())),
                      "rot required to be 3x3");

  Eigen::Matrix<S, 3, 3> const r = rot; // read once: an expression input is evaluated a single time
  CSCORE_ASSERT_DEBUG(r.allFinite() && r.determinant() > S(0), "rot required to be finite with det > 0");

  // Jacobi SVD: accurate singular vectors. The sign fix keeps det(R) = +1 also when rounding flips det(U V^T)
  Eigen::JacobiSVD<Eigen::Matrix<S, 3, 3>, Eigen::ComputeFullU | Eigen::ComputeFullV> const svd(r);
  Eigen::Matrix<S, 3, 3> u = svd.matrixU();
  Eigen::Matrix<S, 3, 3> const v = svd.matrixV();
  if ((u * v.transpose()).determinant() < S(0)) {
    u.col(2) = -u.col(2);
  }
  return u * v.transpose();
}

} // namespace eigenUtils
} // namespace csCore
