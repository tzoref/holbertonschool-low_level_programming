# Memory Maps – Task 0

Runtime values and addresses are from my own normal execution, without Valgrind.

## 1. Stack Example (`stack_example.c`)

`main()` calls `walk_stack(0, 3)`. Each recursive invocation creates a separate stack frame with its own parameters and `marker`.

### Memory map at maximum recursive depth

| Active frame | depth | marker | Address of marker |
|---|---:|---:|---|
| `dump_frame("enter", 3)` | 3 | — | — |
| `walk_stack(3, 3)` | 3 | 30 | `0x7fffbd086ff4` |
| `walk_stack(2, 3)` | 2 | 20 | `0x7fffbd087024` |
| `walk_stack(1, 3)` | 1 | 10 | `0x7fffbd087054` |
| `walk_stack(0, 3)` | 0 | 0 | `0x7fffbd087084` |
| `main()` | — | — | — |

Four `walk_stack()` frames are active, but only one `dump_frame()` frame is active.

The decreasing addresses during recursive descent demonstrate downward stack growth in my execution. The marker values appear in the order 0, 10, 20, 30 during descent and 30, 20, 10, 0 during unwinding.

Each `dump_frame()` creates stack variables `local_int` (100–103), `local_buf` ("A"–"D") and `p_local`, which holds the address of `local_int`.

### Lifetimes

- Each `walk_stack()` invocation retains its own `marker` until it returns.
- Each `dump_frame()` invocation creates new local objects whose lifetimes end when it returns.
- The string literals `"enter"` and `"exit"` have static storage duration and persist throughout program execution.

Enter and exit dumps at each depth reuse addresses in my execution, but contain distinct objects with separate lifetimes.

### AI critique

Claude incorrectly placed the return of `walk_stack(3, 3)` after its first marker print, before the subsequent exit dump and second marker print.

After correcting the sequence, Claude still listed the enter-dump locals as live during the first marker print. I challenged this: `dump_frame()` has already returned, ending its local objects' lifetimes, while `marker` remains valid. Claude corrected its map.

## 2. Aliasing Example (`aliasing_example.c`)

`make_numbers(5)` allocates 20 bytes on the heap and populates five integers. Its local stack variables `n`, `i` and `arr` cease to exist upon return, but the heap allocation survives. Responsibility for freeing it passes to `main()`.

Line 34 (`b = a`) creates two pointers to one allocation.

Before `free(a)`:

    STACK                 HEAP
    a ──────┐
            ├───────────► [0, 11, 22, 33, 44]
    b ──────┘

In my execution, both pointers printed `0x5fbe6b018420`, and both `a[2]` and `b[2]` evaluated to 22.

After line 38 (`free(a)`):

    STACK                 HEAP
    a ──────┐
            ├──── X       Allocation released
    b ──────┘

Both pointer variables remain alive but become dangling pointers with indeterminate values. Neither is automatically set to `NULL`.

| Line | Operation | Observed result |
|---:|---|---|
| 40 | Print `b` | Former address |
| 42 | Invalid read of `b[2]` | -1055811372 |
| 44 | Invalid write to `b[3]` | — |
| 45 | Invalid read of `b[3]` | 1234 |

Evaluating the dangling pointer on line 40 and accessing the freed allocation on lines 42, 44 and 45 constitute undefined behaviour.

### AI critique

Claude stated that the freed block and dangling pointers "no longer matter, because the process is ending." This is misleading: successful termination does not undo earlier undefined behaviour.

## 3. AI Usage

- ChatGPT (GPT-6.2): Code walkthrough, memory mapping, runtime interpretation, analytical and editorial support.
- Duck.ai (GPT-6 Luna and Claude Haiku 5.5): Memory maps and independent explanations.

Claude was provided with the source code but not my runtime output. AI explanations were checked against source code, runtime output and object lifetimes.
