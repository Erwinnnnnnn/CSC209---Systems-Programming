#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "protocol.h"
#include "simulation.h"


/*
   Handles execution of a single job.
*/
static void handle_job(int write_fd, const job_msg_t *job)
{
    result_msg_t result;

    /* copy job metadata */
    result.job_id = job->job_id;
    result.trials = job->trials;

    /* run the simulation through dispatcher */
    result.successes = run_simulation(job);

    /* send result back to parent */
    if (send_result(write_fd, &result) < 0) {
        fprintf(stderr, "Worker failed to send result\n");
        exit(EXIT_FAILURE);
    }
}


/*
   Main worker loop.
   Continuously receives jobs until the parent closes the pipe.
*/
void worker_loop(int read_fd, int write_fd)
{
    job_msg_t job;

    while (1) {

        int status = receive_job(read_fd, &job);

        if (status == 1) {
            /* parent closed pipe → shutdown */
            break;
        }

        if (status < 0) {
            fprintf(stderr, "Worker failed to receive job\n");
            exit(EXIT_FAILURE);
        }

        handle_job(write_fd, &job);
    }

    close(read_fd);
    close(write_fd);

    exit(EXIT_SUCCESS);
}
