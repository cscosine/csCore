// every function of math in float32_t and float64_t, compiled under strict warnings (not run)
#include <csCore/core/BasicTypes.hpp> // IWYU pragma: keep (float32_t, float64_t of the instantiations)
#include <csCore/math/Angles.hpp>

namespace csCore::math {

template <class S> S instantiate(S a, S b) {
  return degToRad(a) + radToDeg(b) + wrapToPi(a) + angleDistance(a, b) + pi_v<S>;
}

template float32_t instantiate<float32_t>(float32_t, float32_t);
template float64_t instantiate<float64_t>(float64_t, float64_t);

// pi_v alone accepts every floating-point type
template <class S> S instantiatePi() { return pi_v<S>; }
template long double instantiatePi<long double>();

} // namespace csCore::math
