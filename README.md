*This project has been created as part of the 42 curriculum by zesarayc, ahmsenel.*

# Push_swap

## Description
`push_swap` is an algorithmic project in the 42 curriculum designed to sort data on a stack using a limited set of operations with the minimum possible number of moves. 

The program takes a list of integers as input via standard command-line arguments and manipulates two stacks, **Stack A** and **Stack B**, using 11 defined operations:
- `sa`, `sb`, `ss`: Swap top two elements of stack A, B, or both.
- `pa`, `pb`: Push top element from B to A, or A to B.
- `ra`, `rb`, `rr`: Rotate stack A, B, or both upwards by one position.
- `rra`, `rrb`, `rrr`: Reverse rotate stack A, B, or both downwards by one position.

The goal is to produce the smallest sequence of operations that sorts Stack A in ascending order.

---

## Project Structure

```text
push_swap/
├── Makefile
├── include/
│   └── push_swap.h
└── src/
    ├── main.c
    ├── parsing/
    │   ├── parse_args.c
    │   └── parse_utils.c
    ├── stack/
    │   ├── stack_init.c
    │   ├── stack_utils.c
    │   └── stack_clear.c
    ├── operations/
    │   ├── push.c
    │   ├── swap.c
    │   ├── rotate.c
    │   └── reverse_rotate.c
    ├── sorting/
    │   ├── disorder.c
    │   ├── sort_small.c
    │   ├── selection_sort.c
    │   ├── chunk_sort.c
    │   └── radix_sort.c
    └── utils/
        ├── ft_atol.c
        ├── ft_fd_utils.c
        ├── ft_isdigit.c
        ├── ft_split.c
        ├── ft_strdup.c
        ├── ft_strlen.c
        └── ft_substr.c
```

---

## Instructions

### Compilation
Compile the project using the provided Makefile:
```bash
make        # Compiles push_swap binary
make clean  # Removes object files
make fclean # Removes object files and binary
make re     # Rebuilds the project
```

### Usage
Run `push_swap` with a space-separated sequence of integers:
```bash
./push_swap 4 67 3 87 23
```
You can also pass a single quoted string or multiple arguments:
```bash
ARG="4 67 3 87 23"; ./push_swap $ARG
```

### Strategy Selectors
The program supports 4 distinct sorting strategies selected via runtime flags:
- `--simple` : Forces the Simple algorithm ($O(n^2)$).
- `--medium` : Forces the Medium algorithm ($O(n \sqrt{n})$).
- `--complex`: Forces the Complex algorithm ($O(n \log n)$).
- `--adaptive`: Uses disorder-based adaptive selection (default behavior when no flag is passed).

### Benchmark Mode
Use the `--bench` flag to print benchmark metrics to `stderr` after sorting:
```bash
./push_swap --bench 4 67 3 87 23
```

---

## Algorithm Justification & Complexity Analysis

### 1. Disorder Metric
Disorder $d \in [0, 1]$ quantifies how far initial Stack A is from being sorted:
$$d = \frac{\text{mistakes}}{\text{total\_pairs}} = \frac{\text{count}(\{(i, j) \mid i < j \text{ and } A[i] > A[j]\})}{\frac{n(n - 1)}{2}}$$
Disorder is measured before any stack operations are executed.

### 2. Implemented Strategies & Theoretical Complexity
- **Simple Strategy ($O(n^2)$)**:
  - Uses Selection Sort with optimal small-set routines ($\le 5$ elements).
  - Pushes the smallest element to Stack B repeatedly.
  - **Time Complexity**: $O(n^2)$ operations in the Push_swap model.
  - **Space Complexity**: $O(n)$ heap memory for stack nodes.
- **Medium Strategy ($O(n \sqrt{n})$)**:
  - Uses Chunk Sort (range-based partitioning with window size $\approx \sqrt{n}$).
  - Pushes elements falling into progressive index windows to Stack B and rotates Stack B when needed. Pushes back maximum elements from B to A in sorted order.
  - **Time Complexity**: $O(n \sqrt{n})$ operations.
  - **Space Complexity**: $O(n)$ stack nodes.
- **Complex Strategy ($O(n \log n)$)**:
  - Uses Radix Sort (LSD base-2) operating on normalized relative element indices $[0, n-1]$.
  - Inspects bit positions from LSB to MSB, partitioning stack elements into Stack B for 0 bits and rotating Stack A for 1 bits.
  - **Time Complexity**: $O(n \log n)$ operations.
  - **Space Complexity**: $O(n)$ stack nodes.
- **Adaptive Strategy (Learner's Design)**:
  - Automatically chooses the strategy depending on initial disorder $d$:
    - **Low Disorder ($d < 0.20$)**: Simple strategy ($O(n^2)$).
    - **Medium Disorder ($0.20 \le d < 0.50$)**: Medium Chunk strategy ($O(n \sqrt{n})$).
    - **High Disorder ($d \ge 0.50$)**: Complex Radix strategy ($O(n \log n)$).

---

## Learner Contributions
This project was completed by **zesarayc** and **ahmsenel**:
- **zesarayc**: Designed argument parsing, stack data structures, memory management, `main.c` strategy dispatch, and `--bench` metrics output.
- **ahmsenel**: Implemented sorting algorithms (`chunk_sort`, `radix_sort`, `selection_sort`, `sort_small`), disorder metric calculation, and performance benchmarks.

---

## Resources & AI Usage
- **Classic References**:
  - *Introduction to Algorithms* (CLRS) - Sorting and stack operation complexity models.
  - 42 Curriculum Subject Document (v1.1).
- **AI Usage Statement**:
  - AI was used for prompt-based code review, generating shell test scripts, verifying Norminette compliance, and refining documentation formatting.
