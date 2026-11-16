#include <stdio.h>
#include <stdlib.h> 
#include <omp.h>

// Value of Pi using openmp

int main(int argc, char *argv[]) {
    long num_steps = 100000000;
    double step;
    double pi = 0.0;
    int i;

    step = 1.0 / (double)num_steps;

    #pragma omp parallel
    {
        double x, sum = 0.0;
        int id = omp_get_thread_num();
        int num_threads = omp_get_num_threads();
        for (i = id; i < num_steps; i += num_threads) {
            x = (i + 0.5) * step;
            sum += 4.0 / (1.0 + x * x);
        }
        #pragma omp atomic
        pi += sum * step;
    }

    printf("Value of Pi: %.15f\n", pi);
    return 0;
}