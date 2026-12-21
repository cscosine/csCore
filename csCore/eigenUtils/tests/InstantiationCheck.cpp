// every function of eigenUtils in float32_t and float64_t, compiled under strict warnings (not run): the installed
// headers check compiles the headers but instantiates no template
#include <csCore/core/BasicTypes.hpp> // IWYU pragma: keep (float32_t, float64_t of the instantiations)
#include <csCore/eigenUtils/IsometryMatrix_impl.hpp>
#include <csCore/eigenUtils/MatrixShape_impl.hpp>
#include <csCore/eigenUtils/RotationMatrix_impl.hpp>

namespace csCore::eigenUtils {

template <class S> bool instantiate() {
  Eigen::Matrix<S, 2, 2> const r2{Eigen::Matrix<S, 2, 2>::Identity()};
  Eigen::Matrix<S, 3, 3> const r3{Eigen::Matrix<S, 3, 3>::Identity()};
  Eigen::Matrix<S, 4, 4> const t3{Eigen::Matrix<S, 4, 4>::Identity()};
  return checkSizeEqual(r2, 2, 2) && isSameSizeStaticOrDynamic(r3, r3) && isSameSizeStaticOrDynamic<4, 4>(t3) &&
         isValidRotationMatrix2D(r2) && isValidRotationMatrix3D(r3) && isValidIsometryMatrix2D(r3) &&
         isValidIsometryMatrix3D(t3) && isValidIsometryMatrix2D(Eigen::Transform<S, 2, Eigen::Isometry>::Identity()) &&
         isValidIsometryMatrix3D(Eigen::Transform<S, 3, Eigen::Isometry>::Identity()) &&
         isValidRotationMatrix2D(nearestRotationMatrix2D(r2)) && isValidRotationMatrix3D(nearestRotationMatrix3D(r3));
}

template bool instantiate<float32_t>();
template bool instantiate<float64_t>();

} // namespace csCore::eigenUtils
