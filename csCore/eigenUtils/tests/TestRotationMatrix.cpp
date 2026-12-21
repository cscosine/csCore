#include <Eigen/Geometry>
#include <array>
#include <csCore/core/BasicTypes.hpp>
#include <csCore/csCoreAssert.hpp>
#include <csCore/eigenUtils/RotationMatrix_impl.hpp>
#include <csCore/testUtils/AssertCatch2.hpp>
#include <limits>

namespace csCore {
namespace eigenUtils {

TEST_CASE("Rotation Matrix 2D", "[eigenUtils]") {
  using S = float32_t;

  // create a identity rotation matrix
  Eigen::Matrix<S, 2, 2> rI{Eigen::Matrix<S, 2, 2>::Identity()};
  REQUIRE(isValidRotationMatrix2D(rI));

  // change determinant sign
  rI(1, 1) = -1;
  REQUIRE(!isValidRotationMatrix2D(rI));

  // scale a bit
  rI(1, 1) = 1.05;
  REQUIRE(!isValidRotationMatrix2D(rI));

  // change precision to a big value
  REQUIRE(isValidRotationMatrix2D(rI, 10.0));

  // input parameters asserts
  if (csCore::Asserts::isAssertDebugEnabled()) {
    REQUIRE_ASSERT(isValidRotationMatrix2D(rI, -10.0));
    REQUIRE_ASSERT(isValidRotationMatrix2D(Eigen::MatrixX<S>(3, 3)));
  }
}

TEST_CASE("Rotation Matrix 3D", "[eigenUtils]") {
  using S = float32_t;

  // create a identity rotation matrix
  Eigen::Matrix<S, 3, 3> rI{Eigen::Matrix<S, 3, 3>::Identity()};
  REQUIRE(isValidRotationMatrix3D(rI));

  // change determinant sign
  rI(1, 1) = -1;
  REQUIRE(!isValidRotationMatrix3D(rI));

  // scale a bit
  rI(1, 1) = 1.05;
  REQUIRE(!isValidRotationMatrix3D(rI));

  // change precision to a big value
  REQUIRE(isValidRotationMatrix3D(rI, 10.0));

  // input parameters asserts
  if (csCore::Asserts::isAssertDebugEnabled()) {
    REQUIRE_ASSERT(isValidRotationMatrix3D(rI, -10.0));
    REQUIRE_ASSERT(isValidRotationMatrix3D(Eigen::MatrixX<S>(2, 2)));
  }
}

TEMPLATE_TEST_CASE("Nearest rotation matrix 2D", "[eigenUtils]", float32_t, float64_t) {
  using S = TestType;
  using M2 = Eigen::Matrix<S, 2, 2>;
  S const eps = std::numeric_limits<S>::epsilon();

  for (S const angle : {S(0), S(1e-6), S(0.5), S(-2), S(3.14159), S(-3.14159)}) {
    M2 const r0 = Eigen::Rotation2D<S>(angle).toRotationMatrix();

    // a valid rotation comes back within a few epsilon
    M2 const back = nearestRotationMatrix2D(r0);
    REQUIRE((back - r0).cwiseAbs().maxCoeff() <= S(4) * eps);

    // a scaled rotation comes back to the rotation
    REQUIRE((nearestRotationMatrix2D(S(2.5) * r0) - r0).cwiseAbs().maxCoeff() <= S(4) * eps);

    // a perturbed rotation: the result is a rotation, nearer to the input than r0
    M2 const m = r0 + S(1e-2) * M2::Random();
    M2 const r = nearestRotationMatrix2D(m);
    REQUIRE(isValidRotationMatrix2D(r, S(8) * eps));
    REQUIRE((r - m).norm() <= (r0 - m).norm());
  }

  if (csCore::Asserts::isAssertDebugEnabled()) {
    M2 reflection{M2::Identity()};
    reflection(1, 1) = -1;
    REQUIRE_ASSERT(nearestRotationMatrix2D(reflection));
    REQUIRE_ASSERT(nearestRotationMatrix2D(M2::Zero()));
    M2 nan{M2::Identity()};
    nan(0, 1) = std::numeric_limits<S>::quiet_NaN();
    REQUIRE_ASSERT(nearestRotationMatrix2D(nan));
    REQUIRE_ASSERT(nearestRotationMatrix2D(Eigen::MatrixX<S>::Identity(3, 3)));
  }
}

TEMPLATE_TEST_CASE("Nearest rotation matrix 3D", "[eigenUtils]", float32_t, float64_t) {
  using S = TestType;
  using M3 = Eigen::Matrix<S, 3, 3>;
  using M2 = Eigen::Matrix<S, 2, 2>;
  S const eps = std::numeric_limits<S>::epsilon();

  for (S const angle : {S(0), S(1e-6), S(0.5), S(-2), S(3.14159)}) {
    std::array<Eigen::Vector3<S>, 3> const axes{
        {Eigen::Vector3<S>::UnitZ(), Eigen::Vector3<S>(1, -2, 3).normalized(), Eigen::Vector3<S>::UnitX()}};
    for (Eigen::Vector3<S> const &axis : axes) {
      M3 const r0 = Eigen::AngleAxis<S>(angle, axis).toRotationMatrix();

      // a valid rotation comes back within a few epsilon
      M3 const back = nearestRotationMatrix3D(r0);
      REQUIRE((back - r0).cwiseAbs().maxCoeff() <= S(8) * eps);

      // a scaled rotation comes back to the rotation
      REQUIRE((nearestRotationMatrix3D(S(2.5) * r0) - r0).cwiseAbs().maxCoeff() <= S(8) * eps);

      // a perturbed rotation: the result is a rotation, nearer to the input than r0
      M3 const m = r0 + S(1e-2) * M3::Random();
      M3 const r = nearestRotationMatrix3D(m);
      REQUIRE(isValidRotationMatrix3D(r, S(16) * eps));
      REQUIRE((r - m).norm() <= (r0 - m).norm());
    }
  }

  // block diag(m2, 1): the 3D result is diag(the 2D result, 1)
  M2 const m2 = Eigen::Rotation2D<S>(S(0.7)).toRotationMatrix() + S(1e-2) * M2::Random();
  M3 m3{M3::Identity()};
  m3.template topLeftCorner<2, 2>() = m2;
  M3 expected{M3::Identity()};
  expected.template topLeftCorner<2, 2>() = nearestRotationMatrix2D(m2);
  REQUIRE((nearestRotationMatrix3D(m3) - expected).cwiseAbs().maxCoeff() <= S(16) * eps);

  if (csCore::Asserts::isAssertDebugEnabled()) {
    M3 reflection{M3::Identity()};
    reflection(2, 2) = -1;
    REQUIRE_ASSERT(nearestRotationMatrix3D(reflection));
    REQUIRE_ASSERT(nearestRotationMatrix3D(M3::Zero()));
    M3 inf{M3::Identity()};
    inf(1, 2) = std::numeric_limits<S>::infinity();
    REQUIRE_ASSERT(nearestRotationMatrix3D(inf));
    REQUIRE_ASSERT(nearestRotationMatrix3D(Eigen::MatrixX<S>::Identity(2, 2)));
  }
}

} // namespace eigenUtils
} // namespace csCore
