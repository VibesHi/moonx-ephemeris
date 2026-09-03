cmake_minimum_required(VERSION 3.5)

# C++ only. The project was `project(mcApi C CXX)` while a C99 dependency (the vendored
# astronomy-engine) was compiled into the library; that engine now lives under
# tests/third_party/astronomy/ as a TEST-ONLY ORACLE and is never linked into a shipping build, so
# the C language and the src/*.c glob that existed solely for it are gone. The shipped library is
# dependency-free again.
project(mcApi CXX)
set(DEBUG_INFO ON)
#set(OUTPUT_DIR ${CMAKE_BINARY_DIR}/CMakeOut/bin/ CACHE PATH "Path for output binary")

file(GLOB_RECURSE SOURCE src/*.cpp)
file(GLOB_RECURSE HEADERS src/*.h)

add_library(mcApi STATIC ${HEADERS} ${SOURCE})
set_property(TARGET mcApi PROPERTY CXX_STANDARD 17)

file(GLOB DEMO demo.cpp)

add_executable(mcApi-demo ${DEMO})
set_property(TARGET mcApi-demo PROPERTY CXX_STANDARD 17)

target_link_libraries(mcApi-demo mcApi)
