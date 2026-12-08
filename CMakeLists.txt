cmake_minimum_required(VERSION 3.14)
project(multichain-address-cpp VERSION 1.0.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(multichain-address-cpp INTERFACE)
add_library(multichain-address-cpp::multichain-address-cpp ALIAS multichain-address-cpp)

target_compile_features(multichain-address-cpp INTERFACE cxx_std_17)
target_include_directories(multichain-address-cpp INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

install(TARGETS multichain-address-cpp EXPORT multichain-address-cppTargets)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT multichain-address-cppTargets
  FILE multichain-address-cppTargets.cmake
  NAMESPACE multichain-address-cpp::
  DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/multichain-address-cpp
)

configure_package_config_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/cmake/multichain-address-cppConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/multichain-address-cppConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/multichain-address-cpp
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/multichain-address-cppConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/multichain-address-cppConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/multichain-address-cppConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_DATADIR}/cmake/multichain-address-cpp
)
