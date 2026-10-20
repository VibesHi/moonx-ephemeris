cmake_minimum_required(VERSION 3.5)

# C++ only. The project was `project(mcApi C CXX)` while a C99 dependency (the vendored
# astronomy-engine) was compiled into the library; that engine now lives under
# tests/third_party/astronomy/ as a TEST-ONLY ORACLE and is never linked into a shipping build, so
# the C language and the src/*.c glob that existed solely for it are gone. The shipped library is
# dependency-free again.
project(mcApi CXX)
set(DEBUG_INFO ON)
#set(OUTPUT_DIR ${CMAKE_BINARY_DIR}/CMakeOut/bin/ CACHE PATH "Path for output binary")

# Modules (since 3.2.0, _analysis/16 section 11): mcApi is the core (mdc.h) and builds alone;
# mcApiAstro (mdc_astro.h) is everything under src/astro/, mcApiPlanets (mdc_planets.h) everything
# under src/planets/ (with ~2.1 MB of JPL DE441 data); both depend on the core only. A client links
# only the modules it uses.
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
