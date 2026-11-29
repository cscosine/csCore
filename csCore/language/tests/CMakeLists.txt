project(coreTest LANGUAGES CXX)

# the tests: standard checks; the library code is checked strictly by its installed headers check
set(CSCMAKE_DEFAULT_COMPILE_PROFILES cscmake_checks_standard)

add_subdirectory(optional)
add_subdirectory(expected)
