cmake_minimum_required(VERSION 3.0)

project(mcApi CXX)
set(DEBUG_INFO ON) 
#set(OUTPUT_DIR ${CMAKE_BINARY_DIR}/CMakeOut/bin/ CACHE PATH "Path for output binary") 

file(GLOB_RECURSE SOURCE src/*.cpp)
file(GLOB_RECURSE HEADERS src/*.h)

add_library(mcApi STATIC ${HEADERS} ${SOURCE})
set_property(TARGET mcApi PROPERTY CXX_STANDARD 11)

file(GLOB DEMO demo.cpp)

add_executable(mcApi-demo ${DEMO})
set_property(TARGET mcApi-demo PROPERTY CXX_STANDARD 17)

target_link_libraries(mcApi-demo mcApi)
