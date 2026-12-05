# Valgrind Analysis (DRAFT - AI generated, must be reviewed)

Valgrind 3.26.0, flags: --leak-check=full --show-leak-kinds=all --track-origins=yes
aliasing_example was built without -Werror (the source was not changed).

## 1. aliasing_example (3 errors, no leak)

Object: one 20-byte heap block (5 ints), allocated in make_numbers (line 12),
called from main (line 30), freed through `a` (line 38). `b` is an alias of `a`.

| # | Valgrind message | Line | Offset | Type | Explanation |
|---|---|---|---|---|---|
| 1 | Invalid read of size 4 | 42 | 8 (b[2]) | use-after-free | reads after the block's lifetime ended |
| 2 | Invalid write of size 4 | 44 | 12 (b[3]) | use-after-free | writes 1234 into a freed block |
| 3 | Invalid read of size 4 | 45 | 12 (b[3]) | use-after-free | reads the freed block again |

- The output showed 22 and 1234. This does not make the accesses valid; the
  behavior is undefined and can differ without Valgrind.
- Line 40 prints the value of `b` without dereferencing it, so Memcheck reports
  nothing, although GCC warns about it.
- HEAP SUMMARY: 2 allocs, 2 frees, 1,044 bytes: the 20-byte block plus a
  1024-byte buffer (consistent with stdout buffering).

## 2. heap_example (1 leak)

Allocations: alice struct (16), "Alice" (6), bob struct (16), "Bob" (4),
plus 1024 for stdout = 1,066 bytes, 5 allocs, 4 frees.

Valgrind: 6 bytes in 1 blocks are definitely lost
(malloc, person_new line 21, called from main line 51).

- Object: the string "Alice" (5 characters + '\0').
- Type: memory leak due to lost ownership.
- Cause: person_free_partial (line 41) frees only the struct. The call at line 69
  destroys access to alice->name, which was the only pointer to the string.
- Bob does not leak: bob->name is freed (line 66) before bob (line 67).
- The order matters: reading alice->name after free(alice) would be use-after-free.

Latent issue (not reported, path not executed): the error path (lines 56-59) also
uses person_free_partial, so it would leak the name of any person created.

## 3. Uninitialized memory

Memcheck reported no use of uninitialized values in either run.

## 4. AI critique (fill in after review)

- What the AI said:
- Why it was partially or fully incorrect:
- How I verified it:
- Corrected explanation:
