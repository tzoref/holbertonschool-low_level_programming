#include "lists.h"
#include <stdlib.h>
#include <string.h>
/**
 * add_node_end - Adds a new node at the end of a linked list.
 * @head: Pointer to a pointer to the first node.
 * @str: String to be duplicated.
 *
 * Return: Address of the new element, or NULL if fails.
 */
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *new;
	unsigned int len;
	list_t *current;

	len = 0;
	new = malloc(sizeof(list_t));
	if (new == NULL)
		return (NULL);
	new->str = strdup(str);
	if (new->str == NULL)
	{
		free(new);
		return (NULL);
	}
	while (str[len] != '\0')
		len++;
	new->len = len;
	new->next = NULL;
	if (*head == NULL)
	{
		*head = new;
		return (new);
	}
	current = *head;
	while (current->next != NULL)
		current = current->next;
	current->next = new;
	return (new);
}
