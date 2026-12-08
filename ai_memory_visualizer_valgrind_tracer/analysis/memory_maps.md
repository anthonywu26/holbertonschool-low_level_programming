
# AI memory visualizer report

## Aliasing Example

The memory objects declared in this program are:
| Name | Type | Size (in bytes) | Scope | Storage Location |
| - | - | - | - | - |
| a | int pointer | 8 | main | stack |
| b | int pointer | 8 | main | stack |
| n | int | 4 | main | stack |
| n | int | 4 | make_numbers | stack |
| i | int | 4 | make_numbers | stack |
| arr | int pointer | 8 | make_numbers | stack |
| - | - | 20 | - | heap |

The table above shows the state when each memory object is first declared. We give a timeline of points where the state of memory objects change:
1. `main` stack frame is put onto the stack. It contains space for various data including the return address and space for local variables `a`, `b` and `n`, without initial values.
2. `a`, `b`, `n` are initialised to `NULL`, `NULL` and `5`.
3. `main` invokes `make_numbers`. `make_numbers` stack frame is put onto the stack. It contains space for various data including the return address and space for local variables `n`, `i` and `arr`, without initial values.
4. `n` is initialised to the argument passed to the function call, which is main's `n` equal to `5`.
5. `i`, `arr` are initialised to `0` and `NULL`.
6. Malloc is called. A region of `20` bytes with no declared type is allocated somewhere on the heap. Malloc returns the address of the first byte of the region. This address is cast to an `int pointer` and the value of `arr` is initialised to be this address.

    *Assume that malloc does not error. Then:*
7. The loop initialises the region in the heap with integer values:
    `[0, 11, 22, 33, 44]` (each 4 bytes). This sets the "effective" type of the region to `int array`. At this stage, we have:
    | Name | Type | Size (in bytes) | Scope | Storage Location | Value |
    | - | - | - | - | - | - |
    | a | int pointer | 8 | main | stack | NULL |
    | b | int pointer | 8 | main | stack | NULL |
    | n | int | 4 | main | stack | 5 |
    | n | int | 4 | make_numbers | stack | 5 |
    | i | int | 4 | make_numbers | stack | 5 |
    | arr | int pointer | 8 | make_numbers | stack | 0xaddr_of_malloced_block |
    | - | int array | 20 | - | heap | [0, 11, 22, 33, 44] |

8. `make_numbers` completes. The return value `arr` is passed back to `main`. The stack frame is removed and local variables `n`, `i`, `arr` are freed automatically. The return address is used to return the execution to the line where `make_numbers` was called in `main`.

Execution resumes in the `main` function:

9. Value of `a` is set to the return value `arr`, which is the address of the malloced block.
10. Value of `a` is copied into the value of `b`. Both `a` and `b` point to the same thing.
11. `printf` accesses `a`, `b` and parts of the malloced block. This accesses match the effective types of the data stored there.
12. The malloced block is freed. Both `a` and `b` are dangling (point to freed block). At this stage, we have:
    | Name | Type | Size (in bytes) | Scope | Storage Location | Value |
    | - | - | - | - | - | - |
    | a | int pointer | 8 | main | stack | indeterminate_value |
    | b | int pointer | 8 | main | stack | indeterminate_value |
    | n | int | 4 | main | stack | 5 |
13. 3 calls to `printf` and assignment. The first contains reads of an indeterminate value, which is undefined behaviour. All `printf` calls and the assignment contain dereferences of an invalid pointer (use-after-free), which is also undefined.

    *Assuming that undefined behaviour does not prevent `main` from completing:*
14. `main` completes. The return value `0` is passed back to the program loader. The stack frame is removed and local variables `a`, `b`, `n` are freed automatically. The return address is used to return the execution to the line where `main` was called.

A limitation of the AI output (see [appendix](#appendix)) is that it does not mention the type information of the memory objects and how operations change the effective type of heap memory. It also does not clearly distinguish between declaration and initialisation.

In the interest of time, we summarise the timeline of the other functions to only contain essential details:

## Crash Example:

1. `main` stack frame is put onto the stack and local variables `nums` and `n` are declared with type `int pointer` and `int`, and initialised to `NULL` and `0`.
2. `main` invokes `allocate_numbers` whose stack frame is put onto the stack. Local variables `n`, `arr` and `i` are declared with type `int`, `int pointer` and `int`. `n` is initialised to the passed argument which is main's `n` equal to `5`. `arr` and `i` are initialised to `NULL` and `0`.
3. Malloc is called to allocate a region of `0` bytes on the heap. Depending on implementation, malloc either returns `NULL` or a valid pointer to a zero byte block (for instance, the [man page](https://man7.org/linux/man-pages/man3/malloc.3.html) states "If size is 0, then malloc() returns a unique pointer value that can later be successfully passed to free()."). This address is cast to an `int pointer` and the value of `arr` is initialised to be `NULL` or this address.
4. If malloc returns `NULL` the function returns.
5. Otherwise, the loop tries to dereference `arr`, which is a pointer to a block of size `0`, which is undefined behaviour [see 7.24.3](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3220.pdf).
6. `allocate_numbers` completes. The return value `NULL` or `arr` is assigned to `nums` in `main`. The stack frame is removed and local variables `n`, `arr`, `i` are freed automatically.
7. `main` accesses `nums` for both reading and writing (either a null pointer dereference (in case of 4.) or a dereference of pointer to block of size `0` (in case of 5.)). Both are undefined behaviour.

## Heap Example:

1. Automatic and local variables are declared, initialised and freed identically to the above examples.
2. Heap allocations occur at:
    ```
        alice = person_new("Alice", 30);
        bob = person_new("Bob", 41);
    ```
    4 blocks are declared on the heap, pointed to by `alice`, `alice->name`, `bob` and `bob->name`, with no aliases.
3. `bob->name` and `bob` are correctly freed, with `bob->name` freed first as this requires dereferencing with `bob`.
4. `person_free_partial(alice);` frees `alice`, but not `alice->name` which is left unfreed. This is a memory leak.

## Stack Example:

1. Refer to above examples. This example involves recursively calling `walk_stack`to a depth of `3` and printing a message when entering and before exiting the function.
2. There does not appear to be any undefined behaviour.

# Appendix
I chose to use the Google search AI overview (which I think uses Gemini) for the AI component of this task. Below I list the AI outputs verbatim, which were modified by me to produce the report above:

Aliasing Example:
*"The key execution points where memory state changes are entering main and make_numbers, calling malloc, assigning b = a, calling free(a), and exiting both functions. During main entry, a stack frame is created with local variables a (NULL), b (NULL), and n (5). Calling make_numbers(5) pushes a new stack frame containing n (5), i (0), and arr (NULL), and malloc subsequently allocates a 20-byte heap block [0, 11, 22, 33, 44] pointed to by arr. When make_numbers returns, its stack frame is destroyed, a receives the heap block's address, and b = a creates an alias where both a and b point to the same active heap object.
Calling free(a) ends the heap object's lifetime and deallocates the 20-byte block, leaving both a and b holding its stale address as dangling pointers. Subsequent reads (b[2]) and writes (b[3] = 1234) access freed heap memory, triggering undefined behaviour and use-after-free errors. Finally, returning 0 pops main's stack frame, ending the lifetimes of a, b, and n as the program terminates."*

Crash Example:
*The key execution points where memory state changes are entering main and allocate_numbers, hitting the n <= 0 early return, exiting allocate_numbers, and crashing on nums[0] = 42. Upon entering main, a stack frame is created containing local variables nums (NULL) and n (0), with zero active heap allocations. Calling allocate_numbers(0) pushes a new stack frame with n (0), arr (NULL), and i (0). Because n <= 0 evaluates to true, malloc is never invoked, the heap remains completely empty, and allocate_numbers immediately returns NULL, destroying its stack frame and ending the lifetimes of n, arr, and i.
Back in main, nums is assigned NULL (no pointer aliases or valid heap objects exist), and executing nums[0] = 42 attempts to write to memory address 0x0, triggering a deterministic segmentation fault. Because the operating system immediately terminates the process at this crash point, printf, free(nums), and return 0 are never reached, and main's stack frame (nums and n) is reclaimed upon abnormal termination.*

Heap Example:
*The key execution points where memory state changes are entering main and person_new twice, performing four heap allocations (Person structs and name buffers), freeing bob completely, calling person_free_partial(alice), and exiting main. Entering main creates a stack frame with alice (NULL) and bob (NULL), while calling person_new("Alice", 30) pushes a temporary frame (name, age, i, len, p) and allocates a Person struct plus a 6-byte "Alice" string on the heap before returning the struct address to alice. Calling person_new("Bob", 41) repeats this process, allocating a second Person struct and a 4-byte "Bob" buffer on the heap, leaving four active heap objects pointed to by alice, alice->name, bob, and bob->name (with no external aliases).
Executing free(bob->name) and free(bob) properly ends the lifetimes of both heap blocks associated with bob, leaving bob as a dangling pointer to deallocated memory. Calling person_free_partial(alice) pushes a stack frame with p aliasing alice and frees only the Person struct, ending its lifetime while leaking the 6-byte "Alice" heap buffer because its pointer (alice->name) is lost. Finally, returning 0 pops main's stack frame and terminates the program, leaving the leaked "Alice" string unreclaimed until OS cleanup.*

Stack Example:
*The key execution points where memory state changes are entering main, recursively entering walk_stack (depths 0 to 3), entering and exiting dump_frame eight times, and unwinding all stack frames back to main. Upon entering main, a base stack frame is created with zero heap allocations, followed by walk_stack(0, 3) pushing a frame with depth (0), max_depth (3), and marker (0). Each recursive call to walk_stack pushes a distinct stack frame at a lower memory address with its own independent depth (1, 2, 3) and marker (10, 20, 30) variables, while each call to dump_frame temporarily pushes and pops a frame containing local_int (100 + depth), local_buf ("A"–"D"), and p_local (aliasing &local_int within that frame).
Once the base case (depth == 3) is reached, dump_frame("exit", 3) executes and returns, popping its stack frame before walk_stack(3, 3) exits and destroys its own marker (30). This LIFO unwinding continues down through depths 2, 1, and 0, with each dump_frame("exit", depth) reusing recently popped stack addresses for its local variables until all walk_stack frames are destroyed. Finally, main returns 0, popping the last remaining stack frame and ending the program with zero heap activity throughout execution.*
