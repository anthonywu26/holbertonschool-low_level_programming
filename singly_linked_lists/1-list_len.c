#include <stddef.h>
#include "lists.h"

/**
 * list_len - find the length of a linked list
 * @h: pointer to the head node of a linked list
 * Return: the number of nodes in the list
 */
size_t list_len(const list_t *h)
{
	size_t count;

	count = 0;
	while (h)
	{
		count++;
		h = h->next;
	}

	return (count);
}
