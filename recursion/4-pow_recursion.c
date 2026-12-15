#include "main.h"

/**
 * _pow_recursion - returns the value of x raised to the power of y
 * @x: the base of the exponentiation
 * @y: the exponent of the exponentiation
 * Return: the result of the exponentiation
 */
int _pow_recursion(int x, int y)
{
	int partial_result;

	if (y < 0)
		return (-1);

	if (y == 0)
		return (1);

	if (y % 2 == 0) /* even */
	{
		partial_result = _pow_recursion(x, y / 2); /* get x^(y/2) */
		return (partial_result * partial_result);
	}
	else /* odd */
	{
		partial_result = _pow_recursion(x, y - 1);
		return (x * partial_result);
	}
}
