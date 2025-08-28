cmake_minimum_required(VERSION 3.15)
project(RayTracerCpp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for editors
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(USE_SIMD "Enable optional SIMD Vec3 implementation" OFF)
option(BUILD_TESTS "Build unit tests" OFF)
option(USE_SDL2 "Enable SDL2 preview (if found)" ON)

find_package(SDL2 QUIET)
if(SDL2_FOUND AND USE_SDL2)
    add_definitions(-DUSE_SDL2)
endif()

# Collect sources explicitly
set(SRCS
    src/main.cpp
    src/ppm_writer.cpp
    src/bvh_node.cpp
)

if(SDL2_FOUND AND USE_SDL2)
    list(APPEND SRCS src/sdl_preview.cpp)
endif()

add_executable(RayTracerCpp ${SRCS})

target_include_directories(RayTracerCpp PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_compile_features(RayTracerCpp PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(RayTracerCpp PRIVATE /W4 /O2)
else()
    target_compile_options(RayTracerCpp PRIVATE -Wall -Wextra -O3)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        if(USE_SIMD)
            target_compile_options(RayTracerCpp PRIVATE -march=native)
            target_compile_definitions(RayTracerCpp PRIVATE USE_SIMD=1)
        endif()
    endif()
endif()

if(SDL2_FOUND AND USE_SDL2)
    target_include_directories(RayTracerCpp PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(RayTracerCpp PRIVATE ${SDL2_LIBRARIES})
endif()

# Tests target
if(BUILD_TESTS)
    add_executable(tests src/tests.cpp)
    target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/include)
    target_compile_features(tests PRIVATE cxx_std_20)
    if(MSVC)
        target_compile_options(tests PRIVATE /W4 /O2)
    else()
        target_compile_options(tests PRIVATE -Wall -Wextra -O3)
    endif()
endif()

# install rules (optional)
install(TARGETS RayTracerCpp RUNTIME DESTINATION bin)