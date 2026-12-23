#ifndef MATRIZ_SIMD_H
#define MATRIZ_SIMD_H

#include <vector>

void multiplicar_matriz_vector_simd(
    const std::vector<double>& A,
    const std::vector<double>& b,
    std::vector<double>& x,
    int rows,
    int cols
);

#endif