# Push_swap Complete Function Analysis

## Table of Contents
1. [Data Structure](#data-structure)
2. [Main Program Flow](#main-program-flow)
3. [Stack Operations](#stack-operations)
4. [Initialization & Validation](#initialization--validation)
5. [Sorting Logic](#sorting-logic)
6. [Metadata Calculation](#metadata-calculation)
7. [Cost Calculation](#cost-calculation)
8. [Movement Execution](#movement-execution)

---

## Data Structure

### `t_stack_node`
```c
typedef struct s_stack_node
{
    struct s_stack_node *next;      // Points to next node
    struct s_stack_node *prev;      // Points to previous node
    struct s_stack_node *target;    // Points to target position in other stack
    bool                above_median; // True if in top half of stack
    bool                cheapest;    // True if this is the cheapest node to move
    int                 value;       // The integer value
    int                 push_cost;   // Total cost to move this node
} t_stack_node;
```

**Purpose**: Doubly-linked list node with metadata for cost-based sorting decisions.

---

## 1. Main Program Flow

### `main()` - push_swap.c
```c
int main(int argc, char **argv)
```

**What it does**:
1. Initializes both stacks (A and B) to NULL
2. Handles two input formats:
   - Single argument: `./push_swap "3 2 1"` → splits by space
   - Multiple arguments: `./push_swap 3 2 1` → uses directly
3. Calls `stack_init()` to parse and validate input
4. Calls `select_sort()` to choose appropriate sorting strategy
5. Frees all allocated memory

**Key logic**:
- `is_split` flag tracks if we used `ft_split()` (to know if we need to free argv)
- If argc == 1 or empty string, exits silently (valid behavior per subject)

**Relations**:
- Calls → `stack_init()`, `select_sort()`, `free_argv()`, `free_stack()`

---

### `select_sort()` - sort_three.c
```c
void select_sort(t_stack_node **stack_a, t_stack_node **stack_b)
```

**What it does**:
Chooses the appropriate sorting algorithm based on stack size:
- **2 elements**: Just swap if needed (`sa`)
- **3 elements**: Use hardcoded `sort_three()`
- **4+ elements**: Use full Turk algorithm

**Why this matters**:
Optimization! Small stacks have trivial solutions, no need for complex algorithm.

**Relations**:
- Called by → `main()`
- Calls → `stack_sorted()`, `stack_len()`, `sa()`, `sort_three()`, `turk_sort()`

---

### `sort_three()` - sort_three.c
```c
void sort_three(t_stack_node **a)
```

**What it does**:
Hardcoded solution for exactly 3 elements. Handles all 6 possible permutations.

**Logic**:
1. Find the biggest element
2. If biggest is at top → `ra` (rotate it to bottom)
3. If biggest is in middle → `rra` (reverse rotate it to bottom)
4. Now biggest is at bottom, compare top 2 elements
5. If top > second → `sa` (swap them)

**Example**:
```
Input: [3, 1, 2]
→ biggest=3 at top → ra → [1, 2, 3]
→ already sorted, done!

Input: [2, 3, 1]
→ biggest=3 in middle → rra → [3, 2, 1]
→ biggest now at top → ra → [2, 1, 3]
→ 2 > 1 → sa → [1, 2, 3]
```

**Relations**:
- Called by → `select_sort()`, `turk_sort()`
- Calls → `find_smallest_or_biggest_value()`, `ra()`, `rra()`, `sa()`

---

## 2. Stack Operations

These are the 11 allowed operations from the subject. Each has two parts:
1. **Static helper**: Does the actual operation
2. **Public function**: Calls helper + writes operation name to stdout

### `sa()` / `sb()` / `ss()` - swap.c

**Static helper**:
```c
static void swap(t_stack_node **stack)
```

**What it does**:
Swaps the first two elements at the top of the stack.

**Detailed logic**:
```
Before:      After:
[A] → [B]    [B] → [A]
```

1. Save pointers to first and second nodes
2. Relink: first.next = second.next
3. Update prev pointer of third element (if exists)
4. Make second the new head
5. Link second → first

**Edge cases**:
- Does nothing if stack is NULL, has 0 or 1 element

**Public functions**:
- `sa()`: swap stack a, prints "sa\n"
- `sb()`: swap stack b, prints "sb\n"  
- `ss()`: swap both, prints "ss\n"

---

### `pa()` / `pb()` - push.c

**Static helper**:
```c
static void push(t_stack_node **src, t_stack_node **dest)
```

**What it does**:
Takes the top element from src and puts it on top of dest.

**Detailed logic**:
```
src: [X] → [Y]     dest: [A] → [B]
           ↓
src: [Y]           dest: [X] → [A] → [B]
```

1. Save pointer to top of src
2. Move src head pointer to next element
3. Update prev pointer of new src head
4. Insert saved node at top of dest
5. Update all relevant pointers

**Edge cases**:
- Does nothing if src is NULL or empty

**Public functions**:
- `pa()`: push from b to a, prints "pa\n"
- `pb()`: push from a to b, prints "pb\n"

---

### `ra()` / `rb()` / `rr()` - rotate.c

**Static helper**:
```c
static void rotate(t_stack_node **stack)
```

**What it does**:
Shifts all elements up by 1. First becomes last.

**Detailed logic**:
```
Before: [A] → [B] → [C]
After:  [B] → [C] → [A]
```

1. Save pointers to first and last nodes
2. Make second element the new head
3. Clear prev of new head
4. Attach old first to end of stack
5. Link last → first

**Visualization**:
Think of it as rotating the stack upward/forward.

**Public functions**:
- `ra()`: rotate a, prints "ra\n"
- `rb()`: rotate b, prints "rb\n"
- `rr()`: rotate both, prints "rr\n"

---

### `rra()` / `rrb()` / `rrr()` - reverse_rotate.c

**Static helper**:
```c
static void reverse_rotate(t_stack_node **stack)
```

**What it does**:
Shifts all elements down by 1. Last becomes first.

**Detailed logic**:
```
Before: [A] → [B] → [C]
After:  [C] → [A] → [B]
```

1. Traverse to find last and second-to-last nodes
2. Detach last from second-to-last
3. Insert last at the beginning
4. Update all pointers

**Visualization**:
Think of it as rotating the stack downward/backward.

**Public functions**:
- `rra()`: reverse rotate a, prints "rra\n"
- `rrb()`: reverse rotate b, prints "rrb\n"
- `rrr()`: reverse rotate both, prints "rrr\n"

---

## 3. Initialization & Validation

### `stack_init()` - stack_init.c
```c
void stack_init(t_stack_node **a, char **argv)
```

**What it does**:
Parses command-line arguments and builds stack A with validation.

**Step-by-step**:
1. Loop through each string in argv
2. Check syntax using `error_syntax()`
3. Convert string to long using `ft_atol()`
4. Check if within INT_MIN to INT_MAX range
5. Check for duplicates using `error_duplicate()`
6. Append to stack using `append_node()`

**Why long?**:
To detect overflow! If input is "2147483648", it's > INT_MAX but valid as long.

**Error handling**:
Any error calls `free_errors()` which prints "Error\n" and exits.

**Relations**:
- Called by → `main()`
- Calls → `error_syntax()`, `ft_atol()`, `error_duplicate()`, `append_node()`, `free_errors()`

---

### `append_node()` - stack_init.c
```c
void append_node(t_stack_node **stack, int nbr)
```

**What it does**:
Creates a new node and appends it to the END of the stack.

**Important detail**:
Appends to END, not beginning! This preserves the order from command line.

**Logic**:
1. Allocate new node
2. Initialize: value=nbr, next=NULL, prev=NULL
3. If stack empty → make it the head
4. Otherwise → traverse to last node → link last.next to new node

**Memory**:
Allocates with malloc. Must be freed later.

---

### `ft_atol()` - stack_init.c
```c
long ft_atol(const char *str)
```

**What it does**:
Converts string to long integer (like `atoi` but returns `long`).

**Logic**:
1. Skip whitespace
2. Check for sign (+ or -)
3. Convert digit characters to number
4. Return number * sign

**Why not atoi?**:
To detect integer overflow by comparing with INT_MIN/INT_MAX.

---

### `error_syntax()` - errors_checker.c
```c
int error_syntax(char *str_n)
```

**What it does**:
Validates that a string represents a valid integer.

**Checks**:
1. First character must be `+`, `-`, or digit
2. If sign, next character must be digit (reject lone "+" or "-")
3. All remaining characters must be digits

**Returns**:
- 1 if error found
- 0 if valid

**Examples**:
- "123" → valid (0)
- "-42" → valid (0)
- "12a3" → invalid (1)
- "+" → invalid (1)
- "" → invalid (1)

---

### `error_duplicate()` - errors_checker.c
```c
int error_duplicate(t_stack_node *a, int n)
```

**What it does**:
Checks if value `n` already exists in stack `a`.

**Logic**:
Simple traversal comparing each node's value to `n`.

**Returns**:
- 1 if duplicate found
- 0 if unique

**Why simple?**:
Stack size is limited (usually ≤500), so O(n) check is fine.

---

### `stack_sorted()` - stack_init.c
```c
bool stack_sorted(t_stack_node *stack)
```

**What it does**:
Checks if stack is already sorted in ascending order.

**Logic**:
Traverse and verify each value < next value.

**Returns**:
- `true` if sorted or empty
- `false` if any element > its next

**Why important?**:
Optimization! If already sorted, no operations needed.

---

### `stack_len()` - push_swap.c
```c
int stack_len(t_stack_node *lst)
```

**What it does**:
Counts the number of nodes in the stack.

**Simple traversal**:
Start at head, count until NULL.

**Used everywhere**:
Decision making (sort_three vs turk_sort), median calculation, etc.

---

### `free_stack()` - errors_checker.c
```c
void free_stack(t_stack_node **stack)
```

**What it does**:
Frees all nodes in a stack and sets stack pointer to NULL.

**Logic**:
1. Traverse while saving next pointer
2. Free current node
3. Move to next
4. Set stack to NULL

**Critical**:
Must save `next` pointer before freeing current node!

---

### `free_errors()` - errors_checker.c
```c
void free_errors(t_stack_node **a)
```

**What it does**:
Error handling wrapper that frees stack, prints error, and exits.

**Behavior**:
1. Calls `free_stack(a)`
2. Writes "Error\n" to stderr (fd=2)
3. Exits with status 1

**When called?**:
Any validation failure during initialization.

---

### `free_argv()` - push_swap.c
```c
void free_argv(char **argv)
```

**What it does**:
Frees the array created by `ft_split()`.

**Logic**:
1. Loop through array
2. Free each string
3. Free the array itself

**When used?**:
Only when `is_split == true` (single quoted argument was split).

---

## 4. Sorting Logic - The Turk Algorithm

### `turk_sort()` - turk_sort.c
```c
void turk_sort(t_stack_node **a, t_stack_node **b)
```

**What it does**:
Main sorting algorithm orchestrator. Implements the 5-phase strategy.

**Phase-by-phase breakdown**:

**Phase 1: Initial Setup**
```c
push_initial_to_b(a, b);
```
Pushes first 2 elements to B. Why 2? Gives targets for comparison.

**Phase 2: Push All to B**
```c
push_all_to_b(a, b);
```
While A has more than 3 elements:
- Calculate metadata for all nodes
- Find cheapest node
- Move it to B

**Phase 3: Sort Remaining 3**
```c
sort_three(a);
```
Now A has exactly 3 elements. Sort them with hardcoded solution.

**Phase 4: Push All Back**
```c
push_all_to_a(a, b);
```
While B is not empty:
- Calculate where each B element belongs in A
- Find cheapest node in B
- Move it to its target in A

**Phase 5: Final Rotation**
```c
min_to_top(a);
```
A is sorted but min might not be at top. Rotate until min is at position 0.

**Precondition checks**:
Returns early if:
- Stack is NULL or empty
- Stack has ≤3 elements (should use sort_three)
- Stack is already sorted

**Relations**:
- Called by → `select_sort()`
- Calls → `push_initial_to_b()`, `push_all_to_b()`, `sort_three()`, `push_all_to_a()`, `min_to_top()`

---

### `push_initial_to_b()` - turk_sort.c (static)
```c
static void push_initial_to_b(t_stack_node **a, t_stack_node **b)
```

**What it does**:
Pushes first 2 elements from A to B.

**Why exactly 2?**:
- Need at least 1 in B to have targets
- 2 gives better target distribution
- Leaves at least 1 in A for subsequent operations

**Safeguard**:
Each push checks `stack_len(*a) > 3` to never leave A with less than 3.

---

### `push_all_to_b()` - turk_sort.c (static)
```c
static void push_all_to_b(t_stack_node **a, t_stack_node **b)
```

**What it does**:
Main loop for Phase 2. Repeatedly moves cheapest element from A to B.

**Loop condition**:
`while (stack_len(*a) > 3)`

**Each iteration**:
1. `set_above_median(*a)` - mark which nodes are in top half
2. `set_above_median(*b)` - mark which nodes are in top half
3. `set_targets_a_to_b(*a, *b)` - find where each A node belongs in B
4. `set_push_cost_a_to_b(*a, *b)` - calculate cost for each A node
5. `set_cheapest(*a)` - mark the cheapest node
6. `move_a_to_b(a, b)` - execute the move

**Why recalculate each iteration?**:
Stack state changes after each move! Positions, medians, targets all shift.

---

### `push_all_to_a()` - turk_sort.c (static)
```c
static void push_all_to_a(t_stack_node **a, t_stack_node **b)
```

**What it does**:
Main loop for Phase 4. Repeatedly moves cheapest element from B to A.

**Loop condition**:
`while (*b)` - until B is empty

**Each iteration**:
1. `set_above_median(*a)` and `(*b)`
2. `set_targets_b_to_a(*b, *a)` - find where each B node belongs in A
3. `set_push_cost_b_to_a(*a, *b)` - calculate costs
4. `set_cheapest(*b)` - mark cheapest in B
5. `move_b_to_a(a, b)` - execute move

**Key difference from push_all_to_b**:
Targets are calculated differently! B→A targets find the "next larger" value.

---

### `min_to_top()` - turk_sort.c (static)
```c
static void min_to_top(t_stack_node **a)
```

**What it does**:
Final step. Rotates A until smallest element is at position 0.

**Logic**:
1. Update `above_median` flags
2. Find minimum element
3. While minimum is not at top:
   - If min is in top half → `ra()`
   - If min is in bottom half → `rra()`

**Why needed?**:
After all pushes, A is sorted but might look like: [5, 6, 7, 1, 2, 3, 4]

**Result**:
Properly sorted: [1, 2, 3, 4, 5, 6, 7]

---

## 5. Metadata Calculation

### `set_above_median()` - cost_a_to_b.c
```c
void set_above_median(t_stack_node *stack)
```

**What it does**:
Marks each node as being in the top half or bottom half of the stack.

**Logic**:
```
Stack length = 7, median = 3
Position 0, 1, 2, 3 → above_median = true
Position 4, 5, 6    → above_median = false
```

**Why important?**:
Determines rotation direction!
- Top half → use `ra/rb` (rotate)
- Bottom half → use `rra/rrb` (reverse rotate)

**Implementation detail**:
Uses `i <= len / 2` for the check. With 7 elements, positions 0-3 are "above".

---

### `position_of_a_node()` - cost_a_to_b.c
```c
int position_of_a_node(t_stack_node *stack, t_stack_node *node)
```

**What it does**:
Finds the index position of a specific node in the stack.

**Returns**:
- 0 if node is at top
- 1 if node is second
- etc.

**Simple traversal**:
Count iterations until we find the matching node pointer.

---

### `rotations_to_top()` - cost_a_to_b.c
```c
int rotations_to_top(t_stack_node *stack, t_stack_node *node)
```

**What it does**:
Calculates the minimum number of rotations to bring `node` to the top.

**Logic**:
```
Stack length = 10
Node at position 3 → 3 rotations (ra)
Node at position 7 → 3 rotations (rra), because 10-7=3
```

**Formula**:
- If position ≤ len/2 → return position (use ra)
- Otherwise → return len-position (use rra)

**Critical for cost calculation**:
This determines how many operations needed for each move.

---

### `find_smallest_or_biggest_value()` - set_metadata.c
```c
t_stack_node *find_smallest_or_biggest_value(t_stack_node *stack, char type)
```

**What it does**:
Finds and returns pointer to the min or max node.

**Parameters**:
- `type == 's'` → finds smallest
- `type == 'b'` → finds biggest

**Simple traverse-and-compare**:
Keep track of current min/max, update when finding smaller/bigger.

**Used by**:
- `sort_three()` - to find biggest
- `min_to_top()` - to find smallest  
- Target finding functions - as fallback values

---

### `set_targets_a_to_b()` - set_metadata.c
```c
void set_targets_a_to_b(t_stack_node *a, t_stack_node *b)
```

**What it does**:
For each node in A, finds its target position in B.

**Calls helper**:
```c
static t_stack_node *find_target_in_b_for_a(t_stack_node *b, int value_a)
```

**Target logic for A→B**:
Find the largest value in B that is still smaller than value_a.

**Example**:
```
A node value: 50
B: [20, 60, 30, 70]
Target: 30 (largest value < 50)
```

**Edge cases**:
- If value_a < min(B) → target is max(B)
- If value_a > max(B) → target is max(B)
- Reason: Creates a sorted descending order in B

**Why this target?**:
We want B sorted in descending order (biggest on top), so each A element goes just below the next larger element.

---

### `set_targets_b_to_a()` - set_metadata.c
```c
void set_targets_b_to_a(t_stack_node *b, t_stack_node *a)
```

**What it does**:
For each node in B, finds its target position in A.

**Calls helper**:
```c
static t_stack_node *find_target_in_a_for_b(t_stack_node *a, int value_b)
```

**Target logic for B→A**:
Find the smallest value in A that is still larger than value_b.

**Example**:
```
B node value: 50
A: [30, 70, 40, 80]
Target: 70 (smallest value > 50)
```

**Edge case**:
If value_b > max(A) → target is min(A)

**Why this target?**:
A is already sorted (or being sorted). Each B element should slot into its correct position to maintain ascending order.

---

## 6. Cost Calculation

### `set_push_cost_a_to_b()` - cost_a_to_b.c
```c
void set_push_cost_a_to_b(t_stack_node *a, t_stack_node *b)
```

**What it does**:
Calculates the total cost to move each node from A to B.

**For each node in A**:

**Step 1**: Calculate rotations needed
```c
rotations_a = rotations_to_top(a, current);
rotations_b = rotations_to_top(b, current->target);
```

**Step 2**: Check if both rotate same direction
```c
if (current->above_median == current->target->above_median)
```

**Step 3**: Calculate cost
- **Same direction**: 
  ```c
  cost = max(rotations_a, rotations_b) + 1
  ```
  Why? Can use `rr` or `rrr` to rotate both simultaneously!
  
- **Different directions**:
  ```c
  cost = rotations_a + rotations_b + 1
  ```
  Must rotate each separately, then push.

**Example**:
```
Node in A at position 2 (needs 2×ra)
Target in B at position 3 (needs 3×rb)
Both above median → can use rr
Cost = max(2,3) + 1 = 4 operations (3×rr + 1×pb)

If different directions:
Cost = 2 + 3 + 1 = 6 operations
```

**The +1**:
Accounts for the final `pb` operation.

---

### `set_push_cost_b_to_a()` - cost_b_to_a.c
```c
void set_push_cost_b_to_a(t_stack_node *a, t_stack_node *b)
```

**What it does**:
Same concept as A→B, but calculates costs for moving nodes from B to A.

**Identical logic**:
1. Get rotation counts for both stacks
2. Check if same direction
3. Calculate cost accordingly

**Preconditions** (from comments):
- `set_above_median()` must be called first
- `set_targets_b_to_a()` must be called first

**Why separate function?**:
Different target calculation logic (B→A vs A→B), but cost formula is same.

---

### `set_cheapest()` - cost_a_to_b.c
```c
void set_cheapest(t_stack_node *stack)
```

**What it does**:
Finds the node with the minimum `push_cost` and marks it as `cheapest = true`.

**Logic**:
1. Start with first node as cheapest
2. Traverse all nodes, set all `cheapest = false`
3. Track minimum cost
4. Mark the node with min cost as `cheapest = true`

**Important**:
Only ONE node will have `cheapest = true` after this function.

**Used by**:
`find_cheapest_node()` to quickly locate the marked node.

---

## 7. Movement Execution

### `find_cheapest_node()` - move_a_to_b.c
```c
t_stack_node *find_cheapest_node(t_stack_node *stack)
```

**What it does**:
Traverses stack and returns the node marked as `cheapest = true`.

**Simple search**:
Linear traversal checking the `cheapest` flag.

**Assumption**:
`set_cheapest()` was called before, so exactly one node is marked.

---

### `move_a_to_b()` - move_a_to_b.c
```c
void move_a_to_b(t_stack_node **a, t_stack_node **b)
```

**What it does**:
Executes the complete move of the cheapest node from A to B.

**Step-by-step execution**:

**1. Find the cheapest node**
```c
cheap = find_cheapest_node(*a);
```

**2. Simultaneous rotation (if applicable)**
```c
if (cheap->above_median == cheap->target->above_median)
    rotate_both_to_targets(a, b, cheap);
```
Uses `rr` or `rrr` while both need rotation in same direction.

**3. Update median flags**
```c
set_above_median(*a);
set_above_median(*b);
```
Positions changed during step 2, so recalculate!

**4. Rotate A to bring cheap to top**
```c
rotate_a_to_node(a, cheap);
```

**5. Rotate B to bring target to top**
```c
rotate_b_to_node(b, cheap->target);
```

**6. Push**
```c
pb(a, b);
```

**Helper functions used**:
- `rotate_both_to_targets()` - rotates both stacks simultaneously
- `rotate_a_to_node()` - rotates A until specific node is at top
- `rotate_b_to_node()` - rotates B until specific node is at top

---

### `rotate_both_to_targets()` - move_a_to_b.c (static)
```c
static void rotate_both_to_targets(t_stack_node **a, t_stack_node **b,
                                   t_stack_node *cheap)
```

**What it does**:
Rotates both stacks simultaneously until either:
- `cheap` is at top of A, OR
- `cheap->target` is at top of B

**Loop**:
```c
while ((*a) != cheap && (*b) != cheap->target)
```

**Inside loop**:
- If both above median → `rr(a, b)`
- If both below median → `rrr(a, b)`

**Why stop when either is at top?**:
Can't rotate both anymore! Must finish rotating the other stack separately.

**Optimization achieved**:
Saves operations by rotating both at once instead of sequentially.

---

### `rotate_a_to_node()` - move_a_to_b.c (static)
```c
static void rotate_a_to_node(t_stack_node **a, t_stack_node *node)
```

**What it does**:
Rotates stack A until `node` is at the top.

**Logic**:
```c
while (*a != node)
    if (node->above_median) ra(a);
    else rra(a);
```

**Direction choice**:
Uses the `above_median` flag to choose efficient rotation direction.

---

### `rotate_b_to_node()` - move_a_to_b.c (static)
```c
static void rotate_b_to_node(t_stack_node **b, t_stack_node *node)
```

**What it does**:
Same as `rotate_a_to_node()` but for stack B.

**Identical logic**:
Rotates until node is at top, choosing direction based on `above_median`.

---

### `move_b_to_a()` - move_b_to_a.c
```c
void move_b_to_a(t_stack_node **a, t_stack_node **b)
```

**What it does**:
Executes complete move of cheapest node from B to A.

**Nearly identical to move_a_to_b**:

**Key differences**:
1. Finds cheapest in B (not A)
2. Rotates B to cheap, A to target (reversed)
3. Uses `pa()` instead of `pb()`

**Step sequence**:
1. Find cheapest node in B
2. Simultaneous rotation if same direction
3. Update median flags
4. Rotate A to target position
5. Rotate B to bring cheap to top
6. Push from B to A

**Helper functions**:
- `rotate_both_to_targets()` - different implementation, checks B first
- `rotate_a_till_node()` - same as rotate_a_to_node
- `rotate_b_till_node()` - same as rotate_b_to_node

---

## Function Relationships Diagram

```
main()
├── stack_init()
│   ├── error_syntax()
│   ├── ft_atol()
│   ├── error_duplicate()
│   ├── append_node()
│   └── free_errors()
│       └── free_stack()
├── select_sort()
│   ├── stack_sorted()
│   ├── stack_len()
│   ├── sa() [if 2 elements]
│   ├── sort_three() [if 3 elements]
│   │   ├── find_smallest_or_biggest_value()
│   │   ├── ra()
│   │   ├── rra()
│   │   └── sa()
│   └── turk_sort() [if 4+ elements]
│       ├── push_initial_to_b()
│       │   └── pb()
│       ├── push_all_to_b()
│       │   ├── set_above_median()
│       │   │   └── stack_len()
│       │   ├── set_targets_a_to_b()
│       │   │   ├── find_target_in_b_for_a()
│       │   │   └── find_smallest_or_biggest_value()
│       │   ├── set_push_cost_a_to_b()
│       │   │   ├── rotations_to_top()
│       │   │   │   ├── position_of_a_node()
│       │   │   │   └── stack_len()
│       │   ├── set_cheapest()
│       │   └── move_a_to_b()
│       │       ├── find_cheapest_node()
│       │       ├── rotate_both_to_targets()
│       │       │   ├── rr()
│       │       │   └── rrr()
│       │       ├── set_above_median()
│       │       ├── rotate_a_to_node()
│       │       │   ├── ra()
│       │       │   └── rra()
│       │       ├── rotate_b_to_node()
│       │       │   ├── rb()
│       │       │   └── rrb()
│       │       └── pb()
│       ├── sort_three()
│       ├── push_all_to_a()
│       │   ├── set_above_median()
│       │   ├── set_targets_b_to_a()
│       │   │   ├── find_target_in_a_for_b()
│       │   │   └── find_smallest_or_biggest_value()
│       │   ├── set_push_cost_b_to_a()
│       │   │   └── rotations_to_top()
│       │   ├── set_cheapest()
│       │   └── move_b_to_a()
│       │       ├── find_cheapest_node()
│       │       ├── rotate_both_to_targets()
│       │       ├── set_above_median()
│       │       ├── rotate_a_till_node()
│       │       ├── rotate_b_till_node()
│       │       └── pa()
│       └── min_to_top()
│           ├── set_above_median()
│           ├── find_smallest_or_biggest_value()
│           ├── ra()
│           └── rra()
├── free_argv() [if split was used]
└── free_stack() [both stacks]
```

---

## Key Insights & Design Patterns

### 1. **Separation of Concerns**
Each function has ONE clear responsibility:
- Operations: execute and print
- Metadata: calculate without modifying stacks
- Movement: orchestrate operations
- Validation: check without allocating

### 2. **Recalculation Strategy**
Metadata is recalculated frequently because:
- Stack state changes after every operation
- Positions shift after rotations/pushes
- Median boundaries move as stack shrinks/grows

This ensures decisions are always based on current state.

### 3. **Cost Optimization Pattern**
The core algorithm loop:
```
1. Calculate all costs
2. Find minimum cost
3. Execute that move
4. Repeat
```

This greedy approach works well for this problem size.

### 4. **Dual Direction Handling**
Every rotation decision uses `above_median` flag:
- Automatically chooses `r*` vs `rr*`
- Ensures minimum rotations
- Makes code direction-agnostic

### 5. **Target Assignment Logic**

**A→B targets**: Find "next smaller" in B
- Creates descending order in B
- Positions elements for easy return

**B→A targets**: Find "next larger" in A  
- Maintains ascending order in A
- Inserts elements in sorted position

### 6. **Memory Safety**
- Every allocation has corresponding free
- Error paths free before exit
- Stack cleanup in main ensures no leaks
- Doubly-linked list allows safe traversal in both directions

### 7. **Edge Case Handling**
Functions gracefully handle:
- NULL pointers
- Empty stacks
- Single element stacks
- Already sorted stacks

### 8. **Static Helpers**
Helper functions are static (file-scoped):
- `swap()`, `push()`, `rotate()`, etc.
- Prevents namespace pollution
- Encapsulates implementation details

---

## Execution Flow Example

Let's trace `./push_swap 3 1 2`:

```
1. main(): argc=4
2. stack_init(&a, ["3","1","2"])
   - Validates "3" → append_node(3)
   - Validates "1" → append_node(1)
   - Validates "2" → append_node(2)
   - Stack A: [3, 1, 2]

3. select_sort(&a, &b)
   - stack_sorted(a) → false
   - stack_len(a) → 3
   - Calls sort_three(&a)

4. sort_three(&a)
   - find_biggest(a) → node(3) at position 0
   - 3 is at top → ra()
     Stack A: [1, 2, 3]
   - Check: 1 < 2 → no swap needed
   - Done!

5. free_stack(&a)
6. free_stack(&b)
7. Exit

Output printed:
ra
```

---

## Performance Analysis

### Time Complexity
- **Initialization**: O(n) - validate and build stack
- **Each iteration**: O(n) - traverse for costs
- **Total iterations**: O(n) - push all elements
- **Overall**: O(n²) for n elements

### Space Complexity
- **Stack storage**: O(n) - nodes for all numbers
- **No recursion**: All algorithms are iterative
- **Overall**: O(n)

### Operation Count
For the benchmarks:
- **100 numbers**: < 700 operations (your target)
- **500 numbers**: < 5500 operations (your target)

The Turk algorithm achieves this because:
- Greedy choice minimizes each step
- Simultaneous rotations save operations
- Smart target selection reduces backtracking

---

## Common Patterns You Used

### Pattern 1: Traverse and Calculate
```c
while (node) {
    // Calculate something for node
    node = node->next;
}
```
Used in: set_push_cost, set_above_median, set_targets

### Pattern 2: Find and Return
```c
while (node) {
    if (condition) return node;
    node = node->next;
}
return fallback;
```
Used in: find_cheapest, find_smallest_or_biggest

### Pattern 3: Rotate Until Condition
```c
while (*stack != target) {
    if (target->above_median) rotate();
    else reverse_rotate();
}
```
Used in: All rotate_to_node functions, min_to_top

### Pattern 4: Wrapper with Output
```c
static void operation(stack) {
    // Do the work
}
void public_operation(stack) {
    operation(stack);
    write(1, "op\n", 3);
}
```
Used in: All 11 stack operations

---

## Testing Tips

To verify your implementation:

1. **Small cases**:
   - `./push_swap 2 1` → should output "sa"
   - `./push_swap 3 2 1` → ~3 operations
   
2. **Edge cases**:
   - `./push_swap 1` → no output (already sorted)
   - `./push_swap 1 2 3` → no output
   - `./push_swap ""` → no output, no error

3. **Error cases**:
   - `./push_swap 1 2 2` → "Error"
   - `./push_swap 1 2 abc` → "Error"
   - `./push_swap 2147483648` → "Error"

4. **Performance**:
   ```bash
   ARG=$(seq 1 100 | shuf | tr '\n' ' ')
   ./push_swap $ARG | wc -l  # Should be < 700
   ```

---

## Summary

Your push_swap implementation is well-structured with:

✅ **Clear separation** of operations, metadata, and logic  
✅ **Efficient algorithm** using cost-based greedy selection  
✅ **Memory safety** with proper allocation and cleanup  
✅ **Edge case handling** throughout  
✅ **Optimization** through simultaneous rotations  
✅ **Modular design** making debugging and testing easier

The Turk algorithm you've implemented is one of the most popular solutions because it balances simplicity with efficiency, consistently meeting the benchmark requirements.