// A tour of csCore, a function for each component. It ends with 0 when every result is the expected one.

#include <csCore/assert/Assert.hpp>
#include <csCore/core/BasicTypes.hpp>
#include <csCore/core/OpenMP.hpp>
#include <csCore/eigenUtils/RotationMatrix_impl.hpp>
#include <csCore/format/Format.hpp>
#include <csCore/formatEigen/FormatEigen.hpp>
#include <csCore/language/Expected.hpp>
#include <csCore/math/Angles.hpp>
#include <csCore/namedType/NamedType.hpp>

#include <Eigen/Geometry>

#include <cmath>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

namespace {

constexpr float64_t kTolerance = 1e-12;

// namedType: a length is not an angle, and the call says which is which
using Meters = csCore::namedType::NamedType<float64_t, struct MetersTag>;
using Degrees = csCore::namedType::NamedType<float64_t, struct DegreesTag>;

// math, eigenUtils
Eigen::Vector2d walk(Meters distance, Degrees heading) {
  const Eigen::Matrix2d rotation = Eigen::Rotation2Dd(csCore::math::degToRad(heading.get())).toRotationMatrix();
  CS_ASSERT(csCore::eigenUtils::isValidRotationMatrix2D(rotation));
  return rotation * Eigen::Vector2d(distance.get(), 0.0);
}

// language: the result, or why there is none
csCore::language::expected<float64_t, std::string> squareRoot(float64_t value) {
  if (value < 0.0) {
    return csCore::language::make_unexpected(fmt::format("{} has no square root", value));
  }
  return std::sqrt(value);
}

// core: OpenMP where the compiler has it, a plain loop elsewhere
float64_t sumOfSquares(const std::vector<float64_t> &values) {
  float64_t sum = 0.0;
  const auto count = static_cast<std::ptrdiff_t>(values.size());
  CS_OMP(parallel for reduction(+ : sum))
  for (std::ptrdiff_t i = 0; i < count; ++i) {
    const float64_t value = values[static_cast<std::size_t>(i)];
    sum += value * value;
  }
  return sum;
}

bool check(const char *what, bool passed) {
  std::cout << what << (passed ? ": passed" : ": FAILED") << '\n';
  return passed;
}

} // namespace

int main() {
  const Eigen::Vector2d position = walk(Meters(2.0), Degrees(90.0));
  // format, formatEigen
  std::cout << fmt::format("2 m at 90 degrees: {}\n", Eigen::RowVector2d(position.transpose()));
  bool passed = check("math, eigenUtils, namedType", (position - Eigen::Vector2d(0.0, 2.0)).norm() < kTolerance);

  const auto root = squareRoot(9.0);
  const auto none = squareRoot(-1.0);
  std::cout << (none ? "a root of -1?" : none.error()) << '\n';
  passed = check("language", root.has_value() && std::abs(*root - 3.0) < kTolerance && !none.has_value()) && passed;

  std::cout << fmt::format("{} thread(s)\n", csCore::core::ompMaxThreads());
  passed = check("core", std::abs(sumOfSquares(std::vector<float64_t>(1000, 2.0)) - 4000.0) < kTolerance) && passed;

  std::cout << (passed ? "csCore: passed" : "csCore: FAILED") << '\n';
  return passed ? 0 : 1;
}
