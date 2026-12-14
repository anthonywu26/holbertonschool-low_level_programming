#include "lists.h"

/**
 * get_dnodeint_at_index - returns the nth node of a dlistint_t linked list
 * @head: pointer to head of a linked list
 * @index: index of the node to find
 * Return: pointer to the found node, NULL if doesn't exist
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int i;

	i = 0;
	while (i < index && head)
	{
		head = head->next;
		i++;
	}

	return (head);
}
