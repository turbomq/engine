#include "message.h"
#include "fifo.h"

#pragma once

typedef struct
{
} turbo_queue_t;

/*
 * Creates a instance of an engine.
 */
turbo_queue_t* turbo_queue_create(const char* name);

/*
 * Destroys the given queue.
 */
void turbo_queue_destroy(turbo_queue_t** queue);

/*
 * Pushs a new message using the topic.
 */
int turbo_queue_push(turbo_queue_t* queue, const char* topic, turbo_message_t* message);

/*
 * Pops a new message using the topic. If there is not a message it is going to wait.
 * However, if in the timeout duration there was noting to push it returns NULL.
 */
turbo_message_t* turbo_queue_pop(turbo_queue_t* queue, const char* topic, int timeout);

/*
 * Removes a topic and returns the fifo contains the messages related to topic.
 * It would return NULL if there was not such a topic.
 */
turbo_fifo_t* turbo_queue_remove_topic(turbo_queue_t* queue, const char* topic);
