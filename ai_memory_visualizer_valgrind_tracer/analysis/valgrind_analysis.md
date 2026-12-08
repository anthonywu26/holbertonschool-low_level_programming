
# Valgrind report

## Aliasing Example

The reported errors are:
| Error Name | Error Type | Code | Line Number | Memory Object | Cause |
|-|-|-|-|-|-|
| Invalid Read | use-after-free | ` printf("  reading b[2]=%d\n", b[2]);` | 42 | heap memory block | heap memory freed through `a` and then accessed again through `b` |
| Invalid Write | use-after-free | `b[3] = 1234;` | 44 | heap memory block | same as above |
| Invalid Read | use-after-free | `printf("  wrote b[3]=%d\n", b[3]);` | 45 | heap memory block | same as above |

*Raw output found in [appendix](#appendix)*.

## Crash Example

The reported errors are:
| Error Name | Error Type | Code | Line Number | Memory Object | Cause |
|-|-|-|-|-|-|
| Invalid Write | null pointer dereference | `nums[0] = 42;` | 32 | heap memory block | malloced a block of size `0` bytes, then attempted access |

This lead to an immediate segmentation fault when accessing memory the program does not have permissions to access.

*Raw output found in [appendix](#appendix)*.

## Heap Example

The reported errors are:
| Error Name | Error Type | Code | Line Number | Memory Object | Cause |
|-|-|-|-|-|-|
| Definitely Lost Leak | Memory Leak | - | - | heap memory block | malloced a block of size `6` bytes, for `bob->name`, but never freed |

*Raw output found in [appendix](#appendix)*.

## Stack Example
- No errors or leaks.

# Appendix

Aliasing Example Raw Output:
```
    a=0x4a8c480 b=0x4a8c480 a[2]=22 b[2]=22
    after free(a): b=0x4a8c480 (dangling)

    ==648== Invalid read of size 4
    ==648==    at 0x1092F5: main (aliasing_example.c:42)
    ==648==  Address 0x4a8c488 is 8 bytes inside a block of size 20 free'd
    ==648==    at 0x484B27F: free (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
    ==648==    by 0x1092D1: main (aliasing_example.c:38)
    ==648==  Block was alloc'd at
    ==648==    at 0x4848899: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
    ==648==    by 0x1091E4: make_numbers (aliasing_example.c:12)
    ==648==    by 0x109272: main (aliasing_example.c:30)

    reading b[2]=22

    ==648== Invalid write of size 4
    ==648==    at 0x109315: main (aliasing_example.c:44)
    ==648==  Address 0x4a8c48c is 12 bytes inside a block of size 20 free'd
    ==648==    at 0x484B27F: free (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
    ==648==    by 0x1092D1: main (aliasing_example.c:38)
    ==648==  Block was alloc'd at
    ==648==    at 0x4848899: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
    ==648==    by 0x1091E4: make_numbers (aliasing_example.c:12)
    ==648==    by 0x109272: main (aliasing_example.c:30)

    ==648== Invalid read of size 4
    ==648==    at 0x109323: main (aliasing_example.c:45)
    ==648==  Address 0x4a8c48c is 12 bytes inside a block of size 20 free'd
    ==648==    at 0x484B27F: free (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
    ==648==    by 0x1092D1: main (aliasing_example.c:38)
    ==648==  Block was alloc'd at
    ==648==    at 0x4848899: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
    ==648==    by 0x1091E4: make_numbers (aliasing_example.c:12)
    ==648==    by 0x109272: main (aliasing_example.c:30)

    wrote b[3]=1234

    ==648== HEAP SUMMARY:
    ==648==     in use at exit: 0 bytes in 0 blocks
    ==648==   total heap usage: 2 allocs, 2 frees, 1,044 bytes allocated
    ==648== 
    ==648== All heap blocks were freed -- no leaks are possible
```

Crash Example Raw Output:
```
    crash_example: deterministic NULL dereference (segmentation fault)
    requesting n=0

    ==658== Invalid write of size 4
    ==658==    at 0x10928A: main (crash_example.c:32)
    ==658==  Address 0x0 is not stack'd, malloc'd or (recently) free'd

    ==658== Process terminating with default action of signal 11 (SIGSEGV): dumping core
    ==658==  Access not within mapped region at address 0x0
    ==658==    at 0x10928A: main (crash_example.c:32)
    ==658==  If you believe this happened as a result of a stack
    ==658==  overflow in your program's main thread (unlikely but
    ==658==  possible), you can try to increase the size of the
    ==658==  main thread stack using the --main-stacksize= flag.
    ==658==  The main thread stack size used in this run was 8388608.

    ==658== HEAP SUMMARY:
    ==658==     in use at exit: 1,024 bytes in 1 blocks
    ==658==   total heap usage: 1 allocs, 0 frees, 1,024 bytes allocated
    ==658== 
    ==658== LEAK SUMMARY:
    ==658==    definitely lost: 0 bytes in 0 blocks
    ==658==    indirectly lost: 0 bytes in 0 blocks
    ==658==      possibly lost: 0 bytes in 0 blocks
    ==658==    still reachable: 1,024 bytes in 1 blocks
    ==658==         suppressed: 0 bytes in 0 blocks
    ==658== Rerun with --leak-check=full to see details of leaked memory

    Segmentation fault
```

Heap Example Raw Output:
```
    heap_example: allocations and a deliberate leak
    alice=0x4a8c480 name=0x4a8c4d0 age=30
    bob=0x4a8c520 name=0x4a8c570 age=41

    ==660== HEAP SUMMARY:
    ==660==     in use at exit: 6 bytes in 1 blocks
    ==660==   total heap usage: 5 allocs, 4 frees, 1,066 bytes allocated

    ==660== LEAK SUMMARY:
    ==660==    definitely lost: 6 bytes in 1 blocks
    ==660==    indirectly lost: 0 bytes in 0 blocks
    ==660==      possibly lost: 0 bytes in 0 blocks
    ==660==    still reachable: 0 bytes in 0 blocks
    ==660==         suppressed: 0 bytes in 0 blocks
    ==660== Rerun with --leak-check=full to see details of leaked memory
```
