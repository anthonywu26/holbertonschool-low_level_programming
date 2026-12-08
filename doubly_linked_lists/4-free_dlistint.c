#include <stdlib.h>
#include "lists.h"

/**
 * free_dlistint - frees the list
 * @head: pointer to the head of a list
 */
void free_dlistint(dlistint_t *head)
{
	while (head)
	{
		free(head);
		head = head->next;
	}
}
