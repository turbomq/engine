#pragma once

#include "types.h"

typedef struct 
{
} turbo_fifo_t;

/*
 * Creates a instance of a fifo.
 */
turbo_fifo_t* turbo_fifo_create(release_func_t release_func);

/*
 * Destroys the given fifo.
 */
void turbo_fifo_destroy(turbo_fifo_t** fifo);

/*
 * Pushs the given data into fifo.
 */
int turbo_fifo_push(turbo_fifo_t* fifo, void* data);

/*
 * Pops one element from fifo. If the timeout exceeded, it would return NULL. 
 * Zero for timeout means wait forever.
 */
void* turbo_fifo_pop(turbo_fifo_t* fifo, int timeout);
