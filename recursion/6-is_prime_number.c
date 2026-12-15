#include <stdint.h>
#include "main.h"

/**
 * is_prime_number - returns 1 if input is prime, 0 otherwise
 * Description: Use Miller Rabin probabilistic method
 * with 3 choices of base a (2,7,61 is a known witness set for 32-bit integers)
 * @n: integer to check for primality
 * Return: 1 if prime, 0 if not
 */
int is_prime_number(int n)
{
	int a_values[] = { 2, 7, 61 };
	int64_t cum_pow;

	if (n <= 1 || !(n & 1))
		return (0);

	if (n <= 3)
		return (1);

	if (
		miller_rabin(a_values[0], n - 1, n, &cum_pow) || cum_pow != 1 ||
		miller_rabin(a_values[1], n - 1, n, &cum_pow) || cum_pow != 1 ||
		miller_rabin(a_values[2], n - 1, n, &cum_pow) || cum_pow != 1
	)
	{
		return (0);
	}

	return (1);
}

/**
 * miller_rabin - returns 1 if miller rabin fails, 0 otherwise
 * Description: fermat little theorem says a^(p-1) = 1 in F_p.
 * Sqr roots of 1 are 1, -1 in a field. If p>2 and p prime then p-1 is even,
 * p-1 = m*2^k. Check each exponent = m*2^i for i = 0, 1, ..., k.
 * a^exponent must form sequences either:
 * 1 1  1 1 1 1 1
 * x x -1 1 1 1 1
 * The above are possible, anything else fails the test.
 * @a: the value of the base to test against
 * @exponent: exponent to raise a to
 * @p: value we are checking for primality
 * @cum_pow: pointer to cumulative calculated power a^exponent
 * Return: 1 if p is not prime, 0 if not conclusive
 */
int miller_rabin(int a, int exponent, int p, int64_t *cum_pow)
{
	if (exponent & 1)
	{
		/* base case: this is the case exponent == m */
		*cum_pow = (int64_t) _modulo_pow_recursion(a, exponent, p); /* a^m */
		return (0);
	}

	if (miller_rabin(a, exponent >> 1, p, cum_pow))
		return (1);

	if (*cum_pow != 1)
	{
		if (*cum_pow != p - 1)
		{
			*cum_pow *= *cum_pow;
			*cum_pow %= p;
			if (*cum_pow == 1)
				return (1);
		}
		else
		{
			*cum_pow = 1;
		}
	}

	return (0);
}

/**
 * _modulo_pow_recursion - returns x^y (mod z)
 * @x: the base of the exponentiation
 * @y: the exponent of the exponentiation
 * @z: the modulus
 * Return: the result of the exponentiation
 */
int _modulo_pow_recursion(int x, int y, int z)
{
	int64_t partial_result;

	if (y == 0)
		return (1);

	if (y % 2 == 0) /* even */
	{
		partial_result = _modulo_pow_recursion(x, y / 2, z); /* get x^(y/2) */
		return ((int) (partial_result * partial_result % z));
	}
	else /* odd */
	{
		partial_result = _modulo_pow_recursion(x, y - 1, z);
		return ((int) ((int64_t) x * partial_result % z));
	}
}
