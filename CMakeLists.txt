cmake_minimum_required(VERSION 3.16)
project(TumblePopRecreation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.6 COMPONENTS graphics audio window REQUIRED)

add_executable(TumblePop projectfinal.cpp)

target_link_library(TumblePop sfml-graphics sfml-audio sfml-window)

target_include_directories(TumblePop PRIVATE ${SFML_INCLUDE_DIR})
