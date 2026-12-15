#include <stdlib.h>
#include "hash_tables.h"

/**
 * hash_table_create - creates a hash table
 * @size: the size of the hash table
 * Return: pointer to the newly created hash table
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *new_table;
	hash_node_t **new_arr;
    unsigned int i;

	new_table = malloc(sizeof(*new_table));
	new_arr = malloc(sizeof(*new_arr) * size);
	if (!new_table || !new_arr)
	{
		free(new_table);
		free(new_arr);
		return (NULL);
	}

    for (i = 0; i < (unsigned int) size; i++)
    {
        new_arr[i] = NULL;
    }

	new_table->array = new_arr;
	new_table->size = size;
	return (new_table);
}
