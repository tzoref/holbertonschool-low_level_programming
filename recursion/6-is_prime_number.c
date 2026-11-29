#include "main.h"
/**
* search_divisors - Searches for divisors of n.
* @n: The number being tested.
* @i: The potential divisor.
*
* Return: 1 if prime, otherwise 0.
*/
int search_divisors(int n, int i)
{
	if (i > n / 2)
		return (1);
	if (n % i == 0)
		return (0);
	return (search_divisors(n, i + 1));
}
/**
* is_prime_number - Evaluates whether an input integer is prime.
* @n: The number being  evaluated.
*
* Return: Returns 1 if input integer is prime,
* otherwise 0.
*/
int is_prime_number(int n)
{
	if (n < 2)
		return (0);

	return (search_divisors(n, 2));
}
