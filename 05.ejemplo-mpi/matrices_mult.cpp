#include <fmt/core.h>
#include <mpi.h>
#include <vector>

#define MATRIX_DIM 25

/*
    x= Ab, donde A es una matriz de 25*25 y b es un vector de 25 elementos.

    [a00 a01 a02 ... a024]   [b0]   [x0]
    [a10 a11 a12 ... a124]   [b1]   [x1]
    [a20 a21 a22 ... a224] * [b2] = [x2]
    [a30 a31 a32 ... a324]   [b3]   [x3]
    [a40 a41 a42 ... a424]   [b4]   [x4]
    ...
    [a240 a241 a242 ... a2424]   [b24]   [x24]

*/

void inicializar(std::vector<double> &A, std::vector<double> &b)

{
    // Inicializar matriz A
    /*
    [0 0 0 ... 0]
    [1 1 1 ... 1]
    [2 2 2 ... 2]
    [3 3 3 ... 3]
    [4 4 4 ... 4]
    ....
    [24 24 24 ... 24]
    */
    for (int i = 0; i < MATRIX_DIM; i++) {
        for (int j = 0; j < MATRIX_DIM; j++){
            int index = i * MATRIX_DIM + j;
            A[index] = i;
        }
    }

    // Inicializar vector b
    /*
    [1 1 1 1 1......1]
    */
    for (int i = 0; i < MATRIX_DIM; i++)
    {
        b[i] = 1.0;
    }
}

void imprimir_matriz(const std::vector<double> &A, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int index = i * cols + j;
            fmt::print("{:>5} ", A[index]);
        }
        fmt::println("\n");
    }
}


void multiplicar_matriz_vector(const std::vector<double> &A, const std::vector<double> &b, std::vector<double> &x, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        double suma = 0;
        for (int j = 0; j < cols; j++)
        {
            int index = i * cols + j;
           suma=suma + A[index] * b[j];
        }
        x[i] = suma;
    }
}

int main(int argc, char **argv)
{
    MPI_Init(&argc, &argv);

    int rank, nprocs;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);


    // Cantidad de filas que recibirán los procesos
    int rows_per_rank = (MATRIX_DIM + nprocs - 1) / nprocs;

    int rows = (rank == nprocs - 1)? MATRIX_DIM - (rank * rows_per_rank): rows_per_rank;


    if (rank == 0)
    {
        // [fila1, fila2. fila3, ..., fila25]
        std::vector<double> A(MATRIX_DIM * MATRIX_DIM);
        std::vector<double> b(MATRIX_DIM);
        std::vector<double> x(MATRIX_DIM);

        inicializar(A, b);

        // Resultado (el resultado es un vector de 25 elementos)
        //  Dimension 25*1
        /*
        x = Ab[0 25 50... 600]
        */

        fmt::println("MATRIZ_DIM:{},nprocs={},rows_per_rank:{}", MATRIX_DIM, nprocs, rows_per_rank);

        // Enviar la matriz A
        const double* buffer = A.data();

        int offset = rows_per_rank;

        // Enviar los bloques de A y el vector b a los procesos 1..nprocs-1
        for (int i = 1; i < nprocs; i++)
        {

            int rows = (i == nprocs - 1)? MATRIX_DIM - (i * rows_per_rank): rows_per_rank;
            

            std::vector<int> data = {MATRIX_DIM, rows};

            // 1. Enviar metadatos: [MATRIX_DIM, rows_per_rank]
            MPI_Send(
                data.data(),                             // buffer
                2,                                       // Cuantos elementos enviar
                MPI_INT,                                 // Tipo de dato
                i,                                       // rank del proceso destino
                0,                                       // tag
                MPI_COMM_WORLD                           // Grupo
            );    

            // 2. Enviar bloque de filas de la matriz A
            MPI_Send(
                &buffer[offset * MATRIX_DIM], // buffer
                rows * MATRIX_DIM,              // Cuantos elementos enviar
                MPI_DOUBLE,                              // Tipo de dato
                i,                                       // rank del proceso destino
                0,                                       // tag
                MPI_COMM_WORLD                           // Grupo
            );

            // 3. Enviar el vector b
            MPI_Send(
                b.data(),      // buffer
                MATRIX_DIM,    // Cuantos elementos enviar
                MPI_DOUBLE,    // Tipo de dato
                i,             // rank del proceso destino
                0,             // tag
                MPI_COMM_WORLD // Grupo
            );

            offset += rows;
        }


        // Rank 0 calcula sus propias primeras 'rows_per_rank' filas directo en x
        multiplicar_matriz_vector(A, b, x, rows, MATRIX_DIM);

        offset = rows_per_rank; // Reiniciar posición para recibir x

        //Recibir los resultados parciales de los otros procesos
        for (int i = 1; i < nprocs; i++)
        {
            /*
            [0,1,2,3,4, ..., 19] <--- x
            R0: [x0,x1,x2,x3,x4]
            R1: [...............x5,x6,x7,x8,x9........................................]
            R2: [..............................x10,x11,x12,x13,x14....................]
            R3: [..................................................x15,x16,x17,x18,x19]

            */
           int rows = (i == nprocs - 1)? MATRIX_DIM - (i * rows_per_rank): rows_per_rank;
            MPI_Recv(
                &x[offset],        // buffer
                rows,    // Cuantos elementos recibir
                MPI_DOUBLE,       // Tipo de dato
                i,                // rank del proceso origen
                MPI_ANY_TAG,      // tag
                MPI_COMM_WORLD,   // Grupo
                MPI_STATUS_IGNORE // Estatus ya que me van enviar 100 datos
            );

            offset += rows;
        }

        fmt::println("x = Ab:");
        imprimir_matriz(x, 1, MATRIX_DIM);

    }
    else
    {
        // 1. Recibir metadatos: [matrix_dim, rows_per_rank]
        std::vector<int> data(2);
        MPI_Recv(
            data.data(),          // buffer
            2,                    // count
            MPI_INT,              // datatype
            0,                    // rank origen
            MPI_ANY_TAG,          // tag
            MPI_COMM_WORLD,       // comm
            MPI_STATUS_IGNORE     // status
        );

        int matrix_dim = data[0];
        int rows_per_rank = data[1];

        // 2. Recibir bloque de filas de la matriz A
        std::vector<double> A_local(rows_per_rank * matrix_dim);
        MPI_Recv(
            A_local.data(),             // buffer
            rows_per_rank * matrix_dim, // Cuantos elementos recibir
            MPI_DOUBLE,                 // Tipo de dato
            0,                          // rank del proceso origen
            MPI_ANY_TAG,                // tag
            MPI_COMM_WORLD,             // Grupo
            MPI_STATUS_IGNORE           // Estatus ya que me van enviar 100 datos
        );

        
        if(rank==3){
                    fmt::println("Rank {} recibio la matriz A_local:",rank);
                    imprimir_matriz(A_local,rows_per_rank,matrix_dim);
                }

        // 3. Recibir vector b completo
        std::vector<double> b(matrix_dim);
        MPI_Recv(
            b.data(),         // buffer
            matrix_dim,       // Cuantos elementos recibir
            MPI_DOUBLE,       // Tipo de dato
            0,                // rank del proceso origen
            MPI_ANY_TAG,      // tag
            MPI_COMM_WORLD,   // Grupo
            MPI_STATUS_IGNORE // Estatus ya que me van enviar 100 datos
        );



        //Multiplicar A_local * b
        std::vector<double> x_local(rows_per_rank);
        multiplicar_matriz_vector(A_local, b, x_local, rows_per_rank, matrix_dim);


        //Enviar al rank 0 el resultado parcial
        MPI_Send(
            x_local.data(),   // buffer
            rows_per_rank,    // Cuantos elementos enviar
            MPI_DOUBLE,       // Tipo de dato
            0,                // rank del proceso destino
            0,                // tag
            MPI_COMM_WORLD    // Grupo
        );

    }

    MPI_Finalize();
    return 0;
}