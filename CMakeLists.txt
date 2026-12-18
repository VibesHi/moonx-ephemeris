cmake_minimum_required(VERSION 3.13)

project(mcApi CXX)

# These recursive globs group sources by module. Keep each group in sync with tests/sources.sh,
# which lists sources for shell scripts, CI jobs and generator builds.
# See docs/architecture.md for module dependencies.
file(GLOB_RECURSE SOURCE src/*.cpp)
file(GLOB_RECURSE HEADERS src/*.h)
file(GLOB_RECURSE ASTRO_SOURCE src/astro/*.cpp)
file(GLOB_RECURSE ASTRO_HEADERS src/astro/*.h)
file(GLOB_RECURSE PLANETS_SOURCE src/planets/*.cpp)
file(GLOB_RECURSE PLANETS_HEADERS src/planets/*.h)
list(REMOVE_ITEM SOURCE ${ASTRO_SOURCE} ${PLANETS_SOURCE})
list(REMOVE_ITEM HEADERS ${ASTRO_HEADERS} ${CMAKE_CURRENT_SOURCE_DIR}/src/mdc_astro.h ${PLANETS_HEADERS}
     ${CMAKE_CURRENT_SOURCE_DIR}/src/mdc_planets.h)

add_library(mcApi STATIC ${HEADERS} ${SOURCE})
set_property(TARGET mcApi PROPERTY CXX_STANDARD 17)

add_library(mcApiAstro STATIC ${ASTRO_HEADERS} src/mdc_astro.h ${ASTRO_SOURCE})
set_property(TARGET mcApiAstro PROPERTY CXX_STANDARD 17)
target_link_libraries(mcApiAstro mcApi)

add_library(mcApiPlanets STATIC ${PLANETS_HEADERS} src/mdc_planets.h ${PLANETS_SOURCE})
set_property(TARGET mcApiPlanets PROPERTY CXX_STANDARD 17)
target_link_libraries(mcApiPlanets mcApi)

file(GLOB DEMO demo.cpp)

add_executable(mcApi-demo ${DEMO})
set_property(TARGET mcApi-demo PROPERTY CXX_STANDARD 17)

target_link_libraries(mcApi-demo mcApi)
