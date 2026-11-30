#include <csCore/core/BasicTypes.hpp>
#include <csCore/eigenUtils/IsometryMatrix_impl.hpp>
#include <csCore/eigenUtils/RotationMatrix_impl.hpp>
#include <csCore/testUtils/AssertCatch2.hpp>
#include <limits>

namespace csCore {
namespace eigenUtils {

namespace {

/// @brief the coefficients of the identity for the first rows * cols reads, 2 after: an expression that gives a
/// rotation (or an isometry) only when it is read once
template <class S> class IdentityReadOnce {
public:
  IdentityReadOnce(Eigen::Index size, int &reads) : m_size{size}, m_reads{&reads} {}
  S operator()(Eigen::Index row, Eigen::Index col) const {
    ++*m_reads;
    if (*m_reads > m_size * m_size) {
      return S(2);
    }
    return row == col ? S(1) : S(0);
  }

private:
  Eigen::Index m_size;
  int *m_reads;
};

} // namespace

TEMPLATE_TEST_CASE("Rotation and isometry checks reject non-finite values", "[eigenUtils]", float32_t, float64_t) {
  using S = TestType;
  for (S const bad : {std::numeric_limits<S>::quiet_NaN(), std::numeric_limits<S>::infinity()}) {
    CAPTURE(bad);
    Eigen::Matrix<S, 2, 2> r2{Eigen::Matrix<S, 2, 2>::Identity()};
    r2(0, 1) = bad;
    REQUIRE(!isValidRotationMatrix2D(r2));

    Eigen::Matrix<S, 3, 3> r3{Eigen::Matrix<S, 3, 3>::Identity()};
    r3(2, 2) = bad;
    REQUIRE(!isValidRotationMatrix3D(r3));

    // the translation
    Eigen::Matrix<S, 3, 3> t2{Eigen::Matrix<S, 3, 3>::Identity()};
    t2(1, 2) = bad;
    REQUIRE(!isValidIsometryMatrix2D(t2));

    Eigen::Matrix<S, 4, 4> t3{Eigen::Matrix<S, 4, 4>::Identity()};
    t3(0, 3) = bad;
    REQUIRE(!isValidIsometryMatrix3D(t3));

    // the last row
    t3(0, 3) = S(1);
    t3(3, 1) = bad;
    REQUIRE(!isValidIsometryMatrix3D(t3));
    t3(3, 1) = S(0);
    t3(3, 3) = bad;
    REQUIRE(!isValidIsometryMatrix3D(t3));
  }
}

TEMPLATE_TEST_CASE("Rotation and isometry checks read their input once", "[eigenUtils]", float32_t, float64_t) {
  using S = TestType;
  int reads = 0;
  REQUIRE(isValidRotationMatrix2D(Eigen::Matrix<S, 2, 2>::NullaryExpr(2, 2, IdentityReadOnce<S>{2, reads})));
  reads = 0;
  REQUIRE(isValidRotationMatrix3D(Eigen::Matrix<S, 3, 3>::NullaryExpr(3, 3, IdentityReadOnce<S>{3, reads})));
  reads = 0;
  REQUIRE(isValidIsometryMatrix2D(Eigen::Matrix<S, 3, 3>::NullaryExpr(3, 3, IdentityReadOnce<S>{3, reads})));
  reads = 0;
  REQUIRE(isValidIsometryMatrix3D(Eigen::Matrix<S, 4, 4>::NullaryExpr(4, 4, IdentityReadOnce<S>{4, reads})));
}

TEMPLATE_TEST_CASE("Rotation check of a computed rotation", "[eigenUtils]", float32_t, float64_t) {
  using S = TestType;
  for (S const angle : {S(1e-6), S(0.3), S(1.5), S(3.1)}) {
    CAPTURE(angle);
    Eigen::Matrix<S, 3, 1> const axis = Eigen::Matrix<S, 3, 1>(S(1), S(-2), S(3)).normalized();
    Eigen::Matrix<S, 3, 3> const r = Eigen::AngleAxis<S>(angle, axis).toRotationMatrix();
    REQUIRE(isValidRotationMatrix3D(r));
    REQUIRE(isValidRotationMatrix2D(Eigen::Rotation2D<S>(angle).toRotationMatrix()));
    Eigen::Matrix<S, 4, 4> t{Eigen::Matrix<S, 4, 4>::Identity()};
    t.template topLeftCorner<3, 3>() = r;
    t.template topRightCorner<3, 1>() << S(1), S(-100), S(1e6);
    REQUIRE(isValidIsometryMatrix3D(t));
  }
}

} // namespace eigenUtils
} // namespace csCore
