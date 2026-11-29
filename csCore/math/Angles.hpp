#pragma once
#include <cmath>
#include <csCore/core/BasicTypes.hpp>
#include <csCore/csCoreAssert.hpp>
#include <type_traits>

namespace csCore {
namespace math {

/// @brief pi rounded to the nearest T (as C++20 std::numbers::pi_v), for every floating-point T (float32_t, float64_t,
/// long double): the literal has more digits than any of them
template <class T, class = std::enable_if_t<std::is_floating_point<T>::value>>
inline constexpr T pi_v = static_cast<T>(3.141592653589793238462643383279502884L);

/// @return in degrees to radians: in * (pi / 180), one rounding of the product (within 0.6 eps)
template <class T, class RetType = T>
std::enable_if_t<csCore::core::is_float32_or_64_t<T>::value, RetType> degToRad(T in) {
  CSCORE_ASSERT_SAFE_MATH(std::isfinite(in), "degToRad: input must be a finite number");

  constexpr T kRadPerDeg = pi_v<T> / T(180);
  return in * kRadPerDeg;
}

/// @return in radians to degrees: in * (180 / pi), one rounding of the product (within 1 eps)
template <class T, class RetType = T>
std::enable_if_t<csCore::core::is_float32_or_64_t<T>::value, RetType> radToDeg(T in) {
  CSCORE_ASSERT_SAFE_MATH(std::isfinite(in), "radToDeg: input must be a finite number");

  constexpr T kDegPerRad = T(180) / pi_v<T>;
  return in * kDegPerRad;
}

/// @return the angle in (-pi, pi] equivalent to in: in itself when |in| < pi_v<T> (exact, no trigonometry), else
/// atan2(sin(in), cos(in)), accurate for any finite in (the range reduction of sin and cos is exact). The result is
/// within [-pi_v<T>, pi_v<T>]: pi_v<float> is above pi, so it is wrapped to a value near -pi
template <class T, class RetType = T>
std::enable_if_t<csCore::core::is_float32_or_64_t<T>::value, RetType> wrapToPi(T in) {
  using std::abs;
  using std::atan2;
  using std::cos;
  using std::sin;

  CSCORE_ASSERT_SAFE_MATH(std::isfinite(in), "wrapToPi: input must be a finite number");

  if (abs(in) < pi_v<T>) {
    return in;
  }
  return atan2(sin(in), cos(in));
}

/// @return the angle from reference to target, in (-pi, pi]: wrapToPi(target - reference), equivalent to
/// log(R(reference)^T * R(target)). For close angles the difference is exact (Sterbenz), so is the result; the
/// difference must be finite
template <class T, class RetType = T>
std::enable_if_t<csCore::core::is_float32_or_64_t<T>::value, RetType> angleDistance(T reference, T target) {
  CSCORE_ASSERT_SAFE_MATH(std::isfinite(reference), "angleDistance: reference must be a finite number");
  CSCORE_ASSERT_SAFE_MATH(std::isfinite(target), "angleDistance: target must be a finite number");

  return wrapToPi<T, RetType>(target - reference);
}

} // namespace math
} // namespace csCore
