cmake_minimum_required(VERSION 3.27)
project(project)

set(CMAKE_CXX_STANDARD 17)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/shape/ DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/shape/)
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/pattern/ DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/pattern/)

add_executable(project main.cpp
        dataframe.cpp
        dataframe.h
        createplot.cpp
        createplot.h
        supLibs/supportLib.cpp
        supLibs/pbPlots.cpp
        supLibs/gif.h
        supLibs/stb_image.h
        supLibs/progressbar.hpp
)

target_compile_options(project PRIVATE -O2 -fopenmp)

find_package(OpenMP REQUIRED)
if (OPENMP_FOUND)
    set (CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${OpenMP_C_FLAGS}")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
    set (CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${OpenMP_EXE_LINKER_FLAGS}")
endif()

