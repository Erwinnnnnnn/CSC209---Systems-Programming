#include <stdio.h>
#include "simulation.h"
#include "protocol.h"

/*
   Maps job simulation_type to the correct simulation function.
   Returns number of successes, or -1 on error.
*/
int run_simulation(const job_msg_t *job)
{
    switch (job->sim_type) {
        case SIM_PI:
            return simulate_pi(job->trials);

        /* TODO: case SIM_RANDOM_WALK: return simulate_random_walk(job->trials); */
        /* TODO: case SIM_GBM:         return simulate_gbm(job->trials);         */
        /* TODO: case SIM_OPTION_PRICE: return simulate_option_price(job->trials); */

        default:
            fprintf(stderr, "Unknown simulation type: %d\n", job->sim_type);
            return -1;
    }
}
