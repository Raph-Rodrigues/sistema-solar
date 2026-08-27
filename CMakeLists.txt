cmake_minimum_required(VERSION 3.28)
project(SistemaSolar LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare (SFML 
  GIT_REPOSITORY https://github.com/SFML/SFML.git 
  GIT_TAG 3.0.0
  GIT_SHALLOW ON 
  FIND_PACKAGE_ARGS 3 COMPONENTS Graphics Window System
)
FetchContent_MakeAvailable(SFML)

add_executable(sistema_solar src/main.cpp)
target_compile_features(sistema_solar PRIVATE cxx_std_20)
target_link_libraries(sistema_solar PRIVATE SFML::Graphics SFML::Window SFML::System)

