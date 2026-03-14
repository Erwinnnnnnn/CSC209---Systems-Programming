#include <stdio.h>
#include <stdlib.h>
#include "protocol.h"
#include "parent_controller.h"
#include "pipes.h"

/*
   Print usage message.
*/
static void usage(const char *prog)
{
    fprintf(stderr, "Usage: %s [-w workers] [-j jobs] [-t trials]\n", prog);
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

    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-' && argv[i][1] != '\0' && argv[i][2] == '\0') {
            if (i + 1 >= argc) usage(argv[0]);
	    char *end;
	    long val = strtol(argv[i + 1], &end, 10);
	    if (*end != '\0' || val <= 0 || val > 10000000) {
	        fprintf(stderr, "Error: %s value must be a positive integer <= 10000000\n", argv[i]);
	        usage(argv[0]);
	    }

            switch (argv[i][1]) {
		case 'w': workers = (int)val; break;
		case 'j': jobs    = (int)val; break;
		case 't': trials  = (int)val; break;

                default:  usage(argv[0]);
            }
            i++;  /* skip the value we just consumed */
        } else {
            usage(argv[0]);
        }
    }

    printf("Starting Monte Carlo pi simulation\n");
    printf("  workers = %d\n", workers);
    printf("  jobs    = %d\n", jobs);
    printf("  trials  = %d\n", trials);
    printf("\n");

    start_parent_controller(workers, jobs, trials);
    return 0;
}
