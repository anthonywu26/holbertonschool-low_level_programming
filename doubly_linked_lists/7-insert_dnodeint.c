#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - inserts a new node at a given position
 * @h: pointer to the head of the linked list
 * @idx: index where node is to be added
 * @n: value to be inserted
 * Return: pointer to node that is inserted, NULL if index is invalid
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	unsigned int i;
	dlistint_t *node, *prev, *new_node;

	i = 0;
	node = *h;
	prev = NULL;
	while (i < idx && node)
	{
		prev = node;
		node = node->next;
		i++;
	}
	if (i != idx)
	{
		return (NULL);
	}
	new_node = malloc(sizeof(*new_node));
	if (!new_node)
	{
		return (NULL);
	}
	new_node->n = n;
	if (prev)
	{
		prev->next = new_node;
		new_node->prev = prev;
	}
	else
	{
		*h = new_node;
		new_node->prev = NULL;
	}
	new_node->next = node;
	if (node)
	{
		node->prev = new_node;
	}
	return (new_node);
}
