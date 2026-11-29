cmake_minimum_required(VERSION 3.31)

# before project(): the oldest macOS the binaries run on (the floating-point std::to_chars of Apple's libc++, used
# by cpptrace and libassert)
include(csCMakeSetup)
cs_macos_deployment_target(13.3)

project(csCoreSol VERSION 0.1.2 LANGUAGES CXX)

# add the csCMake system
include(csCMake)

cs_initialize_project(
  NAMESPACE csCore
  CXX_STANDARD 17
  # strict checks (every warning an error); the tests lower them (the tests/ folders)
  DEFAULT_COMPILE_PROFILES cscmake_checks_strict
  # the default configurations supported by this project
  DEFAULT_CONFIG Debug Release
  DEFAULT_CONFIG_MAPPED RelWithDebInfo
  MAPPED_TO "RelWithDebInfo,Release,"
  # a custom configuration, based on Debug (imported targets: Debug, else Release)
  CUSTOM_CONFIG Paranoid
  BASED_ON "Debug,Release,"
  POSTFIX "dp"
)

# add libs, executables, etc
add_subdirectory(csCore)
