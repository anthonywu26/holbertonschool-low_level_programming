#ifndef __FILEIO_H_

#define __FILEIO_H_

#include <sys/types.h>

ssize_t read_textfile(const char *filename, size_t letters);
size_t write_all(const char *buffer, size_t length);

#endif
