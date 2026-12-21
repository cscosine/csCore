#pragma once
#include <Eigen/Dense>
#include <csCore/csCoreAssert.hpp>
#include <csCore/eigenUtils/IsometryMatrix.hpp>
#include <csCore/eigenUtils/MatrixShape_impl.hpp>
#include <csCore/eigenUtils/RotationMatrix_impl.hpp>

namespace csCore {
namespace eigenUtils {

namespace _private {
template <Eigen::Index size, class Derived>
bool isValidIsometryMatrix(Eigen::MatrixBase<Derived> const &transf, typename Derived::Scalar precision) {
  using S = typename Derived::Scalar;

  CSCORE_ASSERT_DEBUG(precision >= S(0), "precision needs to be non negative");

  Eigen::Matrix<S, size + 1, size + 1> const t = transf; // read once: an expression input is evaluated a single time

  if (!_private::isValidRotationMatrix<size>(t.template topLeftCorner<size, size>(), precision)) {
    return false;
  }

  if (!t.template topRightCorner<size, 1>().allFinite()) {
    return false;
  }

  // the last row exactly [0 ... 0 1]: these values are set, not computed (a NaN fails)
  Eigen::Matrix<S, 1, size + 1> lastRow{Eigen::Matrix<S, 1, size + 1>::Zero()};
  lastRow(size) = S(1);
  return t.template bottomRows<1>() == lastRow;
}

} // namespace _private

template <class Derived>
bool isValidIsometryMatrix2D(Eigen::MatrixBase<Derived> const &transf, typename Derived::Scalar precision) {
  CSCORE_ASSERT_DEBUG(
      csCore::eigenUtils::isSameSizeStaticOrDynamic(transf, (Eigen::Matrix<typename Derived::Scalar, 3, 3>())),
      "transf required to be 3x3");

  return _private::isValidIsometryMatrix<2>(transf, precision);
}

template <class S> bool isValidIsometryMatrix2D(Eigen::Transform<S, 2, Eigen::Isometry> const &transf, S precision) {
  return isValidIsometryMatrix2D(transf.matrix(), precision);
}

template <class Derived>
bool isValidIsometryMatrix3D(Eigen::MatrixBase<Derived> const &transf, typename Derived::Scalar precision) {
  CSCORE_ASSERT_DEBUG(
      csCore::eigenUtils::isSameSizeStaticOrDynamic(transf, (Eigen::Matrix<typename Derived::Scalar, 4, 4>())),
      "transf required to be 4x4");

  return _private::isValidIsometryMatrix<3>(transf, precision);
}

/// @brief isValidIsometryMatrix3D accepting a Eigen::Transform
template <class S> bool isValidIsometryMatrix3D(Eigen::Transform<S, 3, Eigen::Isometry> const &transf, S precision) {
  return isValidIsometryMatrix3D(transf.matrix(), precision);
}

} // namespace eigenUtils
} // namespace csCore
