#include "lists.h"

/**
 * sum_dlistint - returns the sum of all data in dlistint_t linked list
 * @head: pointer to head of the list
 * Return: integer sum of nodes in the list
 */
int sum_dlistint(dlistint_t *head)
{
	int sum;

	sum = 0;

	while (head)
	{
		sum += head->n;
		head = head->next;
	}

	return (sum);
}
