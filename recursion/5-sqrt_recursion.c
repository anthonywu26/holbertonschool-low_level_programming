#include "main.h"

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: the number to be square rooted
 * Return: the result of the square root operation
 */
int _sqrt_recursion(int n)
{
	int candidate;

	if (n < 0)
		return (-1);

	candidate = (int) largest_sqr_below((unsigned int) n);
	if (candidate * candidate == n)
	{
		return (candidate);
	}

	return (-1);
}

/**
 * largest_sqr_below - returns largest number with square <n
 * @n: the target number
 * Return: the largest natural number whose square is <n
 */
unsigned int largest_sqr_below(unsigned int n)
{
	unsigned int candidate1, candidate2;

	if (n == 0)
		return (0);

	candidate1 = largest_sqr_below(n >> 2) << 1;
	candidate2 = candidate1 + 1;

	return ((candidate2 * candidate2 <= n) ? candidate2 : candidate1);
}
