project(testUtilsTest LANGUAGES CXX)

# the tests: standard checks; the library code is checked strictly by its installed headers check
set(CSCMAKE_DEFAULT_COMPILE_PROFILES cscmake_checks_standard)

include(CTest)

cs_add_executable(testUtilsTest)
cs_find_package(testUtilsTest PRIVATE Catch2 3 REQUIRED CONFIG)
include(Catch)
cs_target_sources(testUtilsTest PRIVATE TestAssertCatch2.cpp)
cs_target_link_libraries(testUtilsTest PRIVATE csCore::testUtils Catch2::Catch2WithMain)
catch_discover_tests(testUtilsTest DISCOVERY_MODE "PRE_TEST")
