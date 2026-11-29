project(assertTest LANGUAGES CXX)

# the tests: standard checks; the library code is checked strictly by its installed headers check
set(CSCMAKE_DEFAULT_COMPILE_PROFILES cscmake_checks_standard)

include(CTest)

cs_add_executable(assertTest)
cs_find_package(assertTest PRIVATE Catch2 3 REQUIRED CONFIG)
include(Catch)
cs_target_sources(assertTest PRIVATE TestAssertLevels.cpp)
cs_target_link_libraries(assertTest PRIVATE csCore::csCoreAssert csCore::testUtils Catch2::Catch2WithMain)
catch_discover_tests(assertTest DISCOVERY_MODE "PRE_TEST")
