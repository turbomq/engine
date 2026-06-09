#pragma once

#include <stdlib.h>
#include <stdint.h>
#include <time.h>

typedef struct
{
    time_t creation_date;
    uint64_t address;
    int32_t size;
    void* content;
} turbo_message_t;

/*
 * Creates a new message using the given stream as content.
 */
turbo_message_t* turbo_message_create_ex(uint64_t address, void* data, size_t size);

/*
 * Creates a new message using the given string as content.
 */
turbo_message_t* turbo_message_create(const char* content);

/*
 * Destroys the given message.
 */
void turbo_message_destroy(turbo_message_t** message);
