#include "lists.h"

/**
 * dlistint_len - finds length of list
 * @h: pointer to the head of a list
 * Return: number of elements in a list
 */
size_t dlistint_len(const dlistint_t *h)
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
