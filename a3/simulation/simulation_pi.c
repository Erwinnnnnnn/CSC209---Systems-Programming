#include <stdlib.h>
#include "simulation.h"

/*
   Monte Carlo estimation of pi.
   Randomly samples points in the unit square and counts
   how many fall inside the unit circle.
   Returns the number of points inside the circle.
*/
int simulate_pi(int trials)
{
    int inside = 0;

    for (int i = 0; i < trials; i++) {
        /* TODO: replace with a better RNG (e.g. rand_r with per-worker seed) */
        double x = (double)rand() / RAND_MAX;
        double y = (double)rand() / RAND_MAX;

        if (x * x + y * y < 1.0)
            inside++;
    }

    return inside;
}

/* TODO: implement simulate_random_walk — stub so project compiles */
int simulate_random_walk(int trials)
{
    (void)trials;   /* suppress unused parameter warning */
    return 0;
}

/* TODO: implement simulate_gbm — stub so project compiles */
int simulate_gbm(int trials)
{
    (void)trials;
    return 0;
}

/* TODO: implement simulate_option_price — stub so project compiles */
int simulate_option_price(int trials)
{
    (void)trials;
    return 0;
}
