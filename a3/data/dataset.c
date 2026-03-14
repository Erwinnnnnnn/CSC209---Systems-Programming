#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "dataset.h"

/*
   Load a single-column CSV file into a dataset.
   Skips the header row if present.

   TODO: support multi-column CSVs
   TODO: support OHLCV format for price path simulations (open, high, low, close, volume)
   TODO: add validation for negative prices or malformed rows
*/
int load_dataset(const char *filename, dataset_t *ds)
{
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("fopen");
        return -1;
    }

    ds->values = malloc(sizeof(double) * MAX_ROWS);
    if (!ds->values) {
        perror("malloc");
        fclose(f);
        return -1;
    }

    strncpy(ds->filename, filename, sizeof(ds->filename) - 1);
    ds->filename[sizeof(ds->filename) - 1] = '\0';
    ds->rows = 0;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        /* TODO: skip header row detection is naive — improve for real CSVs */
        if (ds->rows == 0 && (line[0] < '0' || line[0] > '9')) {
            continue;   /* skip header */
        }
        if (ds->rows >= MAX_ROWS) {
            fprintf(stderr, "Warning: dataset exceeds MAX_ROWS %d, truncating\n",
                    MAX_ROWS);
            break;
        }
        ds->values[ds->rows++] = atof(line);
    }

    fclose(f);

    if (ds->rows == 0) {
        fprintf(stderr, "Warning: no data loaded from %s\n", filename);
        free(ds->values);
        ds->values = NULL;
        return -1;
    }

    return 0;
}

/*
   Free memory allocated by load_dataset.
*/
void free_dataset(dataset_t *ds)
{
    if (ds->values) {
        free(ds->values);
        ds->values = NULL;
    }
    ds->rows = 0;
}

/*
   Compute basic statistics over a loaded dataset.

   TODO: add skewness and kurtosis
   TODO: add autocorrelation for time series data
   TODO: add rolling window statistics for GBM calibration
*/
int compute_statistics(const dataset_t *ds, stats_t *stats)
{
    if (!ds->values || ds->rows == 0) {
        fprintf(stderr, "compute_statistics: empty dataset\n");
        return -1;
    }

    double sum = 0.0;
    stats->min = ds->values[0];
    stats->max = ds->values[0];

    for (int i = 0; i < ds->rows; i++) {
        sum += ds->values[i];
        if (ds->values[i] < stats->min) stats->min = ds->values[i];
        if (ds->values[i] > stats->max) stats->max = ds->values[i];
    }

    stats->mean = sum / ds->rows;

    double var_sum = 0.0;
    for (int i = 0; i < ds->rows; i++) {
        double diff = ds->values[i] - stats->mean;
        var_sum += diff * diff;
    }

    stats->variance = var_sum / ds->rows;
    stats->std_dev  = sqrt(stats->variance);

    return 0;
}
