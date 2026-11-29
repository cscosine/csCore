#include <cmath>
#include <csCore/core/BasicTypes.hpp>
#include <csCore/csCoreAssert.hpp>
#include <csCore/math/Angles.hpp>
#include <csCore/testUtils/AssertCatch2.hpp>
#include <limits>

namespace csCore {
namespace math {

TEMPLATE_TEST_CASE("Angles Conversion", "[math]", float32_t, float64_t) {
  using S = TestType;
  // absolute for radians, relative for degrees (an absolute 10 eps is below one ulp of 450)
  S const PRECISION = std::numeric_limits<S>::epsilon() * 10.0;

  REQUIRE_THAT(degToRad<S>(-450), Catch::Matchers::WithinAbs(-5.0 * pi_v<double> / 2.0, PRECISION));
  REQUIRE_THAT(degToRad<S>(-360), Catch::Matchers::WithinAbs(-2.0 * pi_v<double>, PRECISION));
  REQUIRE_THAT(degToRad<S>(-270), Catch::Matchers::WithinAbs(-3.0 * pi_v<double> / 2.0, PRECISION));
  REQUIRE_THAT(degToRad<S>(-180), Catch::Matchers::WithinAbs(-pi_v<double>, PRECISION));
  REQUIRE_THAT(degToRad<S>(-90), Catch::Matchers::WithinAbs(-pi_v<double> / 2.0, PRECISION));
  REQUIRE_THAT(degToRad<S>(0), Catch::Matchers::WithinAbs(0, PRECISION));
  REQUIRE_THAT(degToRad<S>(90), Catch::Matchers::WithinAbs(pi_v<double> / 2.0, PRECISION));
  REQUIRE_THAT(degToRad<S>(180), Catch::Matchers::WithinAbs(pi_v<double>, PRECISION));
  REQUIRE_THAT(degToRad<S>(270), Catch::Matchers::WithinAbs(3.0 * pi_v<double> / 2.0, PRECISION));
  REQUIRE_THAT(degToRad<S>(360), Catch::Matchers::WithinAbs(2.0 * pi_v<double>, PRECISION));
  REQUIRE_THAT(degToRad<S>(450), Catch::Matchers::WithinAbs(5.0 * pi_v<double> / 2.0, PRECISION));

  REQUIRE_THAT(radToDeg<S>(-5.0 * pi_v<double> / 2.0),
               Catch::Matchers::WithinRel(-450.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(-2.0 * pi_v<double>), Catch::Matchers::WithinRel(-360.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(-3.0 * pi_v<double> / 2.0),
               Catch::Matchers::WithinRel(-270.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(-pi_v<double>), Catch::Matchers::WithinRel(-180.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(-pi_v<double> / 2.0), Catch::Matchers::WithinRel(-90.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(0), Catch::Matchers::WithinRel(0.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(pi_v<double> / 2.0), Catch::Matchers::WithinRel(90.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(pi_v<double>), Catch::Matchers::WithinRel(180.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(3.0 * pi_v<double> / 2.0),
               Catch::Matchers::WithinRel(270.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(2.0 * pi_v<double>), Catch::Matchers::WithinRel(360.0, static_cast<double>(PRECISION)));
  REQUIRE_THAT(radToDeg<S>(5.0 * pi_v<double> / 2.0),
               Catch::Matchers::WithinRel(450.0, static_cast<double>(PRECISION)));

  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(90)), Catch::Matchers::WithinAbs(degToRad<S>(90), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(179)), Catch::Matchers::WithinAbs(degToRad<S>(179), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(181)), Catch::Matchers::WithinAbs(degToRad<S>(-179), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(270)), Catch::Matchers::WithinAbs(degToRad<S>(-90), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(359)), Catch::Matchers::WithinAbs(degToRad<S>(-1), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(539)), Catch::Matchers::WithinAbs(degToRad<S>(179), PRECISION));

  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(-90)), Catch::Matchers::WithinAbs(degToRad<S>(-90), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(-179)), Catch::Matchers::WithinAbs(degToRad<S>(-179), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(-181)), Catch::Matchers::WithinAbs(degToRad<S>(179), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(-270)), Catch::Matchers::WithinAbs(degToRad<S>(90), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(-359)), Catch::Matchers::WithinAbs(degToRad<S>(1), PRECISION));
  REQUIRE_THAT(wrapToPi<S>(degToRad<S>(-539)), Catch::Matchers::WithinAbs(degToRad<S>(-179), PRECISION));

  REQUIRE_THAT(angleDistance<S>(degToRad<S>(0), degToRad<S>(30)),
               Catch::Matchers::WithinAbs(degToRad<S>(30), PRECISION));
  REQUIRE_THAT(angleDistance<S>(degToRad<S>(0), degToRad<S>(-30)),
               Catch::Matchers::WithinAbs(degToRad<S>(-30), PRECISION));

  REQUIRE_THAT(angleDistance<S>(degToRad<S>(30), degToRad<S>(30)),
               Catch::Matchers::WithinAbs(degToRad<S>(0), PRECISION));
  REQUIRE_THAT(angleDistance<S>(degToRad<S>(30), degToRad<S>(-30)),
               Catch::Matchers::WithinAbs(degToRad<S>(-60), PRECISION));
  REQUIRE_THAT(angleDistance<S>(degToRad<S>(30), degToRad<S>(60)),
               Catch::Matchers::WithinAbs(degToRad<S>(30), PRECISION));
  REQUIRE_THAT(angleDistance<S>(degToRad<S>(60), degToRad<S>(30)),
               Catch::Matchers::WithinAbs(degToRad<S>(-30), PRECISION));

  REQUIRE_THAT(angleDistance<S>(degToRad<S>(30), degToRad<S>(360 + 30)),
               Catch::Matchers::WithinAbs(degToRad<S>(0), PRECISION));
  REQUIRE_THAT(angleDistance<S>(degToRad<S>(30 + 720), degToRad<S>(360 + 60)),
               Catch::Matchers::WithinAbs(degToRad<S>(30), PRECISION));
}

TEMPLATE_TEST_CASE("Angles Conversion Safe Math", "[math]", float32_t, float64_t) {
  if (csCore::Asserts::isAssertSafeMathEnabled()) {
    using S = TestType;
    REQUIRE_ASSERT(radToDeg<S>(std::numeric_limits<S>::quiet_NaN()));

    REQUIRE_ASSERT(degToRad<S>(std::numeric_limits<S>::quiet_NaN()));

    REQUIRE_ASSERT(wrapToPi<S>(std::numeric_limits<S>::quiet_NaN()));

    REQUIRE_ASSERT(angleDistance<S>(std::numeric_limits<S>::quiet_NaN(), 1.0));
    REQUIRE_ASSERT(angleDistance<S>(1.0, std::numeric_limits<S>::quiet_NaN()));
  }

  // radToDeg<int>(90); //does not compile
  // radToDeg(90); //does not compile
}

TEMPLATE_TEST_CASE("pi_v", "[math]", float32_t, float64_t, long double) {
  using S = TestType;
  // pi rounded to the nearest S; acos(-1) in S agrees within 2 ulp (it need not be correctly rounded)
  REQUIRE(pi_v<S> == static_cast<S>(3.141592653589793238462643383279502884L));
  using std::acos;
  REQUIRE(std::abs(pi_v<S> - acos(S(-1))) <= S(4) * std::numeric_limits<S>::epsilon());
  REQUIRE(pi_v<float32_t> == 3.14159274f);
  REQUIRE(pi_v<float64_t> == 3.141592653589793);
}

TEMPLATE_TEST_CASE("degToRad within 1 eps", "[math]", float32_t, float64_t) {
  using S = TestType;
  // degToRad(d) = d * (pi / 180): one rounding of the product and one of the constant, measured <= 0.57 eps; the
  // reference in long double (where it is double, MSVC, the reference adds its own rounding: 2 eps)
  S const eps = std::numeric_limits<S>::epsilon() * (sizeof(long double) > sizeof(S) ? S(1) : S(2));
  for (int i = -7200; i <= 7200; ++i) {
    S const d = static_cast<S>(i) / S(10);
    long double const exact = static_cast<long double>(d) * 3.141592653589793238462643383279502884L / 180.0L;
    S const r = degToRad(d);
    if (i != 0) {
      CAPTURE(d);
      REQUIRE(std::abs(static_cast<long double>(r) - exact) <= static_cast<long double>(eps) * std::abs(exact));
    }
  }
  REQUIRE(degToRad(S(180)) == pi_v<S>);
  REQUIRE(degToRad(S(-90)) == -pi_v<S> / S(2));
  REQUIRE(radToDeg(pi_v<S>) == S(180));
  REQUIRE(radToDeg(S(0)) == S(0));
}

TEMPLATE_TEST_CASE("wrapToPi: a value in (-pi, pi) is returned unchanged", "[math]", float32_t, float64_t) {
  using S = TestType;
  for (S const a : {S(0), S(-0.0), S(1e-30), S(-1e-8), S(0.5), S(-1), S(3), S(-3), std::nextafter(pi_v<S>, S(0)),
                    -std::nextafter(pi_v<S>, S(0))}) {
    CAPTURE(a);
    REQUIRE(wrapToPi(a) == a);
  }
  // the result is in [-pi_v, pi_v] for any finite input
  for (S const a : {pi_v<S>, -pi_v<S>, S(2) * pi_v<S>, S(1e6), S(-1e6), std::numeric_limits<S>::max()}) {
    CAPTURE(a);
    S const w = wrapToPi(a);
    REQUIRE(w <= pi_v<S>);
    REQUIRE(w >= -pi_v<S>);
  }
}

TEMPLATE_TEST_CASE("angleDistance: close angles exactly", "[math]", float32_t, float64_t) {
  using S = TestType;
  // the difference of two close floating-point numbers is exact (Sterbenz): so is the distance; the rotation of one
  // by the other (5 trig calls) lost up to 1/|d| eps of it (7.5e7 eps in double at d = 1e-8)
  for (S const reference : {S(-3), S(-1), S(0.25), S(1), S(2.5), S(3)}) {
    for (S const d : {S(1e-1), S(-1e-2), S(1e-4), S(-1e-5), S(1e-8), S(-1e-12), S(1e-30)}) {
      S const target = reference + d;
      CAPTURE(reference, target);
      REQUIRE(angleDistance(reference, target) == target - reference);
    }
  }
}

TEMPLATE_TEST_CASE("angleDistance: across the wrap", "[math]", float32_t, float64_t) {
  using S = TestType;
  S const precision = std::numeric_limits<S>::epsilon() * S(8);
  REQUIRE_THAT(angleDistance(S(3), S(-3)), Catch::Matchers::WithinAbs(S(2) * pi_v<double> - 6.0, precision));
  REQUIRE_THAT(angleDistance(S(-3), S(3)), Catch::Matchers::WithinAbs(6.0 - S(2) * pi_v<double>, precision));
  REQUIRE_THAT(angleDistance(S(100), S(-100)),
               Catch::Matchers::WithinAbs(-200.0 + 64.0 * pi_v<double>, S(100) * precision));
}

} // namespace math
} // namespace csCore
