#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    int local_value, sum, product, max_val, min_val;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    local_value = rank;
    
    MPI_Reduce(&local_value, &sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_value, &product, 1, MPI_INT, MPI_PROD, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_value, &max_val, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_value, &min_val, 1, MPI_INT, MPI_MIN, 0, MPI_COMM_WORLD);
    
    if (rank == 0) {
        printf("Résultats avec %d processus:\n", size);
        printf("Somme des rangs   : %d\n", sum);
        printf("Produit des rangs : %d\n", product);
        printf("Maximum des rangs : %d\n", max_val);
        printf("Minimum des rangs : %d\n", min_val);
    }
    
    MPI_Finalize();
    return 0;
}
