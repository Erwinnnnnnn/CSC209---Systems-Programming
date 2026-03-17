#ifndef PARENT_CONTROLLER_H
#define PARENT_CONTROLLER_H

void start_parent_controller(const char *input_file,
                             int worker_count,
                             int total_jobs,
                             int trials_per_job,
                             int sim_type);

#endif

