#include <unistd.h>
#include <stdio.h>

#include "pipes.h"


/*
   Create two pipes per worker:
   parent -> worker
   worker -> parent
*/
int create_worker_pipes(worker_pipe_t pipes[], int worker_count)
{
    for (int i = 0; i < worker_count; i++) {

        if (pipe(pipes[i].parent_to_worker) < 0) {
            perror("pipe");
            return -1;
        }

        if (pipe(pipes[i].worker_to_parent) < 0) {
            perror("pipe");
            return -1;
        }
    }

    return 0;
}


/*
   Parent keeps:
       write end of parent->worker
       read end of worker->parent
*/
void setup_parent_pipes(worker_pipe_t pipes[], int worker_count)
{
    for (int i = 0; i < worker_count; i++) {

        close(pipes[i].parent_to_worker[0]);   // parent doesn't read
        close(pipes[i].worker_to_parent[1]);   // parent doesn't write
    }
}


/*
   Worker keeps only its own pipes:
       read parent->worker
       write worker->parent
*/
void setup_worker_pipes(worker_pipe_t pipes[], int worker_id, int worker_count)
{
    for (int i = 0; i < worker_count; i++) {

        if (i == worker_id) {
            close(pipes[i].parent_to_worker[1]);   // worker doesn't write here
            close(pipes[i].worker_to_parent[0]);   // worker doesn't read here
        }
        else {
            close(pipes[i].parent_to_worker[0]);
            close(pipes[i].parent_to_worker[1]);
            close(pipes[i].worker_to_parent[0]);
            close(pipes[i].worker_to_parent[1]);
        }
    }
}


/*
   Close pipe descriptors still held by the parent after dispatch.
   parent_to_worker[1] is already closed before collect_results,
   so only close the read ends of worker_to_parent here.
*/
void close_all_pipes(worker_pipe_t pipes[], int worker_count)
{
    for (int i = 0; i < worker_count; i++) {
        close(pipes[i].worker_to_parent[0]);
    }
}
