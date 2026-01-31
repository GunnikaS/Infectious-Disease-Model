cmake_minimum_required( VERSION 3.12 )
project( disease
  DESCRIPTION "C++ programs for Catch2 testing"
  VERSION 1.0 )

find_package(Catch2 3 REQUIRED)

add_executable(tests
  diseasetest.cpp
  Disease.cpp
  Person.cpp
  Population.cpp
)

target_compile_features(tests PRIVATE cxx_std_23)
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain)

install(TARGETS tests DESTINATION .)
