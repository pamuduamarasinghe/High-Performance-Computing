#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int without_sch(int argc, char *argv[]) {
    long num_steps = 100000000;
    double step, pi = 0.0, sum = 0.0;
    double start_time, end_time;

    step = 1.0 / (double)num_steps;
    start_time = omp_get_wtime();

    #pragma omp parallel for reduction(+:sum)
    for (long i = 0; i < num_steps; i++) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }

    pi = sum * step;
    end_time = omp_get_wtime();

    printf("Without Scheduling: Value of Pi: %.15f | Time: %f seconds\n", pi, end_time - start_time);
    return 0;
}



#define CHUNK_SIZE 10000

int Static_sch(int argc, char *argv[]) {
    long num_steps = 100000000;
    double step, pi = 0.0, sum = 0.0;
    double start_time, end_time;

    step = 1.0 / (double)num_steps;
    start_time = omp_get_wtime();

    #pragma omp parallel for schedule(static, CHUNK_SIZE) reduction(+:sum)
    for (long i = 0; i < num_steps; i++) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }

    pi = sum * step;
    end_time = omp_get_wtime();

    printf("Static Scheduling: Value of Pi: %.15f | Time: %f seconds\n", pi, end_time - start_time);
    return 0;
}

int Dynamic_sch(int argc, char *argv[]) {
    long num_steps = 100000000;
    double step, pi = 0.0, sum = 0.0;
    double start_time, end_time;

    step = 1.0 / (double)num_steps;
    start_time = omp_get_wtime();

    #pragma omp parallel for schedule(dynamic, CHUNK_SIZE) reduction(+:sum)
    for (long i = 0; i < num_steps; i++) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }

    pi = sum * step;
    end_time = omp_get_wtime();

    printf("Dynamic Scheduling:Value of Pi: %.15f | Time: %f seconds\n", pi, end_time - start_time);
    return 0;
}


int Guided_sch(int argc, char *argv[]) {
    long num_steps = 100000000;
    double step, pi = 0.0, sum = 0.0;
    double start_time, end_time;

    step = 1.0 / (double)num_steps;
    start_time = omp_get_wtime();

    #pragma omp parallel for schedule(guided, CHUNK_SIZE) reduction(+:sum)
    for (long i = 0; i < num_steps; i++) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }

    pi = sum * step;
    end_time = omp_get_wtime();

    printf("Guided Scheduling: Value of Pi: %.15f | Time: %f seconds\n", pi, end_time - start_time);
    return 0;
}
int main(){

    printf("Calculating Pi using different scheduling strategies:\n");
    without_sch(0, NULL);
    Static_sch(0, NULL);
    Dynamic_sch(0, NULL);
    Guided_sch(0, NULL);

    return 0;
}

