
# Crash report for `crash_example.c`

## Valgrind Report:
Crash Example Valgrind Raw Output:
```
    crash_example: deterministic NULL dereference (segmentation fault)
    requesting n=0

    ==658== Invalid write of size 4
    ==658==    at 0x10928A: main (crash_example.c:32)
    ==658==  Address 0x0 is not stack'd, malloc'd or (recently) free'd

    Segmentation fault
```

The reported errors are:
| Error Name | Error Type | Code | Line Number | Memory Object | Cause |
|-|-|-|-|-|-|
| Invalid Write | null pointer dereference | `nums[0] = 42;` | 32 | heap memory block | malloced a block of size `0` bytes, then attempted access |

This lead to an immediate segmentation fault when accessing memory the program does not have permissions to access.

## Root Cause Analysis:
The bug originates from:
1. Malloc is called in `allocate_numbers` to allocate a region of `0` bytes on the heap. Depending on implementation, malloc either returns `NULL` or a valid pointer to a zero byte block (for instance, the [man page](https://man7.org/linux/man-pages/man3/malloc.3.html) states "If size is 0, then malloc() returns a unique pointer value that can later be successfully passed to free()."). This address is cast to an `int pointer` and the value of `arr` is initialised to be `NULL` or this address.
2. If malloc returns `NULL` the function returns.
3. Otherwise, the loop in `allocate_numbers` tries to dereference `arr`, which is a pointer to a block of size `0`, which is undefined behaviour [see 7.24.3](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3220.pdf).
4. `main` accesses `nums` for both reading and writing which is either a null pointer dereference (in case of 2.) or a dereference of pointer to block of size `0` (in case of 3.). Both are undefined behaviour.

## Recommended fixes:
1. `allocate_numbers` should check if size is `0` and respond accordingly (for instance, return with an error).
2. `main` should not call allocate_numbers with a size of `0`.
