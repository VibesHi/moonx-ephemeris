cmake_minimum_required(VERSION 3.5)

project(mcApi C CXX)
set(DEBUG_INFO ON) 
#set(OUTPUT_DIR ${CMAKE_BINARY_DIR}/CMakeOut/bin/ CACHE PATH "Path for output binary") 

file(GLOB_RECURSE SOURCE src/*.cpp)
# Vendored astronomy-engine ships as C99 and is compiled AS C (upstream's tested configuration).
file(GLOB_RECURSE C_SOURCE src/*.c)
file(GLOB_RECURSE HEADERS src/*.h)

add_library(mcApi STATIC ${HEADERS} ${SOURCE} ${C_SOURCE})
set_property(TARGET mcApi PROPERTY CXX_STANDARD 17)
set_property(TARGET mcApi PROPERTY C_STANDARD 99)

file(GLOB DEMO demo.cpp)

add_executable(mcApi-demo ${DEMO})
set_property(TARGET mcApi-demo PROPERTY CXX_STANDARD 17)

target_link_libraries(mcApi-demo mcApi)
