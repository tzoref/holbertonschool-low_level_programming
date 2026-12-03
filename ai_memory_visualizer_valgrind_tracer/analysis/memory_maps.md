# Memory Maps – Task 0

The memory maps use values and addresses observed during my own program executions, without Valgrind.

## 1. Stack Example (`stack_example.c`)

**Purpose and observed behaviour:** The program demonstrates stack frames and variable lifetimes through recursion. It runs successfully, and no memory misuse was identified.

**Memory location:** Each invocation of `walk_stack()` (which calls itself recursively) creates its own stack frame containing the parameters `depth` and `max_depth` and the local variable `marker`. Each call to the helper function `dump_frame()` creates its own stack frame containing `local_int`, `p_local` and `local_buf`.

**Memory lifetime:** At maximum recursive depth, four `walk_stack()` frames exist simultaneously. Each retains its own parameters and local variable `marker` until it returns. By contrast, only one `dump_frame()` frame exists at a time. Its local variables reach the end of their lifetime when `dump_frame()` returns.

**Ownership and deallocation:** The program makes no explicit heap allocations. Stack storage is managed automatically through function calls and returns.

### Memory map during `dump_frame("enter", 3)` at maximum recursive depth

| Active frame | depth | marker | Address of marker |
|---|---:|---:|---|
| `dump_frame("enter", 3)` | 3 | — | — |
| `walk_stack(3, 3)` | 3 | 30 | `0x7fffbd086ff4` |
| `walk_stack(2, 3)` | 2 | 20 | `0x7fffbd087024` |
| `walk_stack(1, 3)` | 1 | 10 | `0x7fffbd087054` |
| `walk_stack(0, 3)` | 0 | 0 | `0x7fffbd087084` |
| `main()` | — | — | — |

The decreasing addresses during recursive descent demonstrate downward stack growth in my execution. The marker values appear in the order 0, 10, 20, 30 during descent and 30, 20, 10, 0 during unwinding.

Each `dump_frame()` creates its own `local_int` (100–103), `local_buf` ("A"–"D") and `p_local`, which holds the address of `local_int`.

Enter and exit dumps at each depth reuse addresses in my execution but contain distinct objects with separate lifetimes.

The string literals `"enter"` and `"exit"` have static storage duration and persist throughout program execution.

### AI critique

Claude incorrectly placed the return of `walk_stack(3, 3)` after its first marker print, before the subsequent exit dump and second marker print.

After correcting the sequence, Claude still listed the enter-dump locals as live during the first marker print. I challenged this: `dump_frame()` has already returned, ending its local objects' lifetimes, while `marker` remains valid. Claude corrected its map.

## 2. Heap Example (`heap_example.c`)

**Purpose and observed behaviour:** The program demonstrates dynamic memory allocation for structures and their associated name strings. It runs successfully but contains a memory leak: the six-byte name buffer associated with `"Alice"` remains allocated after its structure is freed.

**Memory location:** The pointers `alice` and `bob` are local stack variables in `main()`. Each points to a heap-allocated structure containing a pointer to a separately allocated name buffer.

### Memory map before deallocation

    STACK        HEAP

    alice ─────► Person (0x585f50de1420)
                 age: 30
                 name ─────► "Alice" (0x585f50de1440)
                              6 bytes

    bob ───────► Person (0x585f50de1460)
                 age: 41
                 name ─────► "Bob" (0x585f50de1480)
                              4 bytes

### Memory map after deallocation

    STACK        HEAP

    alice ── X   Structure freed
                             "Alice" (0x585f50de1440)
                              6 bytes — unreachable (LEAK)

    bob ──── X   Structure and name freed

**Ownership and lifetime:** The four heap allocations survive the return of `person_new()`, and responsibility for freeing them passes to `main()`. Three are freed correctly. The name buffer associated with `"Alice"` remains allocated but unreachable after its structure is freed.

## 3. Aliasing Example (`aliasing_example.c`)

**Purpose and observed behaviour:** The program demonstrates pointer aliasing and the consequences of freeing shared heap memory. It runs to completion in my execution but contains use-after-free errors.

**Memory location:** The pointers `a` and `b` are local stack variables in `main()`. After line 34 (`b = a`), both refer to the same heap allocation of five integers (20 bytes).

**Memory lifetime:** The local variables in `make_numbers()` reach the end of their lifetime when the function returns, but the heap allocation survives. Its lifetime ends when `free(a)` is called on line 38.

**Ownership and deallocation:** `make_numbers()` allocates the array and returns its address to `main()`, implicitly transferring responsibility for deallocation to the caller. This responsibility should ideally be stated explicitly in the function documentation. Although `a` and `b` refer to the same array, its heap memory must be freed only once. The pointer variables themselves occupy stack memory, which is managed automatically. Freeing the array invalidates both pointers but clears neither.

**Prevention of use-after-free:** All reads and writes through both pointers should be completed before freeing the array. Both pointers can subsequently be set to `NULL` to eliminate dangling pointer values.

### Memory map before `free(a)` (line 38)

    STACK              HEAP

    a ──────┐
            ├────────► [0, 11, 22, 33, 44]
    b ──────┘          0x5fbe6b018420
                       20 bytes

### Memory map after `free(a)`

    STACK              HEAP

    a ──────┐
            ├──── X    Array deallocated
    b ──────┘

Both pointer variables remain alive but become dangling pointers with indeterminate values.

| Line | Operation | Observed result |
|---:|---|---|
| 40 | Print `b` | Former address |
| 42 | Invalid read of `b[2]` | -1055811372 |
| 44 | Invalid write to `b[3]` | — |
| 45 | Invalid read of `b[3]` | 1234 |

Evaluating the dangling pointer on line 40 and accessing the freed allocation on lines 42, 44 and 45 constitute undefined behaviour.

### AI critique

Claude stated that the freed block and dangling pointers "no longer matter, because the process is ending." This is misleading: successful termination does not undo earlier undefined behaviour.

## 4. AI Usage

- ChatGPT (GPT-6.2): Code walkthrough, memory mapping, runtime interpretation, analytical and editorial support.
- Duck.ai (GPT-6 Luna and Claude Haiku 5.5): Memory maps and independent explanations.

Claude was provided with the source code but not my runtime output during the initial Task 0 analysis. AI explanations were checked against source code, runtime output and object lifetimes.
