# Changelog

The changes of each csCore release that matter to the code using it. csCore is released with csfoundation.

## Unreleased (0.3.0)

- **Changed, breaking: `csCore::language::optional` is `std::optional`** (with `nullopt`, `nullopt_t`, `make_optional`,
  `bad_optional_access`), no longer tl-optional's: csCore does not need tl-optional. What to change in a project using
  csCore: `optional<T&>` → a pointer; `map`, `and_then`, `or_else` and the others tl adds → an `if` on the value.
- **Changed, needs csCMake 1.4.0**: the preset layout `src-short`, csCMake beside csCore in `<workspace>/src/csCMake`.

## v0.2.0 (2026-12-01)

- **Changed, needs csCMake 1.3.0: the configurations `Paranoid`, `Coverage` and `Sanitize` of csCMake.** `Paranoid` is
  csCMake's (no longer a custom configuration of csCore): its packages link the Paranoid builds of their dependencies.
  `Coverage` and `Sanitize` are new (never released: the quality checks). What to change in a project using csCore:
  move to csCMake 1.3.0 (see its CHANGELOG).
- **Changed: `cs_assert_set_default_on_for_config`** defaults of a configuration without its own are those of its
  nearest base (csCMake's `cs_get_configuration_bases`): `Coverage` and `Sanitize` have every assertion level, as
  `Paranoid`.
- **Changed, breaking: `csCore::language`** names the public API of tl-expected and tl-optional only (`expected`,
  `unexpected`, `make_unexpected`, `unexpect`, `unexpect_t`, `bad_expected_access`; `optional`, `nullopt`,
  `nullopt_t`, `make_optional`, `bad_optional_access`), not every name of `::tl` (a `using namespace`). What to change
  in a project using csCore: another `::tl` name through `csCore::language` → `::tl::` directly.
- The headers follow csCMake 1.3.0's `strict` clang-tidy checks (the `_v` / `_t` type traits); the
  private member of the test utilities `REQUIRE_NO_ASSERT` renamed. No change in the API.

## v0.1.2 (2026-11-30)

- **Changed: built with csCMake 1.2.0's strict checks** (`cscmake_checks_strict`: every warning an error), the tests
  with the standard ones. The size checks of `isSameSizeStaticOrDynamic` are plain `static_assert`s (Clang's
  `-Wextra-semi-stmt` on the `;` after Eigen's assert macro).
- **Fixed: `angleDistance` accuracy.** It is now `wrapToPi(target - reference)`: exact for close angles (the difference
  of two close numbers is exact). Before, it rotated one angle by the other (5 trigonometric calls) and lost up to
  1 / |target - reference| epsilon: 7.5e7 epsilon in double at a distance of 1e-8 rad, 7.5e3 in float at 1e-4.
- **Changed: `wrapToPi`** returns its input unchanged when |input| < `pi_v<T>` (exact, no trigonometry); before,
  `atan2(sin, cos)` of it, within about 1 epsilon. Outside that range, the same.
- **Changed: `degToRad` / `radToDeg`** multiply by one rounded constant (pi / 180, 180 / pi): `degToRad` within
  0.6 epsilon (was 1), `radToDeg` within 1 epsilon. A result may differ from before in the last bit.
- **Added: `csCore::math::pi_v<T>`**, pi rounded to the nearest `T`, for every floating-point `T` (`float32_t`,
  `float64_t`, `long double`), as C++20 `std::numbers::pi_v`.
- **Added: `nearestRotationMatrix2D` / `3D`**, the rotation nearest to a matrix in the Frobenius norm (orthogonal
  Procrustes: closed form in 2D, SVD in 3D), to remove the drift of a rotation (e.g. after many products). The input
  must be finite with det > 0 (asserted in DEBUG).
- **Changed: `csCore::math` is header-only** (an `INTERFACE` target; it was a static library). Nothing to change in
  the code or CMake using it.
- **Fixed: `isValidIsometryMatrix2D` / `3D` reject a translation that is not finite** (NaN or infinity was accepted).
- **Changed: `isValidRotationMatrix2D` / `3D`, `isValidIsometryMatrix2D` / `3D`** read their input once (an Eigen
  expression input, e.g. `Random()` or a functor, was evaluated up to three times, possibly to different values), and
  reject every non-finite coefficient by construction. The rotation check tests det(R) = 1 and R R^T = I (R^T R = I
  was also computed: it follows for a square matrix).
- **Fixed: the assert messages** of `isValidRotationMatrix3D` ("2x2" for a 3x3 input) and `isValidIsometryMatrix2D`
  ("4x4" for a 3x3 input).
- **Changed: a failing assertion names its macro**, e.g. `CSCORE_ASSERT_PARANOID` (every level reported
  `DEBUG_ASSERT`). The projects using csAssert get it at their next configure.
- **Fixed: `REQUIRE_NO_ASSERT`** restores the libassert failure handler also when the expression asserts (it stayed
  installed for the following tests), and the failure message shows the assertion.
