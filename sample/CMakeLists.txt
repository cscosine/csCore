# How csCore is used. Added by the library, and a project of its own: csfoundation builds it alone, on a clean
# machine, against the package just made, and starts it on another one.
cmake_minimum_required(VERSION 3.31)
include(csCMakeSetup)
cs_macos_deployment_target(13.3)
project(csCoreSample VERSION 1.0.0 LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
  include(csCMake)
  cs_initialize_project(
    NAMESPACE csCoreSample
    CXX_STANDARD 17
    DEFAULT_CONFIG Release
    DEFAULT_COMPILE_PROFILES cscmake_checks_standard
  )
else()
  set(CSCMAKE_DEFAULT_COMPILE_PROFILES cscmake_checks_standard)
endif()

cs_add_executable(csCoreSample)
if(NOT TARGET csCore::csCore)
  cs_find_package(
    csCoreSample
    PRIVATE
    csCore
    COMPONENTS core assert eigenUtils format formatEigen language math namedType
    REQUIRED
    CONFIG
  )
endif()
cs_target_sources(csCoreSample PRIVATE main.cpp)
cs_target_link_libraries(
  csCoreSample
  PRIVATE
    csCore::core
    csCore::assert
    csCore::eigenUtils
    csCore::format
    csCore::formatEigen
    csCore::language
    csCore::math
    csCore::namedType
)
cs_target_use_openmp(csCoreSample PRIVATE)

# in the library's build, a test too: run in every configuration
if(NOT PROJECT_IS_TOP_LEVEL)
  add_test(NAME csCoreSample COMMAND csCoreSample)
endif()

cs_deployment(sample TARGETS csCoreSample)
