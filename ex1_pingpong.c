#include <mpi.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char** argv) {
    int rank, size;
    char message[100];
    MPI_Status status;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    if (rank == 0) {
        strcpy(message, "Ping");
        MPI_Send(message, strlen(message) + 1, MPI_CHAR, 1, 0, MPI_COMM_WORLD);
        
        MPI_Recv(message, 100, MPI_CHAR, 1, 0, MPI_COMM_WORLD, &status);
        printf("Processus 0 a reçu : %s (de processus 1)\n", message);
        
    } else if (rank == 1) {
        MPI_Recv(message, 100, MPI_CHAR, 0, 0, MPI_COMM_WORLD, &status);
        printf("Processus 1 a reçu : %s (de processus 0)\n", message);
        
        strcpy(message, "Pong");
        MPI_Send(message, strlen(message) + 1, MPI_CHAR, 0, 0, MPI_COMM_WORLD);
    }
    
    MPI_Finalize();
    return 0;
}
