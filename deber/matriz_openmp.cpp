#include "matriz_openmp.h"
#include <omp.h>

void multiplicar_matriz_vector_openmp(
    const std::vector<double>& A,
    const std::vector<double>& b,
    std::vector<double>& x,
    int rows,
    int cols
) {

    #pragma omp parallel
    {
        int thread_count = omp_get_num_threads();
        int thread_id = omp_get_thread_num();

        int delta = (rows + thread_count - 1) / thread_count;

        int start = thread_id * delta;
        int end = start + delta;

        if (end > rows) {
            end = rows;
        }

        for (int i = start; i < end; i++) {
            double suma = 0;

            for (int j = 0; j < cols; j++) {
                suma += A[i * cols + j] * b[j];
            }

            x[i] = suma;
        }
    }
}

