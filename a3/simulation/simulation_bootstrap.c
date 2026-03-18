#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "simulation.h"

#define LINE_BUF 256

int read_bootstrap_config(const char *filename, bootstrap_config_t *cfg)
{
    char path[512];  // adjust size if needed

    snprintf(path, sizeof(path), "data/%s", filename);

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    cfg->count = 0;
    cfg->trials = 10000;
    cfg->seed = (unsigned int)time(NULL);

    char line[LINE_BUF];
    int in_simulation = 0;
    int in_data = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {

        if (line[0] == '\n' || line[0] == '\0')
            continue;

        line[strcspn(line, "\n")] = '\0';

        if (strcmp(line, "[simulation]") == 0) {
            in_simulation = 1;
            in_data = 0;
            continue;
        }

        if (strcmp(line, "[data]") == 0) {
            in_simulation = 0;
            in_data = 1;
            continue;
        }

        if (in_simulation) {

            if (strncmp(line, "trials=", 7) == 0)
                cfg->trials = strtol(line + 7, NULL, 10);

            else if (strncmp(line, "seed=", 5) == 0)
                cfg->seed = strtoul(line + 5, NULL, 10);
        }

        else if (in_data) {

            if (cfg->count >= MAX_DATA_POINTS) {
                fprintf(stderr,"Too many data points\n");
                fclose(fp);
                return -1;
            }

            cfg->values[cfg->count++] = strtol(line,NULL,10);
        }
    }

    fclose(fp);

    if (cfg->count == 0) {
        fprintf(stderr,"No data found\n");
        return -1;
    }

    return 0;
}

sim_result_t simulate_bootstrap_mean(const bootstrap_config_t *cfg,
                                     long trials,
                                     unsigned int *seed)
{
    sim_result_t result;

    result.n = 0;
    result.sum = 0;
    result.sum_sq = 0;

    for (long i=0;i<trials;i++)
    {
        int idx = rand_r(seed) % cfg->count;
        int x = cfg->values[idx];

        result.n++;
        result.sum += x;
        result.sum_sq += (double)x * x;
    }

    return result;
}

void print_summary(const sim_result_t *res)
{
    double mean = res->sum / res->n;

    double variance =
        (res->sum_sq - (res->sum * res->sum)/res->n)/(res->n - 1);

    double se = sqrt(variance/res->n);

    printf("Samples: %ld\n",res->n);
    printf("Mean: %.6f\n",mean);
    printf("Variance: %.6f\n",variance);
    printf("Standard Error: %.6f\n",se);
}
