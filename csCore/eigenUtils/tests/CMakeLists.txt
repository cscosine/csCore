project(eigenUtilsTest LANGUAGES CXX)

# the tests: standard checks; the library code is checked strictly by its installed headers check
set(CSCMAKE_DEFAULT_COMPILE_PROFILES cscmake_checks_standard)

cs_add_executable(eigenUtilsTest)

include(CTest)
cs_find_package(eigenUtilsTest PRIVATE Catch2 3 REQUIRED CONFIG)
include(Catch)

cs_target_sources(
  eigenUtilsTest
  PRIVATE TestMatrixShape.cpp TestRotationMatrix.cpp TestIsometryMatrix.cpp TestNonFinite.cpp
)

cs_target_link_libraries(
  eigenUtilsTest
  PRIVATE csCore::core csCore::eigenUtils csCore::testUtils Catch2::Catch2WithMain
)

# add to tests
catch_discover_tests(eigenUtilsTest DISCOVERY_MODE "PRE_TEST")

# every function in float32_t and float64_t under strict checks (compiled, not run)
cs_add_library(eigenUtilsInstantiationCheck OBJECT)
cs_target_sources(eigenUtilsInstantiationCheck PRIVATE InstantiationCheck.cpp)
cs_target_link_libraries(eigenUtilsInstantiationCheck PRIVATE csCore::core csCore::eigenUtils)
cs_target_use_compile_profiles(eigenUtilsInstantiationCheck cscmake_checks_strict)
