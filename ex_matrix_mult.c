#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_matrix(const char* name, double* matrix, int rows, int cols) {
    printf("%s (%dx%d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%6.2f ", matrix[i * cols + j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char** argv) {
    int rank, size;
    double start_time, end_time;
    int M = 4, N = 4, P = 4;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    if (M % size != 0) {
        if (rank == 0) {
            printf("ERREUR: M doit être divisible par le nombre de processus\n");
        }
        MPI_Finalize();
        return 1;
    }
    
    int rows_per_proc = M / size;
    double *A = NULL, *B = NULL, *C = NULL;
    double *local_A, *local_C;
    
    if (rank == 0) {
        printf("=== Multiplication Matricielle ===\n");
        printf("A(%dx%d) × B(%dx%d) = C(%dx%d)\n", M, N, N, P, M, P);
        printf("Processus: %d, Lignes par proc: %d\n\n", size, rows_per_proc);
        
        A = (double*)malloc(M * N * sizeof(double));
        B = (double*)malloc(N * P * sizeof(double));
        C = (double*)malloc(M * P * sizeof(double));
        
        srand(42);
        for (int i = 0; i < M * N; i++) A[i] = rand() % 10;
        for (int i = 0; i < N * P; i++) B[i] = rand() % 10;
        
        print_matrix("Matrice A", A, M, N);
        print_matrix("Matrice B", B, N, P);
        
        start_time = MPI_Wtime();
    }
    
    local_A = (double*)malloc(rows_per_proc * N * sizeof(double));
    local_C = (double*)malloc(rows_per_proc * P * sizeof(double));
    B = (double*)malloc(N * P * sizeof(double));
    
    // Distribution de A
    MPI_Scatter(A, rows_per_proc * N, MPI_DOUBLE,
                local_A, rows_per_proc * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    
    // Broadcast de B
    MPI_Bcast(B, N * P, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    
    // Calcul local
    for (int i = 0; i < rows_per_proc; i++) {
        for (int j = 0; j < P; j++) {
            local_C[i * P + j] = 0.0;
            for (int k = 0; k < N; k++) {
                local_C[i * P + j] += local_A[i * N + k] * B[k * P + j];
            }
        }
    }
    
    // Collecte des résultats
    MPI_Gather(local_C, rows_per_proc * P, MPI_DOUBLE,
               C, rows_per_proc * P, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    
    if (rank == 0) {
        end_time = MPI_Wtime();
        print_matrix("Matrice C (Résultat)", C, M, P);
        printf("Temps: %.6f secondes\n", end_time - start_time);
        
        free(A);
        free(B);
        free(C);
    }
    
    free(local_A);
    free(local_C);
    if (rank != 0) free(B);
    
    MPI_Finalize();
    return 0;
}
