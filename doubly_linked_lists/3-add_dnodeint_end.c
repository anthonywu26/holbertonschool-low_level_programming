#include <stdlib.h>
#include "lists.h"

/**
 * add_dnodeint_end - adds a node to the end of the list
 * @head: pointer to head of list
 * @n: value in new node
 * Return: the address of the new element, or NULL if it failed
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *newnode;
	dlistint_t *tail;

	newnode = malloc(sizeof(*newnode));
	if (!newnode)
		return (NULL);

	newnode->n = n;
	if (*head)
	{
		tail = *head;
		while (tail->next)
			tail = tail->next;

		newnode->prev = tail;
		tail->next = newnode;
	}
	else
	{
		newnode->prev = NULL;
		*head = newnode;
	}

	return (newnode);
}
