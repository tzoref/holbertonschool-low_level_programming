#include "lists.h"

/**
 * sum_dlistint - Sum all elements in a doubly linked list.
 * @head: The head of the list.
 *
 * Return: The sum, or 0 for empty list.
 */
int sum_dlistint(dlistint_t *head)
{
	int sum = 0;

	while (head != NULL)
	{
		sum += head->n;
		head = head->next;
	}
	return (sum);
}
