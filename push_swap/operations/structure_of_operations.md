# push_swap: Operations To-Do Tree

Goal: implement the 11 operations on two doubly linked stacks, then test them.
Rule for yourself: write each piece alone, test it alone, then move on.

Your node (done): `t_stack` with `next`, `n`, `prev`.

```
operations
├── 1. Container struct (a, b)
├── 2. Helpers
├── 3. Swap       (sa, sb, ss)
├── 4. Push       (pa, pb)
├── 5. Rotate     (ra, rb, rr)
├── 6. Reverse    (rra, rrb, rrr)
├── 7. Output
└── 8. Test
```

Order: 1 → 2 → 3 → 4 → 5 → 6 → 7 → 8. Do not start a task before the previous one is tested.

---

## 1. Container struct

Why: `pa`, `pb`, `ss`, `rr`, `rrr` touch both stacks, and every operation changes a head. One struct holding both heads gives each operation a single parameter that can change them.

- [ ] 1.1 Decide: **circular** or **NULL-ended** list. Write the reason in one sentence.
- [ ] 1.2 Define the struct with the two heads (`a` and `b`). Think about the member type: a head is the *address of a node*.
- [ ] 1.3 Decide if you also store the size of each stack. Write why or why not.
- [ ] 1.4 Draw on paper: an empty stack, a 1-node stack, a 3-node stack (all `next` and `prev` arrows).

Questions:
- In a circular list, what are `head->prev` and `last->next`? What does that give you for finding the last node?
- In a NULL-ended list, what are `head->prev` and `last->next`?
- How do you recognize an **empty** stack in your choice?

Done when: your drawings are consistent with your choice, and the struct compiles with `cc -Wall -Wextra -Werror`.

---

## 2. Helpers

Why: several operations need the same small answers.

- [ ] 2.1 Count the nodes of a stack.
- [ ] 2.2 Get the last node of a stack.

Edge cases: 0 nodes, 1 node, 2 nodes.

Done when: both give the right answer on 0, 1, 3 nodes (test with a small `main` that you do not submit).

---

## 3. Swap (`sa`, `sb`, `ss`)

Meaning: swap the first two nodes of a stack. Do nothing with 0 or 1 node.

```
before:  [2] ⇄ [1] ⇄ [3]
after:   [1] ⇄ [2] ⇄ [3]
```

- [ ] 3.1 On paper: list **every** pointer that changes (`next`, `prev`, head). Count them. Include the node *after* the two swapped nodes.
- [ ] 3.2 Write the core swap for **one** stack.
- [ ] 3.3 Handle: 0 node, 1 node, exactly 2 nodes (here the node after does not exist).
- [ ] 3.4 `sa` = core swap on `a`. `sb` = core swap on `b`.
- [ ] 3.5 `ss` = both, **once** (see task 7 about printing).

Test cases: `2 1 3` → `1 2 3`; `1 2` → `2 1`; `5` → `5`; empty → empty. After each test, walk the list **forward and backward** and check both directions give the same order.

Memory note: no `malloc`, no `free`. Only pointers move.

Done when: forward and backward walks agree on all test cases.

---

## 4. Push (`pa`, `pb`)

Meaning: take the top node of one stack and put it on top of the other. Do nothing if the source is empty.

```
a: [2] ⇄ [1] ⇄ [3]      b: [9]
pb
a: [1] ⇄ [3]            b: [2] ⇄ [9]
```

- [ ] 4.1 Core "detach the top node of a stack": the stack gets a new head. What if it was the **last** node (the stack becomes empty)?
- [ ] 4.2 Core "attach a node on top of a stack": the node must have clean `next` and `prev` before you link it. What if the destination is empty?
- [ ] 4.3 `pa` = detach from `b`, attach to `a`. `pb` = detach from `a`, attach to `b`.
- [ ] 4.4 Source empty: nothing happens, nothing crashes.

Memory note: the node is **moved**, not copied. No `malloc`, no `free`. The node has exactly one owner at any time.

Test cases: push from a 3-node stack; push the last node (source becomes empty); push onto an empty stack; push from an empty stack; `pb` then `pa` gives the original.

Done when: after each test both stacks are valid in both directions, and the sizes add up to the original total.

---

## 5. Rotate (`ra`, `rb`, `rr`)

Meaning: the top node goes to the bottom. The second node becomes the new head.

```
[1] ⇄ [2] ⇄ [3]   →   [2] ⇄ [3] ⇄ [1]
```

- [ ] 5.1 On paper: what changes in a circular list? What changes in a NULL-ended list? Compare the number of pointers touched.
- [ ] 5.2 Write the core rotate for **one** stack.
- [ ] 5.3 Edge cases: 0, 1, 2 nodes. With 2 nodes, rotate gives the same result as swap.
- [ ] 5.4 `ra`, `rb`, `rr` (once).

Test cases: `1 2 3` → `2 3 1`; three `ra` on 3 nodes give the original; 1 node unchanged.

Done when: forward and backward walks agree, and rotating N times on N nodes gives the original.

---

## 6. Reverse rotate (`rra`, `rrb`, `rrr`)

Meaning: the bottom node goes to the top.

```
[1] ⇄ [2] ⇄ [3]   →   [3] ⇄ [1] ⇄ [2]
```

- [ ] 6.1 On paper: this is the inverse of rotate. How do you reach the last node?
- [ ] 6.2 Write the core reverse rotate for **one** stack.
- [ ] 6.3 Edge cases: 0, 1, 2 nodes.
- [ ] 6.4 `rra`, `rrb`, `rrr` (once).

Test cases: `1 2 3` → `3 1 2`; `ra` then `rra` gives the original; `rra` then `ra` gives the original.

Done when: all the test cases pass and both walks agree.

---

## 7. Output

Why: push_swap must print each operation name followed by `\n` and nothing else (subject p.14).

- [ ] 7.1 Decide where printing happens. Think about the **checker bonus**: it must run the same operations **without printing**. How could you separate "do the operation" from "print its name"?
- [ ] 7.2 `ss` must print `ss` **once**, not `sa` + `sb`. Same for `rr` and `rrr`.
- [ ] 7.3 Use only allowed functions: `write` or your `ft_printf`.

Later (for `--bench`): the 11 counters and the total can be updated in the same place where you print. Think about this now so you do not rewrite later.

Done when: a manual sequence prints exactly the expected lines, with no extra space or line.

---

## 8. Test: replay the subject example (p.13)

Start: `a = 2 1 3 6 5 8` (top first), `b` empty.

| Step | Operations | a (top → bottom) | b (top → bottom) |
|---|---|---|---|
| start | | 2 1 3 6 5 8 | |
| 1 | `sa` | 1 2 3 6 5 8 | |
| 2 | `pb pb pb` | 6 5 8 | 3 2 1 |
| 3 | `ra rb` | 5 8 6 | 2 1 3 |
| 4 | `rra rrb` | 6 5 8 | 3 2 1 |
| 5 | `sa` | 5 6 8 | 3 2 1 |
| 6 | `pa pa pa` | 1 2 3 5 6 8 | |

The subject counts 12 operations here (`ra` and `rb` counted separately).

- [ ] 8.1 Write a small test `main` (not submitted) that applies these steps and prints both stacks after each step.
- [ ] 8.2 Compare with the table above.
- [ ] 8.3 Run with `valgrind` or `-fsanitize=address`: no leak, no invalid access.
- [ ] 8.4 Check the Norm and the flags `-Wall -Wextra -Werror`.

Done when: every row of the table matches and there is no leak.

---

## Checklist before moving to the algorithms

- [ ] No global variables
- [ ] Every operation tested on 0, 1, 2, 3 nodes
- [ ] Forward and backward walks always agree
- [ ] No `malloc` inside the operations
- [ ] `ss`, `rr`, `rrr` print once
- [ ] Subject example reproduced

# Push_swap — Progress Tracker

## Operations

- [x] **1. Container struct**
- [x] **2. Helpers**
  - [x] `stacksize`
  - [x] `stacklast`

- [ ] **3. Swap**
  - [x] 3.1–3.3 Core swap — 41 edge-case tests passed
  - [x] 3.4 `sa`
  - [ ] 3.4 `sb` — NEXT
  - [ ] 3.5 `ss`

- [ ] **4. Push**
- [ ] **5. Rotate**
- [ ] **6. Reverse rotate**
- [ ] **7. Output**
- [ ] **8. Testing**

