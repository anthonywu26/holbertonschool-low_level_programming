#include "hash_tables.h"

/**
 * key_index - find the index of a key
 * @key: string key/identifier of the key value pair
 * @size: size of the hash table array
 * Return: the index where the key value pair should be inserted
 */
unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	return (hash_djb2(key) % size);
}
