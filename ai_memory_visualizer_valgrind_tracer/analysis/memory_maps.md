# Task 0 — AI Memory Visualizer

## 1. stack_example.c

### Execution

Compiled and executed successfully using `make stack_example`
and `./stack_example`.

### Memory map: recursive stack frames

Active stack frames at maximum recursion depth, ordered from
newest to oldest, between calls to `dump_frame()`:

| Function | depth | max_depth | marker | Address of marker |
|---|---:|---:|---:|---|
| walk_stack | 3 | 3 | 30 | 0x7fffbd086ff4 |
| walk_stack | 2 | 3 | 20 | 0x7fffbd087024 |
| walk_stack | 1 | 3 | 10 | 0x7fffbd087054 |
| walk_stack | 0 | 3 | 0 | 0x7fffbd087084 |
| main | — | — | — | — |

Successive marker addresses decrease by 48 bytes, indicating
downward stack growth in this execution.

### Memory map: stack growth and unwinding

Active walk_stack frames at each stage, excluding temporary
calls to dump_frame():

| Phase | depth | Active marker values (newest to oldest) |
|---|---:|---|
| Entry | 0 | 0 |
| Entry | 1 | 10, 0 |
| Entry | 2 | 20, 10, 0 |
| Entry | 3 | 30, 20, 10, 0 |
| Exit | 3 | 30, 20, 10, 0 |
| Exit | 2 | 20, 10, 0 |
| Exit | 1 | 10, 0 |
| Exit | 0 | 0 |
| Return to main | — | None |

Observed sequence of marker values:

    Entry: 0, 10, 20, 30
    Exit:  30, 20, 10, 0

Each returning invocation releases its own stack frame.
The earlier frames retain their original marker values
and addresses until their respective calls return.

### Memory map: dump_frame()

Each invocation of `walk_stack()` calls `dump_frame()` twice:
once before evaluating the recursive condition and once after
any recursive call has returned.

| depth | local_int | Address of local_int | Address of local_buf | local_buf[0] |
|---:|---:|---|---|---|
| 0 | 100 | 0x7fffbd087034 | 0x7fffbd087040 | A |
| 1 | 101 | 0x7fffbd087004 | 0x7fffbd087010 | B |
| 2 | 102 | 0x7fffbd086fd4 | 0x7fffbd086fe0 | C |
| 3 | 103 | 0x7fffbd086fa4 | 0x7fffbd086fb0 | D |

### Findings

- At every depth, the observed value of `p_local` equals
  `&local_int`.
- The `dump_frame()` frames do not accumulate during recursion.
- Entry and exit calls to `dump_frame()` at the same depth reuse
  identical addresses for `local_int` and `local_buf`, despite
  having separate variable lifetimes.
- By contrast, `marker` remains the same live object throughout
  each invocation of `walk_stack()`.
- Local variables have automatic storage duration; string
  literals have static storage duration.
- No explicit heap allocation or invalid memory operations
  were identified.

## 2. aliasing_example.c

### Execution

The original `make aliasing_example` command failed because
`-Werror` treated four use-after-free warnings as errors.

Compilation succeeded after removing `-Werror`, without
modifying the source code:

    gcc -Wall -Wextra -pedantic -std=gnu89 -g -o aliasing_example aliasing_example.c
    ./aliasing_example

### Memory map: allocation and initialisation

After completion of the loop in `make_numbers(5)`:

    STACK                         HEAP

    main:
      n = 5
      a = NULL
      b = NULL

    make_numbers:
      n = 5
      i = 5
      arr ---------------------> [0, 11, 22, 33, 44]

The heap allocation survives the return of `make_numbers()`,
while its local variables and parameter reach the end of
their lifetimes.

### Memory map: aliasing (line 34)

    STACK (main)                  HEAP

    a = 0x5fbe6b018420 --+
                         +-----> [0, 11, 22, 33, 44]
    b = 0x5fbe6b018420 --+
    n = 5

Both pointers reference the same allocation. The observed
values of `a[2]` and `b[2]` are both 22.

### Memory map: deallocation (line 38)

    STACK (main)                  HEAP

    a (dangling) --------+
                         +--- X   Deallocated memory
    b (dangling) --------+
    n = 5

Both pointer variables remain alive after the allocated
array's lifetime ends. Neither is automatically set to NULL.

### Compiler diagnostics and runtime observations

| Line | Operation | Observed result |
|---:|---|---|
| 40 | Printing dangling pointer | 0x5fbe6b018420 |
| 42 | Reading b[2] | -1055811372 |
| 44 | Writing b[3] = 1234 | No immediate crash |
| 45 | Reading b[3] | 1234 |

### Findings

- There is one heap allocation with two pointer aliases and
  a single deallocation.
- Following deallocation, both pointer values become
  indeterminate, accounting for the compiler warning even
  when printing b on line 40.
- The post-deallocation operations exhibit undefined
  behaviour, despite the program completing without crashing.
- Heap deallocation is demonstrated; subsequent reuse of
  the freed allocation is not established.

## 3. Critical evaluation of AI-generated analysis

### Incorrect stack memory map

Duck.ai's initial analysis of `stack_example.c` contained
the following memory map structure (abbreviated):

    main
    W0: marker = 0
    W1: marker = 10
        D1: local_int = 101
    W2: marker = 20
        D2: local_int = 102

W represents `walk_stack()` and D represents `dump_frame()`.

The diagram misleadingly represents D1 and D2 as coexisting,
contradicting the accompanying textual explanation of
their lifetimes.

Corrected map during `dump_frame("enter", 2)`:

    main
    W0: marker = 0
    W1: marker = 10
    W2: marker = 20
    D2: local_int = 102

Lines 22–26 establish that `dump_frame()` returns before
the next recursive call to `walk_stack()`. Therefore,
D1 is no longer active when D2 is created.

### Aliasing analysis

Duck.ai's analysis was substantially consistent with the
source code and observed results. However, its
post-deallocation map depicted both pointers as containing
the original allocation address, despite correctly
identifying their values as indeterminate in the
accompanying explanation.

The revised map identifies both pointers as dangling,
without assigning them determinate values.

## 4. AI usage documentation

Date: 2 December 2026

| AI tool | Model | Contribution |
|---|---|---|
| ChatGPT | GPT-6.2 | Code walkthrough, memory mapping, interpretation of runtime output, and analytical and editorial support |
| Duck.ai | 6 Luna (displayed name) | Independent source-code analysis and memory maps |

AI-generated analyses were reviewed against the source code,
compiler diagnostics and observed execution.

