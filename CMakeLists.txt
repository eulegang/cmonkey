cmake_minimum_required(VERSION 3.10)
project(monkey
  LANGUAGES CXX
  VERSION 0.1.0
  DESCRIPTION "implementation of the monkey language"
)

find_package(PkgConfig REQUIRED)

pkg_check_modules(CMDR REQUIRED IMPORTED_TARGET cmdr)
pkg_check_modules(MFILE REQUIRED IMPORTED_TARGET mfile)
pkg_check_modules(ARCANA REQUIRED IMPORTED_TARGET arcana)

add_executable(
  monkey 
  src/main.cpp
  src/token.cpp
)

target_include_directories(monkey PUBLIC src/)
target_link_libraries(monkey PUBLIC PkgConfig::CMDR)
target_link_libraries(monkey PUBLIC PkgConfig::MFILE)
target_link_libraries(monkey PUBLIC PkgConfig::ARCANA)


find_package(GTest REQUIRED)
enable_testing()
add_executable(
  unit 
  src/token.cpp

  tests/intro.cpp
  tests/comments.cpp
  tests/example.2.cpp
  tests/utils.cpp
)

target_include_directories(unit PUBLIC ./src)
target_link_libraries(unit GTest::gtest_main)
target_link_libraries(unit PkgConfig::MFILE)
target_link_libraries(unit PkgConfig::ARCANA)

add_test(
  NAME unit-tests 
  COMMAND unit
  WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
)
