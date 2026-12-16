cmake_minimum_required(VERSION 3.14)
project(search_engine LANGUAGES CXX)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz )

set(OPENXLSX_CREATE_DOCS OFF CACHE BOOL "" FORCE)
set(OPENXLSX_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(OPENXLSX_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(OPENXLSX_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

FetchContent_Declare(OPENXLSX
    GIT_REPOSITORY https://github.com/troldal/OpenXLSX.git
    GIT_TAG        master
    GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(json OpenXLSX)

add_library(search_lib
    src/reader_registry.cpp
    src/json_reader.cpp
    src/csv_reader.cpp
    src/xlsx_reader.cpp
    src/query.cpp
)

target_include_directories(search_lib PUBLIC include)

FetchContent_Declare(
    rapidfuzz
    GIT_REPOSITORY https://github.com/rapidfuzz/rapidfuzz-cpp.git
    GIT_TAG v3.3.3
)
FetchContent_MakeAvailable(rapidfuzz)

target_link_libraries(search_lib PRIVATE
    nlohmann_json::nlohmann_json
    OpenXLSX::OpenXLSX
    rapidfuzz::rapidfuzz
)

add_subdirectory(apps)