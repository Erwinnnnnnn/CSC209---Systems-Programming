#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "protocol.h"
#include "simulation.h"

static bootstrap_config_t g_bootstrap_cfg;
static int g_bootstrap_loaded = 0;


/*
   Handles execution of a single job.
*/
static void handle_job(int write_fd, const job_msg_t *job)
{
    result_msg_t result;

    result.job_id = job->job_id;
    result.sim_type = job->sim_type;

    result.int_result = 0;
    result.trials = 0;

    result.n = 0;
    result.sum = 0.0;
    result.sum_sq = 0.0;

    /* This is for bootstrap */
    if (job->sim_type == SIM_BOOTSTRAP) {

        if (!g_bootstrap_loaded) {
            fprintf(stderr, "Worker: bootstrap config not loaded\n");
            exit(EXIT_FAILURE);
        }

        unsigned int seed =
            g_bootstrap_cfg.seed ^
            (unsigned int)getpid() ^
            (unsigned int)job->job_id;

        sim_result_t sim =
            simulate_bootstrap_mean(&g_bootstrap_cfg, job->trials, &seed);

        result.n = sim.n;
        result.sum = sim.sum;
        result.sum_sq = sim.sum_sq;
    }

    /* This is for the PI sim */
    else {
        result.int_result = run_simulation(job);
        result.trials = job->trials;
    }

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

/*
   Called once after fork or before worker_loop starts to provide
   the bootstrap dataset to this worker.
*/
void worker_set_bootstrap_config(const bootstrap_config_t *cfg)
{
    if (cfg == NULL) {
        fprintf(stderr, "worker_set_bootstrap_config: cfg is NULL\n");
        exit(EXIT_FAILURE);
    }

    g_bootstrap_cfg = *cfg;
    g_bootstrap_loaded = 1;
}
