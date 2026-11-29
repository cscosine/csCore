project(math LANGUAGES CXX)

cs_add_library(math INTERFACE)
cs_add_library(csCore::math ALIAS math)

cs_target_sources(math PRIVATE_INSTALL Angles.hpp PRIVATE)

cs_target_link_libraries(math INTERFACE csCore::core csCore::csCoreAssert)

add_subdirectory(tests)

cs_install_target(math COMPONENT math)

# compile each single header in standalone, ensures includes are self contained
cs_target_check_installed_headers(math COMPILE_PROFILES cscmake_strict_warnings)
