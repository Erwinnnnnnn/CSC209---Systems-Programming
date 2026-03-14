#include <unistd.h>
#include <errno.h>
#include <stdio.h>

#include "protocol.h"

/*
   Ensures that the entire buffer is written to the file descriptor.
*/
int write_full(int fd, const void *buffer, size_t total_bytes)
{
    size_t bytes_written = 0;
    const char *buf = buffer;

    while (bytes_written < total_bytes) {

        ssize_t result = write(fd,
                               buf + bytes_written,
                               total_bytes - bytes_written);

        if (result < 0) {
       	    if (errno == EINTR)
	        continue;        // retry write
            perror("write");
                return -1;
        }

        if (result == 0) {
            return -1;
        }

        bytes_written += result;
    }

    return 0;
}


/*
   Ensures that the entire buffer is read from the file descriptor.
*/
int read_full(int fd, void *buffer, size_t total_bytes)
{
    size_t bytes_read = 0;
    char *buf = buffer;

    while (bytes_read < total_bytes) {

        ssize_t result = read(fd,
                              buf + bytes_read,
                              total_bytes - bytes_read);

        if (result < 0) {
	    if (errno == EINTR)
            	continue;        // retry read
            perror("read");
            return -1;
        }

        if (result == 0) {
            /* pipe closed */
            return 1;
        }

        bytes_read += result;
    }

    return 0;
}


/*
   Send a job message to a worker.
*/
int send_job(int fd, const job_msg_t *job)
{
    int status = write_full(fd, job, sizeof(job_msg_t));

    if (status < 0) {
        fprintf(stderr, "Failed to send job\n");
        return -1;
    }

    return 0;
}


/*
   Receive a job message from parent.
*/
int receive_job(int fd, job_msg_t *job)
{
    int status = read_full(fd, job, sizeof(job_msg_t));

    if (status == 1) {
        /* pipe closed -> parent shutdown */
        return 1;
    }

    if (status < 0) {
        fprintf(stderr, "Failed to receive job\n");
        return -1;
    }

    return 0;
}


/*
   Send simulation result to parent.
*/
int send_result(int fd, const result_msg_t *result)
{
    int status = write_full(fd, result, sizeof(result_msg_t));

    if (status < 0) {
        fprintf(stderr, "Failed to send result\n");
        return -1;
    }

    return 0;
}


/*
   Receive result from worker.
*/
int receive_result(int fd, result_msg_t *result)
{
    int status = read_full(fd, result, sizeof(result_msg_t));

    if (status == 1) {
        /* worker pipe closed */
        return 1;
    }

    if (status < 0) {
        fprintf(stderr, "Failed to receive result\n");
        return -1;
    }

    return 0;
}
