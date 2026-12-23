#include <mpi.h>      // Includes MPI library functions
#include <stdio.h>    // Includes printf() and fprintf()

int main(int argc, char *argv[]) {

    // Stars the MPI environment.
    MPI_Init(&argc, &argv);

    // Sets variables:
    // rank = unique ID of each process
    // size = total number of processes
    // data = value that will be sent and received
    int rank, size, data;

    // Get the rank (ID) of the current process.
    // MPI_COMM_WORLD represents all processes
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Get the total number of running processes
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Check whether at least two processes are available.
    if (size < 2) {

        // Display an error message if there are fewer than
        // two processes.
        fprintf(stderr, "This example requires at least two processes.\n");

        // Terminate all processes in the communicator.
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    // Process with rank 0 acts as the sender.
    if (rank == 0) {

        // Assign the value 42 to the data variable.
        data = 42;

        // Send the data to process with rank 1.
        MPI_Send(&data, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);

    }

    // Process with rank 1 acts as the receiver.
    else if (rank == 1) {

        // Receive the data sent by process 0.
        MPI_Recv(&data, 1, MPI_INT, 0, 0,
                 MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        // Display the received value.
        printf("Process 1 received data: %d\n", data);
    }

    // Terminate the MPI environment.
    MPI_Finalize();

    return 0;
}