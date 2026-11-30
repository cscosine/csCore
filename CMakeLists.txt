cmake_minimum_required(VERSION 3.31)

# before project(): the oldest macOS the binaries run on (the floating-point std::to_chars of Apple's libc++, used
# by cpptrace and libassert)
include(csCMakeSetup)
cs_macos_deployment_target(13.3)

project(csCoreSol VERSION 0.2.0 LANGUAGES CXX)

# add the csCMake system
include(csCMake)

cs_initialize_project(
  NAMESPACE csCore
  CXX_STANDARD 17
  # strict checks (every warning an error); the tests lower them (the tests/ folders)
  DEFAULT_COMPILE_PROFILES cscmake_checks_strict
  # the default configurations supported by this project; Paranoid (Debug with every standard library check), Coverage
  # and Sanitize (based on Paranoid) are csCMake's
  DEFAULT_CONFIG Debug Release Paranoid Coverage Sanitize
  DEFAULT_CONFIG_MAPPED RelWithDebInfo
  MAPPED_TO "RelWithDebInfo,Release,"
)

# add libs, executables, etc
add_subdirectory(csCore)
