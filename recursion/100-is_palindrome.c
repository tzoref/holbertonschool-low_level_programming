#include "main.h"
/**
 * palindrome_length - Returns the length of a string.
 * @s: The string being measured.
 *
 * Return: The length of the string.
 */
int palindrome_length(char *s)
{
	if (*s == '\0')
		return (0);

	return (1 + palindrome_length(s + 1));
}

/**
 * check_palindrome - Compares characters from opposite ends.
 * @s: The string being checked.
 * @left: The left index.
 * @right: The right index.
 *
 * Return: 1 if palindrome, otherwise 0.
 */
int check_palindrome(char *s, int left, int right)
{
	if (left >= right)
		return (1);
	if (s[left] != s[right])
		return (0);
	return (check_palindrome(s, left + 1, right - 1));
}
/**
 * is_palindrome - Checks whether a string is a palindrome.
 * @s: The string being checked.
 *
 * Return: 1 if palindrome, otherwise 0.
 */
int is_palindrome(char *s)
{
return (check_palindrome(s, 0, palindrome_length(s) - 1));
}
