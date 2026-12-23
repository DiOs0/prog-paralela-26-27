#include "matriz_mpi.h"
#include "matriz_serial.h"
#include <mpi.h>

void multiplicar_matriz_vector_mpi(
    const std::vector<double>& A,
    const std::vector<double>& b,
    std::vector<double>& x,
    int rows,
    int cols,
    int rank,
    int nprocs
) {
    
    int rows_per_rank = (rows + nprocs - 1) / nprocs;

    if (rank == 0) {
        const double* buffer = A.data();
        int offset = rows_per_rank;

        
        for (int i = 1; i < nprocs; i++) {
            int local_rows = (i == nprocs - 1) ? rows - (i * rows_per_rank) : rows_per_rank;

            std::vector<int> data = {cols, local_rows};

            // 1. Enviar metadatos: [cols, local_rows]
            MPI_Send(
                data.data(),     // buffer
                2,               // Cuantos elementos enviar
                MPI_INT,         // Tipo de dato
                i,               // rank del proceso destino
                0,               // tag
                MPI_COMM_WORLD   // Grupo
            );

            // 2. Enviar bloque de filas de la matriz A
            MPI_Send(
                buffer + offset * cols, // buffer
                local_rows * cols,      // Cuantos elementos enviar
                MPI_DOUBLE,             // Tipo de dato
                i,                      // rank del proceso destino
                0,                      // tag
                MPI_COMM_WORLD          // Grupo
            );

            // 3. Enviar el vector b
            MPI_Send(
                b.data(),        // buffer
                cols,            // Cuantos elementos enviar
                MPI_DOUBLE,      // Tipo de dato
                i,               // rank del proceso destino
                0,               // tag
                MPI_COMM_WORLD   // Grupo
            );

            offset += local_rows;
        }

        // Rank 0 calcula sus propias primeras filas directo en x
        int rows_r0 = (rank == nprocs - 1) ? rows - (rank * rows_per_rank) : rows_per_rank;
        multiplicar_matriz_vector(A, b, x, rows_r0, cols);

        offset = rows_per_rank; // Reiniciar posición para recibir x

        // Recibir los resultados parciales de los otros procesos
        for (int i = 1; i < nprocs; i++) {
            int local_rows = (i == nprocs - 1) ? rows - (i * rows_per_rank) : rows_per_rank;

            MPI_Recv(
                &x[offset],       // buffer
                local_rows,       // Cuantos elementos recibir
                MPI_DOUBLE,       // Tipo de dato
                i,                // rank del proceso origen
                MPI_ANY_TAG,      // tag
                MPI_COMM_WORLD,   // Grupo
                MPI_STATUS_IGNORE // Estatus ignorado
            );

            offset += local_rows;
        }
    } else {
        // 1. Recibir metadatos: [matrix_dim, local_rows]
        std::vector<int> data(2);
        MPI_Recv(
            data.data(),      // buffer
            2,                // count
            MPI_INT,          // datatype
            0,                // rank origen
            MPI_ANY_TAG,      // tag
            MPI_COMM_WORLD,   // comm
            MPI_STATUS_IGNORE // status
        );

        int matrix_dim = data[0];
        int local_rows = data[1];

        // 2. Recibir bloque de filas de la matriz A
        std::vector<double> A_local(local_rows * matrix_dim);
        MPI_Recv(
            A_local.data(),          // buffer
            local_rows * matrix_dim, // Cuantos elementos recibir
            MPI_DOUBLE,              // Tipo de dato
            0,                       // rank del proceso origen
            MPI_ANY_TAG,             // tag
            MPI_COMM_WORLD,          // Grupo
            MPI_STATUS_IGNORE        // status
        );

        // 3. Recibir vector b completo
        std::vector<double> b_local(matrix_dim);
        MPI_Recv(
            b_local.data(),   // buffer
            matrix_dim,       // Cuantos elementos recibir
            MPI_DOUBLE,       // Tipo de dato
            0,                // rank del proceso origen
            MPI_ANY_TAG,      // tag
            MPI_COMM_WORLD,   // Grupo
            MPI_STATUS_IGNORE // status
        );

        // Multiplicar A_local * b_local (Serial)
        std::vector<double> x_local(local_rows);
        multiplicar_matriz_vector(A_local, b_local, x_local, local_rows, matrix_dim);

        // Enviar al rank 0 el resultado parcial
        MPI_Send(
            x_local.data(), // buffer
            local_rows,     // Cuantos elementos enviar
            MPI_DOUBLE,     // Tipo de dato
            0,              // rank del proceso destino
            0,              // tag
            MPI_COMM_WORLD  // Grupo
        );
    }
}