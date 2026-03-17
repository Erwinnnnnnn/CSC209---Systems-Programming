#ifndef SIMULATION_H
#define SIMULATION_H

#include "protocol.h"

#define MAX_DATA_POINTS 1024

typedef struct {
    int values[MAX_DATA_POINTS];   /* dataset values */
    int count;                     /* number of values */
    long trials;                   /* number of trials */
    unsigned int seed;             /* RNG seed */
} bootstrap_config_t;

typedef struct {
    long n;            /* sample count */
    double sum;        /* sum of samples */
    double sum_sq;     /* sum of squares */
} sim_result_t;

/* dispatcher — called by worker */
int run_simulation(const job_msg_t *job);

/* individual simulation functions */
int simulate_pi(int trials);

int read_bootstrap_config(const char *filename,
                          bootstrap_config_t *cfg);

sim_result_t simulate_bootstrap_mean(const bootstrap_config_t *cfg,
                                     long trials,
                                     unsigned int *seed);

void print_summary(const sim_result_t *res);


/* TODO: implement when ready */
int simulate_random_walk(int trials);
int simulate_gbm(int trials);
int simulate_option_price(int trials);

#endif
