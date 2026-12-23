#include <iostream>
#include <vector>
#include <mpi.h>

#include "matriz_serial.h"
#include "matriz_simd.h"
#include "matriz_openmp.h"
#include "matriz_mpi.h"

#define MATRIX_DIM 25

void inicializar(std::vector<double> &A, std::vector<double> &b)
{
    for (int i = 0; i < MATRIX_DIM; i++)
    {
        for (int j = 0; j < MATRIX_DIM; j++)
        {
            A[i * MATRIX_DIM + j] = i;
        }
    }

    for (int i = 0; i < MATRIX_DIM; i++)
    {
        b[i] = 1.0;
    }
}

int main(int argc, char **argv)
{
    MPI_Init(&argc, &argv);

    int rank, nprocs;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    if (rank == 0)
    {
        std::vector<double> A(MATRIX_DIM * MATRIX_DIM);
        std::vector<double> b(MATRIX_DIM);

        std::vector<double> x_serial(MATRIX_DIM);
        std::vector<double> x_simd(MATRIX_DIM);
        std::vector<double> x_openmp(MATRIX_DIM);
        std::vector<double> x_mpi(MATRIX_DIM);

        inicializar(A, b);

        multiplicar_matriz_vector(A, b, x_serial, MATRIX_DIM, MATRIX_DIM);
        multiplicar_matriz_vector_simd(A, b, x_simd, MATRIX_DIM, MATRIX_DIM);
        multiplicar_matriz_vector_openmp(A, b, x_openmp, MATRIX_DIM, MATRIX_DIM);
        multiplicar_matriz_vector_mpi(A, b, x_mpi, MATRIX_DIM, MATRIX_DIM, rank, nprocs);

        std::cout << "Resultado SERIAL:\n";
        for (int i = 0; i < MATRIX_DIM; i++)
        {
            std::cout << x_serial[i] << " ";
        }

        std::cout << "\n\nResultado SIMD:\n";
        for (int i = 0; i < MATRIX_DIM; i++)
        {
            std::cout << x_simd[i] << " ";
        }

        std::cout << "\n\nResultado OPENMP:\n";
        for (int i = 0; i < MATRIX_DIM; i++)
        {
            std::cout << x_openmp[i] << " ";
        }

        std::cout << "\n\nResultado MPI:\n";
        for (int i = 0; i < MATRIX_DIM; i++)
        {
            std::cout << x_mpi[i] << " ";
        }

        std::cout << std::endl;
    }
    else
    {
        std::vector<double> vacio;
        multiplicar_matriz_vector_mpi(vacio, vacio, vacio, MATRIX_DIM, MATRIX_DIM, rank, nprocs);
    }

    MPI_Finalize();
    return 0;
}