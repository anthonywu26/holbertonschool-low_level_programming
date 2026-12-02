#include <stdlib.h>
#include <string.h>
#include "lists.h"

/**
 * add_node_end - insert node as tail of linked list
 * @head: pointer to first node of list
 * @str: pointer to string to be added as data in new node
 * Return: pointer to newly added tail
 */
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *new_node;
	list_t *current_tail;

	new_node = malloc(sizeof(*new_node));
	if (!new_node)
		return (NULL);

	new_node->len = 0;
	while (str[new_node->len] != '\0')
		new_node->len++;

	new_node->str = strdup(str);
	new_node->next = NULL;

	if (*head == NULL)
	{
		*head = new_node;
	}
	else
	{
		current_tail = *head;
		while (current_tail->next)
		{
			current_tail = current_tail->next;
		}
		current_tail->next = new_node;
	}
	return (new_node);
}
