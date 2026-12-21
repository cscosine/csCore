#include <csCore/csCoreAssert.hpp>
#include <csCore/testUtils/AssertCatch2.hpp>
#include <string>

namespace {

/// @brief the macro name a failing assertion reports (a std::string: the Catch2 of third_party_base_libs may be
/// built without std::string_view support)
template <class F> std::string failingMacroName(F const &assertFalse) {
  ::csCore::testUtils::_private::FailureHandlerGuard const guard{&::csCore::testUtils::_private::throwAssertion};
  try {
    assertFalse();
  } catch (::libassert::assertion_info const &info) {
    return std::string(info.macro_name);
  }
  return {};
}

} // namespace

TEST_CASE("A failing assertion names its level", "[assert]") {
  bool const no = false;
  if (csCore::Asserts::isAssertReleaseEnabled()) {
    REQUIRE(failingMacroName([&] { CSCORE_ASSERT_RELEASE(no); }) == "CSCORE_ASSERT_RELEASE");
  }
  if (csCore::Asserts::isAssertRelWithDebInfoEnabled()) {
    REQUIRE(failingMacroName([&] { CSCORE_ASSERT_RELWITHDEBINFO(no); }) == "CSCORE_ASSERT_RELWITHDEBINFO");
  }
  if (csCore::Asserts::isAssertDebugEnabled()) {
    REQUIRE(failingMacroName([&] { CSCORE_ASSERT_DEBUG(no); }) == "CSCORE_ASSERT_DEBUG");
  }
  if (csCore::Asserts::isAssertParanoidEnabled()) {
    REQUIRE(failingMacroName([&] { CSCORE_ASSERT_PARANOID(no); }) == "CSCORE_ASSERT_PARANOID");
  }
  if (csCore::Asserts::isAssertSafeMathEnabled()) {
    REQUIRE(failingMacroName([&] { CSCORE_ASSERT_SAFE_MATH(no); }) == "CSCORE_ASSERT_SAFE_MATH");
  }
}
