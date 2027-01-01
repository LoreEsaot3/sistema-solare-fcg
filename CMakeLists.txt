cmake_minimum_required(VERSION 3.22)
project(SistemaSolare LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Necessario con CMake 4: alcune dipendenze di SFML 3.0.0 dichiarano versioni minime non piu supportate
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

include(FetchContent)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.0
    GIT_SHALLOW ON
    SYSTEM)
FetchContent_MakeAvailable(SFML)


add_executable(Tappa01 Tappa01/main.cpp)
target_link_libraries(Tappa01 PRIVATE SFML::Graphics)

add_executable(Tappa02 Tappa02/main.cpp)
target_link_libraries(Tappa02 PRIVATE SFML::Graphics)

add_executable(Tappa03 Tappa03/main.cpp)
target_link_libraries(Tappa03 PRIVATE SFML::Graphics)

add_executable(Tappa04 Tappa04/main.cpp)
target_link_libraries(Tappa04 PRIVATE SFML::Graphics)

add_executable(Tappa05 Tappa05/main.cpp)
target_link_libraries(Tappa05 PRIVATE SFML::Graphics)

add_executable(Tappa06 Tappa06/main.cpp)
target_link_libraries(Tappa06 PRIVATE SFML::Graphics)

add_executable(Tappa07 Tappa07/main.cpp)
target_link_libraries(Tappa07 PRIVATE SFML::Graphics)

add_executable(Tappa08 Tappa08/main.cpp)
target_link_libraries(Tappa08 PRIVATE SFML::Graphics)

add_executable(Tappa09 Tappa09/main.cpp)
target_link_libraries(Tappa09 PRIVATE SFML::Graphics)

add_executable(Tappa10 Tappa10/main.cpp)
target_link_libraries(Tappa10 PRIVATE SFML::Graphics)

add_executable(Tappa11 Tappa11/main.cpp)
target_link_libraries(Tappa11 PRIVATE SFML::Graphics)

add_executable(Tappa12 Tappa12/main.cpp)
target_link_libraries(Tappa12 PRIVATE SFML::Graphics)

add_executable(Tappa13 Tappa13/main.cpp)
target_link_libraries(Tappa13 PRIVATE SFML::Graphics)

add_executable(Tappa14 Tappa14/main.cpp)
target_link_libraries(Tappa14 PRIVATE SFML::Graphics)

add_executable(Tappa15 Tappa15/main.cpp)
target_link_libraries(Tappa15 PRIVATE SFML::Graphics)

add_executable(Tappa16 Tappa16/main.cpp)
target_link_libraries(Tappa16 PRIVATE SFML::Graphics)
