#pragma once

#include <vector>

void multiplicar_matriz_vector_mpi(
    const std::vector<double>& A,
    const std::vector<double>& b,
    std::vector<double>& x,
    int rows,
    int cols,
    int rank,
    int nprocs
);
