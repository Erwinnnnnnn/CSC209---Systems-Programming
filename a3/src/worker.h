#ifndef WORKER_H
#define WORKER_H

#include "simulation.h"

void worker_loop(int read_fd, int write_fd);
void worker_set_bootstrap_config(const bootstrap_config_t *cfg);

#endif
