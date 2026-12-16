#include <unistd.h>
#include <fcntl.h>
#include "main.h"

#define FIO_READ_BUFFER_SIZE 4096

/**
 * read_textfile - reads text file and prints to standard output
 * @filename: string containing name of the file
 * @size: number of letters to be read
 * Return: number of letters that was successfully read or 0 on error
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	size_t letters_printed, letters_read;
	char buffer[FIO_READ_BUFFER_SIZE];

	if (!filename || letters == 0)
		return (0);

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (0);

	letters_printed = 0;
	while (letters_printed < letters)
	{
		letters_read = read(fd, buffer, sizeof(buffer));
		if (letters_read <= 0)
		{
			close(fd);
			return (0);
		}
		if (write_all(buffer, letters_read) != letters_read)
		{
			close(fd);
			return (0);
		}
		letters_printed += letters_read;
	}

	return (letters_printed);
}

/**
 * write_all - writes all contents in a buffer
 * @buffer: pointer to the start of the buffer to be written
 * @length: number of bytes in the buffer to be written
 * Return: number of letters that was successfully written
 */
size_t write_all(const char *buffer, size_t length)
{
	size_t total_bytes_printed, bytes_printed;

	if (!buffer)
		return (0);

	total_bytes_printed = 0;
	while (total_bytes_printed < length)
	{
		bytes_printed = write(
			STDOUT_FILENO,
			buffer + total_bytes_printed,
			length - total_bytes_printed
		);
		if (bytes_printed <= 0)
			return (total_bytes_printed);
	}

	return (length);
}
