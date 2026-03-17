#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "protocol.h"
#include "parent_controller.h"
#include "pipes.h"

/*
   Print usage message.
*/
static void usage(const char *prog)
{
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "  %s pi [-w workers] [-j jobs] [-t trials]\n", prog);
    fprintf(stderr, "  %s bootstrap <input_file> [-w workers] [-j jobs] [-t trials]\n", prog);
    fprintf(stderr, "\n");
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  -w  number of worker processes (default %d, max %d)\n",
            DEFAULT_WORKERS, MAX_WORKERS);
    fprintf(stderr, "  -j  total number of jobs       (default %d)\n", DEFAULT_JOBS);
    fprintf(stderr, "  -t  trials per job             (default %d)\n", DEFAULT_TRIALS);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
    int workers = DEFAULT_WORKERS;
    int jobs    = DEFAULT_JOBS;
    int trials  = DEFAULT_TRIALS;

    int sim_type = -1;
    const char *input_file = NULL;

    if (argc < 2) {
        usage(argv[0]);
    }

    /* first argument selects simulation mode */
    if (strcmp(argv[1], "pi") == 0) {
        sim_type = SIM_PI;
    }
    else if (strcmp(argv[1], "bootstrap") == 0) {
        sim_type = SIM_BOOTSTRAP;

        if (argc < 3) {
            usage(argv[0]);
        }

        input_file = argv[2];
    }
    else {
        usage(argv[0]);
    }

    /* parse remaining optional flags */
    int start_index = (sim_type == SIM_BOOTSTRAP) ? 3 : 2;

    for (int i = start_index; i < argc; i++) {
        if (argv[i][0] == '-' && argv[i][1] != '\0' && argv[i][2] == '\0') {
            if (i + 1 >= argc) usage(argv[0]);

            char *end;
            long val = strtol(argv[i + 1], &end, 10);

            if (*end != '\0' || val <= 0 || val > 10000000) {
                fprintf(stderr,
                        "Error: %s value must be a positive integer <= 10000000\n",
                        argv[i]);
                usage(argv[0]);
            }

            switch (argv[i][1]) {
                case 'w':
                    workers = (int)val;
                    break;
                case 'j':
                    jobs = (int)val;
                    break;
                case 't':
                    trials = (int)val;
                    break;
                default:
                    usage(argv[0]);
            }

            i++;  /* skip the value we just consumed */
        }
        else {
            usage(argv[0]);
        }
    }

    if (workers > MAX_WORKERS) {
        fprintf(stderr, "Error: workers cannot exceed MAX_WORKERS (%d)\n", MAX_WORKERS);
        return EXIT_FAILURE;
    }

    if (sim_type == SIM_PI) {
        printf("Starting Monte Carlo PI simulation\n");
        printf("  workers = %d\n", workers);
        printf("  jobs    = %d\n", jobs);
        printf("  trials  = %d\n", trials);
        printf("\n");

        start_parent_controller(NULL, workers, jobs, trials, SIM_PI);
    }
    else if (sim_type == SIM_BOOTSTRAP) {
        printf("Starting Monte Carlo bootstrap simulation\n");
        printf("  input   = %s\n", input_file);
        printf("  workers = %d\n", workers);
        printf("  jobs    = %d\n", jobs);
        printf("  trials  = %d\n", trials);
        printf("\n");

        start_parent_controller(input_file, workers, jobs, trials, SIM_BOOTSTRAP);
    }
    else {
        fprintf(stderr, "Unknown simulation type.\n");
        return EXIT_FAILURE;
    }

    return 0;
}
