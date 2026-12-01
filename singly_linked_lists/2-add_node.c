#include "lists.h"
#include <stdlib.h>
#include <string.h>
/**
 * add_node - Adds a new node at the beginning of a linked list.
 * @head: Pointer to a pointer to the first node.
 * @str: String to be duplicated.
 *
 * Return: Address of the new element, or NULL if failed.
 */
list_t *add_node(list_t **head, const char *str)
{
	list_t *new;
	unsigned int len;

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
	new->next = *head;
	*head = new;
	return (new);
}
