#include "lists.h"

/**
 * list_len - Returns the length of a linked list.
 * @h: Pointer to the first node.
 *
 * Return: Number of nodes.
 */
size_t list_len(const list_t *h)
{
	size_t length;

	length = 0;
	while (h != NULL)
	{
		length++;
		h = h->next;
	}
	return (length);
}
