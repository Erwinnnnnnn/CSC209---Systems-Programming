#ifndef PIPES_H
#define PIPES_H

#define MAX_WORKERS 16

/*
   Represents the pair of pipes used for communication
   between the parent and a single worker.
*/
typedef struct {
    int parent_to_worker[2];   // parent writes, worker reads
    int worker_to_parent[2];   // worker writes, parent reads
} worker_pipe_t;


/*
   Creates the pipe pairs needed for each worker.
   Returns 0 on success, -1 on failure.
*/
int create_worker_pipes(worker_pipe_t pipes[], int worker_count);


/*
   Configures pipe ends for the parent process.
   Closes unused descriptors.
*/
void setup_parent_pipes(worker_pipe_t pipes[], int worker_count);


/*
   Configures pipe ends for a worker process.
   Closes unused descriptors.
*/
void setup_worker_pipes(worker_pipe_t pipes[], int worker_id, int worker_count);


/*
   Closes pipe descriptors still held by the parent after dispatch.
   Call only after the write ends of parent_to_worker have already
   been closed.
*/
void close_all_pipes(worker_pipe_t pipes[], int worker_count);

#endif
