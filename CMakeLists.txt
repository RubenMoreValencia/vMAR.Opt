cmake_minimum_required(VERSION 3.21)
project(vmar_opt VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(OPT_BUILD_TESTS "Build vMAR.Opt contract tests" ON)
option(OPT_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

if(OPT_ENABLE_SANITIZERS AND CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

find_package(vmar_numalg CONFIG REQUIRED)

add_library(vmar_opt src/opt.c)
add_library(vmar::opt ALIAS vmar_opt)
set_target_properties(vmar_opt PROPERTIES EXPORT_NAME opt)
target_include_directories(vmar_opt
  PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
         $<INSTALL_INTERFACE:include>)
target_link_libraries(vmar_opt PUBLIC vmar::vmar_numalg m)
target_compile_options(vmar_opt PRIVATE -Wall -Wextra -Werror -pedantic)

include(GNUInstallDirs)
install(TARGETS vmar_opt EXPORT vmar_optTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT vmar_optTargets NAMESPACE vmar:: DESTINATION
  ${CMAKE_INSTALL_LIBDIR}/cmake/vmar_opt)

include(CMakePackageConfigHelpers)
configure_package_config_file(cmake/vmar_optConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/vmar_optConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vmar_opt)
write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/vmar_optConfigVersion.cmake
  VERSION ${PROJECT_VERSION} COMPATIBILITY SameMinorVersion)
install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/vmar_optConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/vmar_optConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vmar_opt)

if(OPT_BUILD_TESTS)
  enable_testing()
  add_executable(opt_contract tests/test_opt.c)
  target_link_libraries(opt_contract PRIVATE vmar::opt m)
  target_compile_options(opt_contract PRIVATE -Wall -Wextra -Werror -pedantic)
  add_test(NAME opt_contract COMMAND opt_contract)
endif()
