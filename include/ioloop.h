#pragma once

#include "engine.h"
#include "message.h"
#include "in_stream.h"
#include "out_stream.h"

typedef struct 
{
} turbo_ioloop_t;

typedef struct
{
    uint64_t ip;
    int socketfd;
    turbo_in_stream_t* in_stream;
    turbo_out_stream_t* out_stream;
} turbo_remote_client_t;

typedef int (*on_new_connection_func_t)(turbo_ioloop_t*, turbo_remote_client_t*);
typedef int (*on_read_func_t)(turbo_ioloop_t*, turbo_remote_client_t*);
typedef int (*on_write_func_t)(turbo_ioloop_t*, turbo_remote_client_t*);

/*
 * Creates an instance of IO loop.
 */
turbo_ioloop_t* turbo_ioloop_create(turbo_engine_t* engine, 
                                    const char* protocol,
                                    const char* host, 
                                    int port, 
                                    int num_threads);

/*
 * Runs the given IO loop.
 */
int turbo_ioloop_run(turbo_ioloop_t*);

/*
 * Stops the given IO loop.
 */
int turbo_ioloop_stop(turbo_ioloop_t*);

/*
 * Destroys the given IO loop.
 */
int turbo_ioloop_destroy(turbo_ioloop_t**);
