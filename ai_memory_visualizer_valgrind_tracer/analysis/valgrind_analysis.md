# Valgrind Analysis – Task 1

The two programs demonstrate distinct forms of memory misuse: a memory leak in `heap_example.c` and use-after-free in `aliasing_example.c`. Both were analysed using Valgrind 3.26.0 with `--leak-check=full`.

## 1. Heap Example – Memory Leak

**Valgrind findings:** 5 allocations, 4 frees and 1,066 bytes allocated in total, with 6 bytes definitely lost in one block.

The allocation stack trace identifies `person_new()` at line 21, called from `main()` at line 51. The leaked allocation contains `"Alice"` (five characters plus the null terminator).

Both allocations associated with `"Bob"` are correctly freed on lines 66–67. However, `person_free_partial(alice)` frees only the structure associated with `"Alice"` (line 41). This removes access to its separately allocated name buffer, which remains allocated but unreachable.

**Classification:** Memory leak due to lost ownership.

## 2. Aliasing Example – Use-after-free

**Valgrind findings:** 2 allocations, 2 frees, no memory leaks and three invalid memory accesses.

As demonstrated in the Task 0 memory maps, line 34 (`b = a`) establishes two pointers to the same 20-byte heap allocation. Line 38 (`free(a)`) ends the allocation's lifetime, making both pointers dangling.

| Line | Valgrind diagnostic | Cause |
|---:|---|---|
| 42 | Invalid read (4 bytes) | Reading `b[2]` at offset 8 after deallocation |
| 44 | Invalid write (4 bytes) | Writing to `b[3]` at offset 12 after deallocation |
| 45 | Invalid read (4 bytes) | Reading `b[3]` at offset 12 after deallocation |

**Classification:** Use-after-free.

Although both pointers become dangling, only `b` is subsequently used.

In my normal execution, reading `b[2]` produced -1055811372; under Valgrind, it produced 22. Both accesses constitute undefined behaviour.

Valgrind reported neither uninitialised memory use nor double-free in either program.

## 3. Allocation Counts

In the observed execution paths, the heap example performs four explicit allocations and three frees; the aliasing example performs one of each. Valgrind reports one additional allocation and free in each program.

Both Claude and ChatGPT suggested standard-output buffering associated with `printf()` as an explanation for the additional 1,024 bytes. A similar discrepancy arose during a collaborative Valgrind exercise in the Week 7 Holberton malloc/free project.

## 4. Critical AI Evaluation

Claude initially received only the Valgrind output, followed by the source code. Its interpretation was largely accurate.

However, even after examining the source code, Claude overlooked the use of the dangling pointer on line 40.

GCC issued four use-after-free warnings (lines 40, 42, 44 and 45), whereas Valgrind reported three invalid memory accesses. When provided with the GCC diagnostics, Claude correctly explained that line 40 uses the dangling pointer without dereferencing the freed allocation.

Evaluating a dangling pointer itself constitutes undefined behaviour (CERT C MEM30-C). This demonstrates the importance of examining source code and compiler diagnostics alongside Valgrind output.

## 5. AI Usage and References

- ChatGPT (GPT-6.2): Code walkthrough, diagnostic interpretation, analytical and editorial support.
- Duck.ai (GPT-6 Luna and Claude Haiku 5.5): Independent diagnostic interpretation.

AI explanations were checked against source code, runtime evidence and Task 0 memory maps.

References:
- [Valgrind User Manual – Memcheck](https://valgrind.org/docs/manual/mc-manual.html)
- [CERT C – MEM30-C: Do not access freed memory](https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/memory-management-mem/mem30-c/)
