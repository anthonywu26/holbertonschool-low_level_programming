#include <stddef.h>
#include <stdio.h>
#include "lists.h"

/**
 * print_dlistint - prints a doubly linked list
 * @h: pointer to the head of a list
 * Return: number of elements in a lits
 */
size_t print_dlistint(const dlistint_t *h)
{
	size_t count;

	count = 0;

	while (h)
	{
		printf("%d\n", h->n);
		count++;
		h = h->next;
	}

	return (count);
}
