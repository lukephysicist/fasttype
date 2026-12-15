cmake_minimum_required(VERSION 3.25)
project(fasttype LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(SQLITECPP_RUN_CPPLINT OFF CACHE BOOL "" FORCE)
set(SQLITECPP_RUN_CPPCHECK OFF CACHE BOOL "" FORCE)
set(SQLITECPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SQLITECPP_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SQLiteCpp
    GIT_REPOSITORY https://github.com/SRombauts/SQLiteCpp.git
    GIT_TAG 7302cd30b853e2d3d4f2ae1456b01180d068681e
    SYSTEM
)
FetchContent_MakeAvailable(SQLiteCpp)

add_executable(
    fasttype
    src/main.cpp
    src/data.cpp
    src/render.cpp
    src/RawTerminal.cpp
    src/Canvas.cpp
    src/resize.cpp
    src/gameplay.cpp
)
target_link_libraries(fasttype PRIVATE SQLiteCpp)

target_include_directories(fasttype PUBLIC include)

target_compile_options(
    fasttype
    PRIVATE -Wall -Weffc++ -Wextra -Wconversion -Wsign-conversion -Werror
)
