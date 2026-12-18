cmake_minimum_required(VERSION 3.29)
project(autobuild_auth_spoof_test_suite)

find_package(Geode REQUIRED)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
)

setup_geode_mod(${PROJECT_NAME})
