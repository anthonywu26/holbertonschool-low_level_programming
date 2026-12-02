#include <stdlib.h>
#include <string.h>
#include "lists.h"

/**
 * add_node - insert node as head of linked list
 * @head: pointer to first node of list
 * @str: pointer to string to be added as data in new node
 * Return: pointer to newly added head
 */
list_t *add_node(list_t **head, const char *str)
{
	list_t *new_node;

	new_node = malloc(sizeof(*new_node));
	if (!new_node)
		return (NULL);

	new_node->len = 0;
	while (str[new_node->len] != '\0')
		new_node->len++;

	new_node->str = strdup(str);
	new_node->next = *head;

	*head = new_node;
	return (new_node);
}
