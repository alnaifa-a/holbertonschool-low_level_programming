# Memory Maps (DRAFT - AI generated, must be reviewed)

AI assistant used: Claude. Addresses are from one run on x86_64 (WSL) and change between runs.

## 1. stack_example.c

No heap allocation by this program's code.
Each recursion level has its own `walk_stack` frame (`depth`, `max_depth`, `marker`).
Each `dump_frame` call has a separate, short-lived frame
(`label`, `depth`, `local_int`, `local_buf[16]`, `p_local`).

| depth | &marker (value) | &local_int (value) | local_buf (content) |
|---|---|---|---|
| 0 | 0x7ffd704eaba4 (0) | 0x7ffd704eab54 (100) | 0x7ffd704eab60 ("A") |
| 1 | 0x7ffd704eab74 (10) | 0x7ffd704eab24 (101) | 0x7ffd704eab30 ("B") |
| 2 | 0x7ffd704eab44 (20) | 0x7ffd704eaaf4 (102) | 0x7ffd704eab00 ("C") |
| 3 | 0x7ffd704eab14 (30) | 0x7ffd704eaac4 (103) | 0x7ffd704eaad0 ("D") |

Each level is 0x30 (48) bytes lower than the previous one.

Deepest point, inside dump_frame("enter", 3):

    higher addresses
    main
    walk_stack depth=0  marker=0
    walk_stack depth=1  marker=10
    walk_stack depth=2  marker=20
    walk_stack depth=3  marker=30
    dump_frame          local_int=103, local_buf="D", p_local -> local_int
    lower addresses

Lifetimes:
- `marker` lives until its `walk_stack` call returns, including during deeper calls.
- `local_int`, `local_buf`, `p_local` live only during one `dump_frame` call.
- "enter" and "exit" print the same addresses, but they are different objects.
- Stack space is reused by later calls.
- Only `local_buf[0]` and `local_buf[1]` are initialized.
- `p_local` is an alias of `local_int` and owns nothing.
- Variable layout inside a frame is chosen by the compiler.

## 2. aliasing_example.c

`make` fails with `-Werror=use-after-free` (lines 40, 42, 44, 45). The source was
not changed; it was built without `-Werror`.

| Step | Stack | Heap (5 ints, 20 bytes here) |
|---|---|---|
| main starts | a=NULL, b=NULL, n=5 | none |
| in make_numbers after loop | arr -> block, a=NULL | alive {0,11,22,33,44} |
| after return | a -> block, arr is gone | alive, owned by main |
| b = a | a and b -> block | alive, one block |
| free(a), line 38 | a and b dangling | lifetime ended |
| read b[2], line 42 | b dangling | invalid read |
| write b[3], line 44 | b dangling | invalid write |
| read b[3], line 45 | b dangling | invalid read |

Ownership:
- `make_numbers` allocates and transfers ownership to the caller.
- `b = a` copies the address, not the data.
- Exactly one `free` is needed; `free(b)` as well would be a double free.
- `free` does not set pointers to NULL. Their values become indeterminate.
- Use-after-free is undefined behavior, even if the output looks normal.
- No leak: the block is freed once.

## 3. AI critique (fill in after review)

- What the AI said:
- Why it was wrong, incomplete or misleading:
- How I checked it:
- Corrected explanation:
