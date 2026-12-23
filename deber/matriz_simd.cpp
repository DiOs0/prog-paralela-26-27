#include "matriz_simd.h"
#include <immintrin.h>

void multiplicar_matriz_vector_simd(
    const std::vector<double>& A,
    const std::vector<double>& b,
    std::vector<double>& x,
    int rows,
    int cols
) {
    for (int i = 0; i < rows; i++) {
        __m256d suma = _mm256_setzero_pd();

        int j = 0;

        for (; j + 3 < cols; j += 4) {
            __m256d fila = _mm256_loadu_pd(&A[i * cols + j]);
            __m256d vector = _mm256_loadu_pd(&b[j]);

            __m256d multiplicacion = _mm256_mul_pd(fila, vector);

            suma = _mm256_add_pd(suma, multiplicacion);
        }

        double resultado[4];

        _mm256_storeu_pd(resultado, suma);

        double total = resultado[0] + resultado[1] +
                       resultado[2] + resultado[3];

        for (; j < cols; j++) {
            total += A[i * cols + j] * b[j];
        }

        x[i] = total;
    }
}