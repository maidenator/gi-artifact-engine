cmake_minimum_required(VERSION 3.14)
project(gi_artifact_engine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# dependencies:
include(FetchContent)
FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_Declare(
    cli11
    URL https://github.com/CLIUtils/CLI11/releases/download/v2.7.2/CLI11-2.7.2-Source.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(json cli11)

# main program
add_executable(gi_artifact_engine
    cpp/main.cpp
)

# exclude tutorial
add_executable(tutorial EXCLUDE_FROM_ALL cpp/tutorial.cpp)
target_link_libraries(tutorial PRIVATE CLI11::CLI11)
target_compile_definitions(tutorial PRIVATE
    GI_VERSION="${PROJECT_VERSION}"
    GI_APP_NAME="${PROJECT_NAME}")

# record Artifact Engine, CMake and compiler versions
target_compile_definitions(gi_artifact_engine PRIVATE
    GI_VERSION="${PROJECT_VERSION}"
    GI_APP_NAME="${PROJECT_NAME}"
    CMAKE_VERSION_USED="${CMAKE_VERSION}"
    COMPILER_VERSION_USED="${CMAKE_CXX_COMPILER_VERSION}"
)

# warnings
if(MSVC)
    target_compile_options(gi_artifact_engine PRIVATE /W4 /WX /permissive-)
else()
    target_compile_options(gi_artifact_engine PRIVATE
        -Wall -Wextra -Wpedantic -Werror
        -Wshadow -Wconversion -Wsign-conversion
        -Wnon-virtual-dtor -Wold-style-cast -Woverloaded-virtual
        -Wnull-dereference -Wdouble-promotion -Wformat=2
        -Wimplicit-fallthrough -Wcast-align
    )
endif()

# #include "artifact/..."
target_include_directories(gi_artifact_engine PRIVATE ${CMAKE_SOURCE_DIR}/cpp)

# link dependencies
target_link_libraries(gi_artifact_engine PRIVATE
    nlohmann_json::nlohmann_json
    CLI11::CLI11
)

# header check (not built by default)
add_library(check_headers STATIC EXCLUDE_FROM_ALL cpp/check_headers.cpp)
target_include_directories(check_headers PRIVATE ${CMAKE_SOURCE_DIR}/cpp)
target_link_libraries(check_headers PRIVATE nlohmann_json::nlohmann_json)
if(MSVC)
    target_compile_options(check_headers PRIVATE /W4 /WX /permissive-)
else()
    target_compile_options(check_headers PRIVATE
        -Wall -Wextra -Wpedantic -Werror
        -Wshadow -Wconversion -Wsign-conversion
        -Wnon-virtual-dtor -Wold-style-cast -Woverloaded-virtual
        -Wnull-dereference -Wdouble-promotion -Wformat=2
        -Wimplicit-fallthrough -Wcast-align
    )
endif()