
#include <stdio.h>
#include <mpi.h>
#include <math.h>

// Function
double f(double x)
{
    return 2*x*x + 2*x + 1;
}

float Trapaziodal(int argc, char *argv[])
{
    int my_rank, comm_sz;
    int n = 1024;
    int local_n;

    double a = 0.0, b = 1.0;  // from 0 to 1
    double h, local_a, local_b;
    double local_int, total_int;

    int source;

    // Initialize
    MPI_Init(&argc, &argv);

    // rank of the current process
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

    // total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    // trapezoid rule
    h = (b - a) / n;

    local_n = n / comm_sz;

    local_a = a + my_rank * local_n * h;
    local_b = local_a + local_n * h;

    // Calculate local integral using Trapezoidal Rule
    local_int = 0.5 * (f(local_a) + f(local_b));

    for (int i = 1; i < local_n; i++)
    {
        double x = local_a + i * h;

        local_int += f(x);
    }

    local_int = local_int * h;

    // Send local integral to process 0
    if (my_rank != 0)
    {
        MPI_Send(&local_int, 1, MPI_DOUBLE,
                 0, 0, MPI_COMM_WORLD);
    }
    else
    {
        // Process 0 starts with its own local integral
        total_int = local_int;

        // Receive and add integrals from other processes
        for (source = 1; source < comm_sz; source++)
        {
            MPI_Recv(&local_int, 1, MPI_DOUBLE,
                     source, 0, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);

            total_int += local_int;
        }

        printf("Number of trapezoids = %d\n", n);
        printf("Number of processes = %d\n", comm_sz);

        printf("Integral from %.2f to %.2f = %.15f\n",
               a, b, total_int);
    }

    // Finalize MPI environment
    MPI_Finalize();

    total_int_trap = total_int;

    return total_int_trap;
}

float simpsons(int argc, char *argv[])
{
    int my_rank, comm_sz;
    int n = 1024;
    int local_n;

    double a = 0.0, b = 3.0;
    double h, local_a, local_b;
    double local_int, total_int;

    int source;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);

    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    // Calculate the step size
    h = (b - a) / n;

    local_n = n / comm_sz;

    // Simpson's 1/3 rule requires an even number
    // of subintervals for each process
    if (n % comm_sz != 0 || local_n % 2 != 0)
    {
        if (my_rank == 0)
            printf("Each process must have an even number of subintervals.\n");

        MPI_Finalize();
        return 1;
    }

    // Calculate local integration limits
    local_a = a + my_rank * local_n * h;
    local_b = local_a + local_n * h;

    // Calculate local integral using Simpson's 1/3 rule
    local_int = f(local_a) + f(local_b);

    for (int i = 1; i < local_n; i++)
    {
        double x = local_a + i * h;

        // Odd points have coefficient 4
        if (i % 2 != 0)
        {
            local_int += 4 * f(x);
        }
        // Even points have coefficient 2
        else
        {
            local_int += 2 * f(x);
        }
    }

    // Multiply by h/3
    local_int = (h / 3.0) * local_int;

    // Send local integral to process 0
    if (my_rank != 0)
    {
        MPI_Send(&local_int, 1, MPI_DOUBLE,
                 0, 0, MPI_COMM_WORLD);
    }
    else
    {

        total_int = local_int;

        for (source = 1; source < comm_sz; source++)
        {
            MPI_Recv(&local_int, 1, MPI_DOUBLE,
                     source, 0, MPI_COMM_WORLD,
                     MPI_STATUS_IGNORE);

            total_int += local_int;
        }

        printf("Number of subintervals = %d\n", n);
        printf("Number of processes = %d\n", comm_sz);

        printf("Integral from %.2f to %.2f = %.15f\n",
               a, b, total_int);

    MPI_Finalize();

    total_int_simpson = total_int;

    return total_int_simpson;
}


int main()
{

 printf("Calculation from Trapazodial rule\n");  
 float trap = trapaziodal(0,NULL);

printf("Calculation from Simpsons rule\n"); 
 float simp = simpsons(0,NULL);

 // analytical solution
float analyt = 2.6666  // fx from 0 to 1

// error

printf("Error from Trapazodial rule: %.15f\n", fabs(analyt - trap));
printf("Error from Simpsons rule: %.15f\n", fabs(analyt - simp));


    return 0;
}