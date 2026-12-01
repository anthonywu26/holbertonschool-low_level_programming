#include <stdio.h>
#include "lists.h"

/**
 * print_list - prints all the elements of a list_t list
 * @h: pointer to first node of the linked list
 * Return: count of the number of nodes in h
 */
size_t print_list(const list_t *h)
{
	size_t i;

	i = 0;
	while (h)
	{
		printf(
			"[%d] %.*s\n",
			h->len,
			(h->str) ? h->len : 5,
			(h->str) ? h->str : "(nil)"
		);

		h = h->next;
		i++;
	}

	return (i);
}
