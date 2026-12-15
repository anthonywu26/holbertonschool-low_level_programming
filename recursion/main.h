#ifndef __RECURSION_H_

#define __RECURSION_H_

#include <stdint.h>

void _putchar(char c);
void _puts_recursion(char *s);
void _print_rev_recursion(char *s);
int _strlen_recursion(char *s);
int factorial(int n);
int _pow_recursion(int x, int y);
int _sqrt_recursion(int n);
unsigned int largest_sqr_below(unsigned int n);
int is_prime_number(int n);
int miller_rabin(int a, int exponent, int p, int64_t *cum_pow);
int _modulo_pow_recursion(int x, int y, int z);

#endif /* __RECURSION_H_ */
