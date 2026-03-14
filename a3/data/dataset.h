#ifndef DATASET_H
#define DATASET_H

/* maximum number of rows a dataset can hold */
#define MAX_ROWS 100000

/*
   Represents a loaded dataset.
*/
typedef struct {
    double *values;   /* array of data points */
    int     rows;     /* number of rows loaded */
    char    filename[256];
} dataset_t;

/*
   Statistical summary of a dataset.
*/
typedef struct {
    double mean;
    double variance;
    double std_dev;
    double min;
    double max;
} stats_t;

/*
   Load a single-column CSV file into a dataset.
   Returns 0 on success, -1 on failure.

   TODO: extend to support multi-column CSVs (e.g. OHLCV data)
*/
int load_dataset(const char *filename, dataset_t *ds);

/*
   Free memory allocated by load_dataset.
*/
void free_dataset(dataset_t *ds);

/*
   Compute basic statistics over a loaded dataset.
   Returns 0 on success, -1 if dataset is empty.

   TODO: extend with skewness, kurtosis, autocorrelation
*/
int compute_statistics(const dataset_t *ds, stats_t *stats);

#endif
