project(mathTest LANGUAGES CXX)

cs_add_executable(mathTest)

include(CTest)
cs_find_package(mathTest PRIVATE Catch2 3 REQUIRED CONFIG)
include(Catch)

cs_target_sources(mathTest PRIVATE TestAngles.cpp)

cs_target_link_libraries(mathTest PRIVATE csCore::math csCore::testUtils Catch2::Catch2WithMain)

# add to tests
catch_discover_tests(mathTest DISCOVERY_MODE "PRE_TEST")

# every function in float32_t and float64_t under strict warnings (compiled, not run)
cs_add_library(mathInstantiationCheck OBJECT)
cs_target_sources(mathInstantiationCheck PRIVATE InstantiationCheck.cpp)
cs_target_link_libraries(mathInstantiationCheck PRIVATE csCore::core csCore::math)
cs_target_use_compile_profiles(mathInstantiationCheck cscmake_strict_warnings)
