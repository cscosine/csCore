project(assertTest LANGUAGES CXX)

include(CTest)

cs_add_executable(assertTest)
cs_find_package(assertTest PRIVATE Catch2 3 REQUIRED CONFIG)
include(Catch)
cs_target_sources(assertTest PRIVATE TestAssertLevels.cpp)
cs_target_link_libraries(assertTest PRIVATE csCore::csCoreAssert csCore::testUtils Catch2::Catch2WithMain)
catch_discover_tests(assertTest DISCOVERY_MODE "PRE_TEST")
