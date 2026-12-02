cmake_minimum_required(VERSION 3.28)
project(GDPRCleaner VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Boost REQUIRED COMPONENTS program_options)

include(FetchContent)
FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.3
)
FetchContent_MakeAvailable(json Catch2)

add_library(gdprcleaner)
target_sources(
    gdprcleaner
    PRIVATE
        src/cleaner.cpp
    PUBLIC
        FILE_SET CXX_MODULES FILES
            src/CLIOptions.cppm
            src/cleaner.cppm
)

target_link_libraries(gdprcleaner PUBLIC nlohmann_json::nlohmann_json)


add_executable(GDPRCleaner src/main.cpp)
target_link_libraries(GDPRCleaner PRIVATE
    gdprcleaner
    Boost::program_options
)

enable_testing()
add_executable(unit_tests tests/test.cpp)
target_link_libraries(unit_tests PRIVATE
    gdprcleaner
    Catch2::Catch2WithMain
)
include(CTest)
include(Catch)
catch_discover_tests(unit_tests)