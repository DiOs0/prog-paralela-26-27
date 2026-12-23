cmake_minimum_required(VERSION 3.16)

project(MatrizVector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -mavx2 -fopenmp")

find_package(MPI REQUIRED)

message(STATUS "MPI encontrado, inc: ${MPI_INCLUDE_PATH}")
message(STATUS "MPI encontrado, lib: ${MPI_CXX_LIBRARIES}")

add_executable(matriz-vector
    main.cpp
    matriz_serial.cpp
    matriz_simd.cpp
    matriz_openmp.cpp
    matriz_mpi.cpp
)

target_link_libraries(matriz-vector PRIVATE
    MPI::MPI_CXX
)