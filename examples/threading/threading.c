#include "threading.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <errno.h>

// Optional: use these functions to add debug or error prints to your application
#define DEBUG_LOG(msg,...)
//#define DEBUG_LOG(msg,...) printf("threading: " msg "\n" , ##__VA_ARGS__)
#define ERROR_LOG(msg,...) printf("threading ERROR: " msg "\n" , ##__VA_ARGS__)

// Thread function that obtains and releases the mutex after specified waits
// Void pointer to thread_data structure as argument
void* threadfunc(void* thread_param)
{
    // Cast the void pointer to thread_data structure
    struct thread_data* thread_func_args = (struct thread_data *)thread_param;

    thread_func_args->thread_complete_success = false;

    // Wait for the specified time before attempting to obtain the mutex
    // If the wait_to_obtain_ms is greater than 0, sleep for that duration before attempting to obtain the mutex
    if (thread_func_args->wait_to_obtain_ms > 0 && usleep((useconds_t)thread_func_args->wait_to_obtain_ms * 1000) != 0) {
        ERROR_LOG("could not complete initial wait");
        return thread_param;
    }

    // Attempt to obtain the mutex
    if (pthread_mutex_lock(thread_func_args->mutex) != 0) {
        ERROR_LOG("could not obtain mutex");
        return thread_param;
    }
    
    // Wait for the specified time before releasing the mutex
    if (thread_func_args->wait_to_release_ms > 0 &&
        usleep((useconds_t)thread_func_args->wait_to_release_ms * 1000) != 0) {
        pthread_mutex_unlock(thread_func_args->mutex);
        ERROR_LOG("could not complete wait after obtaining mutex");
        return thread_param;
    }

    // Release the mutex after the specified wait
    if (pthread_mutex_unlock(thread_func_args->mutex) != 0) {
        ERROR_LOG("could not release mutex");
        return thread_param;
    }

    thread_func_args->thread_complete_success = true;
    return thread_param;
}


bool start_thread_obtaining_mutex(pthread_t *thread, pthread_mutex_t *mutex,int wait_to_obtain_ms, int wait_to_release_ms)
{
    if (thread == NULL || mutex == NULL) {
        return false;
    }

    // Allocate memory for the thread_data structure
    struct thread_data *thread_data = malloc(sizeof(*thread_data));
    if (thread_data == NULL) {
        ERROR_LOG("could not allocate thread data");
        return false;
    }

    // Initialize the thread_data structure with the provided parameters
    thread_data->mutex = mutex;
    thread_data->wait_to_obtain_ms = wait_to_obtain_ms;
    thread_data->wait_to_release_ms = wait_to_release_ms;
    thread_data->thread_complete_success = false;

    // Create the thread with the initialized thread_data structure
    if (pthread_create(thread, NULL, threadfunc, thread_data) != 0) {
        ERROR_LOG("could not create thread");
        free(thread_data);
        return false;
    }

    return true;
}

