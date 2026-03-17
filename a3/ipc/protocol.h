#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stddef.h>

/* default simulation parameters */
#define DEFAULT_WORKERS       4
#define DEFAULT_JOBS         16
#define DEFAULT_TRIALS    10000

/* simulation type codes */
#define SIM_PI             0
#define SIM_RANDOM_WALK    1
#define SIM_GBM            2
#define SIM_OPTION_PRICE   3
#define SIM_BOOTSTRAP      4

/*
   Message sent from parent to worker.
   Defines a simulation job.
*/
typedef struct {
    int job_id;
    int trials;
    int sim_type;
} job_msg_t;


/*
   Message sent from worker to parent.
   Contains simulation results.

   For PI:
       int_result = number of successes
       trials     = total trials

   For BOOTSTRAP:
       n, sum, sum_sq are used
*/
typedef struct {
    int job_id;
    int sim_type;

    int int_result;
    long trials;

    long n;
    double sum;
    double sum_sq;
} result_msg_t;


/* low-level helpers */
int write_full(int fd, const void *buffer, size_t total_bytes);
int read_full(int fd, void *buffer, size_t total_bytes);


/* protocol interface */
int send_job(int fd, const job_msg_t *job);
int receive_job(int fd, job_msg_t *job);

int send_result(int fd, const result_msg_t *result);
int receive_result(int fd, result_msg_t *result);

#endif
