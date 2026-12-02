#include <stdlib.h>
#include "lists.h"

/**
 * free_list - free the elements of a list_t list
 * @head: pointer to first node of the linked list
 */
void free_list(list_t *head)
{
	list_t *node, *next;

	node = head;
	while (node)
	{
		next = node->next;
		free(node->str);
		free(node);
		node = next;
	}
}
