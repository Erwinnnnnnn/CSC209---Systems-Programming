#ifndef SIMULATION_H
#define SIMULATION_H

#include "protocol.h"

/* simulation type codes */
typedef enum {
    SIM_PI           = 0,
    SIM_RANDOM_WALK  = 1,
    SIM_GBM          = 2,
    SIM_OPTION_PRICE = 3
} simulation_type_t;

/* dispatcher — called by worker */
int run_simulation(const job_msg_t *job);

/* individual simulation functions */
int simulate_pi(int trials);

/* TODO: implement when ready */
int simulate_random_walk(int trials);
int simulate_gbm(int trials);
int simulate_option_price(int trials);

#endif
