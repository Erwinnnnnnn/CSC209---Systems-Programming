#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/select.h>

#include "parent_controller.h"
#include "pipes.h"
#include "protocol.h"
#include "simulation.h"
#include "worker.h"


/*
   Fork worker processes.
*/
static void spawn_workers(worker_pipe_t pipes[], int worker_count)
{
    for (int i = 0; i < worker_count; i++) {

        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) {
            /* worker process */

            setup_worker_pipes(pipes, i, worker_count);

            int read_fd  = pipes[i].parent_to_worker[0];
            int write_fd = pipes[i].worker_to_parent[1];

            worker_loop(read_fd, write_fd);
        }
    }

    /* parent setup */
    setup_parent_pipes(pipes, worker_count);
}


/*
   Send jobs to workers (round-robin).
*/
static void dispatch_jobs(worker_pipe_t pipes[],
                          int worker_count,
                          int total_jobs,
                          int trials_per_job)
{
    for (int j = 0; j < total_jobs; j++) {

        int worker_id = j % worker_count;

        job_msg_t job;
        job.job_id = j;
        job.trials = trials_per_job;
	job.sim_type = SIM_PI; /*TODO: REMOVE AFTER IMPLEMENTATIONS*/

        int fd = pipes[worker_id].parent_to_worker[1];

        if (send_job(fd, &job) < 0) {
            fprintf(stderr, "Failed to dispatch job %d\n", j);
            exit(EXIT_FAILURE);
        }
    }
}


/*
   Collect results from workers.
*/
static void collect_results(worker_pipe_t pipes[],
                            int worker_count,
                            int total_jobs)
{
    int completed       = 0;
    int total_successes = 0;
    int total_trials    = 0;

    /* track which workers are still open */
    int active[MAX_WORKERS];
    for (int i = 0; i < worker_count; i++)
        active[i] = 1;

    while (completed < total_jobs) {
        fd_set read_fds;
        FD_ZERO(&read_fds);
        int max_fd = -1;

        for (int i = 0; i < worker_count; i++) {
            if (!active[i]) continue;
            int fd = pipes[i].worker_to_parent[0];
            FD_SET(fd, &read_fds);
            if (fd > max_fd) max_fd = fd;
        }

        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i < worker_count; i++) {
            if (!active[i]) continue;
            int fd = pipes[i].worker_to_parent[0];
            if (!FD_ISSET(fd, &read_fds)) continue;

            result_msg_t result;
            int status = receive_result(fd, &result);

            if (status == 1) {
                /* worker pipe closed, no more results from this worker */
                active[i] = 0;
                continue;
            }
            if (status < 0) {
                fprintf(stderr, "Failed to receive result from worker %d\n", i);
                exit(EXIT_FAILURE);
            }

            total_successes += result.successes;
            total_trials    += result.trials;
            completed++;
        }
    }

    double pi_estimate = 4.0 * total_successes / total_trials;
    printf("Aggregated results:\n");
    printf("  successes = %d\n", total_successes);
    printf("  trials    = %d\n", total_trials);
    printf("  pi ~= %.6f\n",     pi_estimate);
}


/*
   Wait for workers to terminate.
*/
static void cleanup_workers(int worker_count)
{
    for (int i = 0; i < worker_count; i++) {
        wait(NULL);
    }
}


/*
   Entry point for parent controller.
*/
void start_parent_controller(int worker_count,
                             int total_jobs,
                             int trials_per_job)
{
    if (worker_count > MAX_WORKERS) {
        fprintf(stderr, "worker_count %d exceeds MAX_WORKERS %d\n",
                worker_count, MAX_WORKERS);
        exit(EXIT_FAILURE);
    }

    worker_pipe_t pipes[MAX_WORKERS];

    /* create pipes */
    if (create_worker_pipes(pipes, worker_count) < 0) {
        fprintf(stderr, "Failed to create pipes\n");
        exit(EXIT_FAILURE);
    }

    /* spawn worker processes */
    spawn_workers(pipes, worker_count);

    /* send jobs */
    dispatch_jobs(pipes, worker_count, total_jobs, trials_per_job);

    /* close job pipes so workers detect EOF */
    for (int i = 0; i < worker_count; i++) {
        close(pipes[i].parent_to_worker[1]);
    }

    /* collect results */
    collect_results(pipes, worker_count, total_jobs);

    /* wait for workers */
    cleanup_workers(worker_count);

    /* close remaining pipes */
    close_all_pipes(pipes, worker_count);
}
