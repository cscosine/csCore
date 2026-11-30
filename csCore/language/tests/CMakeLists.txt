project(coreTest LANGUAGES CXX)

# copied upstream tests (tl-optional, tl-expected): no checks (and no clang-tidy, .clang-tidy); the library code is
# checked strictly by its installed headers check
set(CSCMAKE_DEFAULT_COMPILE_PROFILES cscmake_checks_none)

add_subdirectory(optional)
add_subdirectory(expected)
