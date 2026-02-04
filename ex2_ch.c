#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    int hops = 0;
    MPI_Status status;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    if (rank == 0) {
        hops = 0;
        MPI_Send(&hops, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
    } else {
        MPI_Recv(&hops, 1, MPI_INT, rank - 1, 0, MPI_COMM_WORLD, &status);
        hops++;
        printf("Processus %d a reçu le message (%d saut%s)\n", 
               rank, hops, hops > 1 ? "s" : "");
        
        if (rank < size - 1) {
            MPI_Send(&hops, 1, MPI_INT, rank + 1, 0, MPI_COMM_WORLD);
        }
    }
    
    MPI_Finalize();
    return 0;
}
