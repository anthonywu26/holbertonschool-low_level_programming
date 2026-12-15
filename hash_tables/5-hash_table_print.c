#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_print - print the key/value array order
 * @ht: pointer to the hash table
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int index;
	hash_node_t *node;
	int element_exists = 0;

	if (!ht)
	{
		return;
	}

	printf("{");

	for (index = 0; index < ht->size; index++)
	{
		node = ht->array[index];
		while (node)
		{
			if (element_exists)
				printf(", ");
			else
				element_exists = 1;

			printf("\'%s\': \'%s\'", node->key, node->value);
			node = node->next;
		}
	}

	printf("}\n");
}
