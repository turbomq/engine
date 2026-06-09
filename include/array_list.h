#include "types.h"

typedef struct _turbo_array_list_t
{
} turbo_array_list_t;

/*
 * Creates an instance of an array list.
 */
turbo_array_list_t* turbo_array_list_create(release_func_t relase);

/*
 * Appends an item to the array list.
 */
int turbo_array_list_append(turbo_array_list_t* list, void* data);

/*
 * Gets an item from the array list.
 */
void* turbo_array_list_get(turbo_array_list_t* list, size_t index);

/*
 * Sets an item in specific place of the array list.
 */
int turbo_array_list_set(turbo_array_list_t* list, size_t index, void* data);

/*
 * Returns the size of array list.
 */
size_t turbo_array_list_size(turbo_array_list_t* list);

/*
 * Removes an item from the array list.
 */
int turbo_array_list_remove(turbo_array_list_t* list, size_t pos);

/*
 * Pops an item from the array list and returns it.
 */
void* turbo_array_list_pop(turbo_array_list_t* list, size_t pos);

/*
 * Removes all items from the array list.
 */
void turbo_array_list_clear(turbo_array_list_t* list);

/*
 * Destroys the given array list.
 */
void turbo_array_list_destroy(turbo_array_list_t** list);

