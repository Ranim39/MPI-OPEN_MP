#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    int rank, size;
    int N = 2;
    int *send_buffer = NULL;
    int recv_buffer[2];
    int *result_buffer = NULL;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    if (rank == 0) {
        send_buffer = (int*)malloc(N * size * sizeof(int));
        result_buffer = (int*)malloc(N * size * sizeof(int));
        
        printf("Tableau initial : [");
        for (int i = 0; i < N * size; i++) {
            send_buffer[i] = i;
            printf("%d%s", send_buffer[i], (i < N*size-1) ? "," : "");
        }
        printf("]\n\n");
    }
    
    MPI_Scatter(send_buffer, N, MPI_INT, recv_buffer, N, MPI_INT, 0, MPI_COMM_WORLD);
    
    printf("Processus %d a reçu : [%d,%d]", rank, recv_buffer[0], recv_buffer[1]);
    
    for (int i = 0; i < N; i++) {
        recv_buffer[i] *= 2;
    }
    
    printf(" -> devient [%d,%d]\n", recv_buffer[0], recv_buffer[1]);
    
    MPI_Gather(recv_buffer, N, MPI_INT, result_buffer, N, MPI_INT, 0, MPI_COMM_WORLD);
    
    if (rank == 0) {
        printf("\nTableau final : [");
        for (int i = 0; i < N * size; i++) {
            printf("%d%s", result_buffer[i], (i < N*size-1) ? "," : "");
        }
        printf("]\n");
        
        free(send_buffer);
        free(result_buffer);
    }
    
    MPI_Finalize();
    return 0;
}
