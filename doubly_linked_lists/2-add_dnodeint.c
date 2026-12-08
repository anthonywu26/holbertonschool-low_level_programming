#include <stdlib.h>
#include "lists.h"

/**
 * add_dnodeint - adds a node to the start of the list
 * @head: pointer to head of list
 * @n: value in new node
 * Return: the address of the new element, or NULL if it failed
 */
dlistint_t *add_dnodeint(dlistint_t **head, const int n)
{
	dlistint_t *newnode;

	newnode = malloc(sizeof(*newnode));
	if (!newnode)
		return (NULL);

	newnode->n = n;
	newnode->prev = NULL;
	newnode->next = *head;
	if (*head)
	{
		(*head)->prev = newnode;
	}
	*head = newnode;

	return (newnode);
}
