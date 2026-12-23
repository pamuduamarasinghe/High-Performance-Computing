#include <stdio.h>
#include <mpi.h>
#include <math.h>

double f(double x)
{
    return 2.0 * x * x + 2.0 * x + 1.0;
}

double trapezoidal(double a, double b, int n, int my_rank, int comm_sz)
{
    int local_n = n / comm_sz;
    double h = (b - a) / n;
    double local_a = a + my_rank * local_n * h;
    double local_b = local_a + local_n * h;

    double local_int = 0.5 * (f(local_a) + f(local_b));
    for (int i = 1; i < local_n; i++)
    {
        double x = local_a + i * h;
        local_int += f(x);
    }
    local_int *= h;

    double total_int = 0.0;
    if (my_rank != 0)
    {
        MPI_Send(&local_int, 1, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
    }
    else
    {
        total_int = local_int;
        for (int source = 1; source < comm_sz; source++)
        {
            MPI_Recv(&local_int, 1, MPI_DOUBLE, source, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            total_int += local_int;
        }
    }

    return total_int;
}

double simpsons(double a, double b, int n, int my_rank, int comm_sz)
{
    int local_n = n / comm_sz;
    if (n % comm_sz != 0 || local_n % 2 != 0)
    {
        if (my_rank == 0)
        {
            printf("Each process must have an even number of subintervals.\n");
        }
        return NAN;
    }

    double h = (b - a) / n;
    double local_a = a + my_rank * local_n * h;
    double local_b = local_a + local_n * h;

    double local_int = f(local_a) + f(local_b);
    for (int i = 1; i < local_n; i++)
    {
        double x = local_a + i * h;
        if (i % 2 != 0)
        {
            local_int += 4.0 * f(x);
        }
        else
        {
            local_int += 2.0 * f(x);
        }
    }
    local_int *= (h / 3.0);

    double total_int = 0.0;
    if (my_rank != 0)
    {
        MPI_Send(&local_int, 1, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD);
    }
    else
    {
        total_int = local_int;
        for (int source = 1; source < comm_sz; source++)
        {
            MPI_Recv(&local_int, 1, MPI_DOUBLE, source, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            total_int += local_int;
        }
    }

    return total_int;
}

int main(int argc, char *argv[])
{
    int my_rank, comm_sz;
    int n = 1024;
    double a = 0.0, b = 1.0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    double trap = trapezoidal(a, b, n, my_rank, comm_sz);
    double simp = simpsons(a, b, n, my_rank, comm_sz);

    if (my_rank == 0)
    {
        double analyt = 8.0 / 3.0; // Exact integral of 2x^2 + 2x + 1 on [0, 1]

        printf("Subintervals = %d, Processes = %d\n", n, comm_sz);
        printf("Trapezoidal integral [%.2f, %.2f] = %.15f\n", a, b, trap);
        printf("Simpson's integral   [%.2f, %.2f] = %.15f\n", a, b, simp);
        printf("Error from Trapezoidal rule: %.15e\n", fabs(analyt - trap));
        printf("Error from Simpson's rule:   %.15e\n", fabs(analyt - simp));
    }

    MPI_Finalize();
    return 0;
}

