#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    int value;
    MPI_Status status;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    printf("\n VERSION MANUELLE \n");
    if (rank == 0) {
        value = 100;
        printf("Processus 0 diffuse la valeur %d\n", value);
        for (int i = 1; i < size; i++) {
            MPI_Send(&value, 1, MPI_INT, i, 0, MPI_COMM_WORLD);
        }
    } else {
        MPI_Recv(&value, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, &status);
        printf("Processus %d a reçu : %d\n", rank, value);
    }
    
    MPI_Barrier(MPI_COMM_WORLD);
    
    printf("\n VERSION MPI_BCAST \n");
    if (rank == 0) {
        value = 200;
        printf("Processus 0 diffuse la valeur %d avec MPI_Bcast\n", value);
    }
    
    MPI_Bcast(&value, 1, MPI_INT, 0, MPI_COMM_WORLD);
    
    if (rank != 0) {
        printf("Processus %d a reçu : %d\n", rank, value);
    }
    
    MPI_Finalize();
    return 0;
}
