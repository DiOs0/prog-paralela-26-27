#include "matriz_serial.h"

void multiplicar_matriz_vector(
    const std::vector<double>& A,
    const std::vector<double>& b,
    std::vector<double>& x,
    int rows,
    int cols
) {
    for (int i = 0; i < rows; i++) {
        double suma = 0;

        for (int j = 0; j < cols; j++) {
            suma += A[i * cols + j] * b[j];
        }

        x[i] = suma;
    }
}