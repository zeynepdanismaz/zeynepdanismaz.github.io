# 🚀 Lab Assignment 5 — Linked List

Welcome to **Lab 5**!
The `linkedListType` class can already search, print and delete a value. **Everything else is yours**: all the insert operations, removing by position, removing many nodes in one pass, the deep copy (`operator=`), and reversing the list in place. That makes 6 tasks of pure pointer work.

Everything happens in **one file**, `MainProgram.cpp`. The other files are part of the grading system.
⚠️ **Do not edit any other files** — your grade depends on this!

You will learn to:

* 🔗 Change links safely with `prev` / `current` / `next` pointers
* 📌 Keep `first`, `last` and `count` correct in **every** case
* 🧹 Free every node you remove (no memory leaks)
* 📋 Write a correct **deep copy** (copy constructor + `operator=`)
* ⚡ Write **O(n)** list algorithms that work on 1,000,000 nodes

---

## 📂 Project Structure

```text
.
├── README.md          # This file
├── Makefile           # Builds & runs your program / grade (don't touch)
├── autograder.cpp     # Automated tests (don't touch)
└── MainProgram.cpp    # ← ✍️ YOU WRITE THIS FILE
```

---

## 🧱 The List

```text
 first                                   last
   │                                       │
   ▼                                       ▼
 [10 | ●]──►[20 | ●]──►[30 | ●]──►[40 | nullptr]          count = 4
  info link
```

```cpp
template <class Type>
struct nodeType {
    Type info;
    nodeType<Type>* link;
};
```

Already working (read them, they are good examples): constructor, copy constructor (it calls your `copyList`), destructor, `initializeList`, `isEmptyList`, `length`, `print`, `destroyList`, `front`, `back`, `search`, `deleteNode`.

### ✅ The rules (checked in EVERY test)

1. **Empty list** → `first == nullptr`, `last == nullptr`, `count == 0`.
2. **Non-empty list** → `last` points to the final node, and `last->link == nullptr`.
3. `count` always equals the real number of nodes.
4. Every node you remove is `delete`d.

> 💡 Most lost points in this lab come from **forgetting to update `last`**. Every time you remove or move the final node, ask yourself: *"where does `last` point now?"*

---

## 🧑‍💻 Your Tasks (6 tasks, 100 points)

Open `MainProgram.cpp` and look for the `// TODO` markers. Do them **in order**: everything in `main()` builds its lists with `insertLast`, so **Task 1 comes first**. **Draw boxes and arrows on paper first!**

### Task 1 — `insertFirst(const Type&)` and `insertLast(const Type&)` · 15 pts
Create a new node and make it the **first** / the **last** node.

* `{20, 30}.insertFirst(10)` → `{10, 20, 30}`
* `{10, 20}.insertLast(30)` → `{10, 20, 30}`
* Inserting into an **empty** list: the new node is both `first` **and** `last`.
* `insertLast` must use `last` and be **O(1)**. Walking to the end every time fails the 200,000-insert test.

### Task 2 — `void insertAt(int index, const Type& newItem)` · 15 pts
Insert a new node so that it ends up at position `index` (0 = new first node, `count` = new last node).

* `{10, 20, 30}.insertAt(1, 99)` → `{10, 99, 20, 30}`
* `{10, 20, 30}.insertAt(3, 99)` → `{10, 20, 30, 99}`
* If `index < 0` or `index > count`: print an error to `cerr`, change nothing.

> 💡 `index == 0` and `index == count` are special: your `insertFirst()` / `insertLast()` from Task 1 already handle them. For the middle, walk to the node **before** `index` and link the new node in **in the right order** (new node first, then `prev`).

### Task 3 — `void removeAt(int index)` · 20 pts
Remove and delete the node at position `index` (0 = first node).

* `{10, 20, 30, 40}.removeAt(1)` → `{10, 30, 40}`
* Removing the **first** node changes `first`; removing the **last** node changes `last`; removing the **only** node empties the list.
* If `index < 0` or `index >= count`: print an error to `cerr`, change nothing.

> 💡 To unlink a node you need the node **before** it. Walk to position `index - 1`.

### Task 4 — `int removeAll(const Type& item)` · 20 pts
Remove and delete **every** node whose `info == item`, in **one pass** (O(n)). Keep the order of the other nodes. Return how many nodes were removed.

* `{7, 5, 7, 7, 3, 7}.removeAll(7)` → `{5, 3}`, returns `4`
* The item can be at the front (many times!), at the end, or everywhere.

> ⚠️ Calling `deleteNode()` in a loop is O(n²): it restarts from `first` every time and fails the 200,000-node test. After removing a node, **don't move forward** — the new next node may match too.

### Task 5 — Deep copy: `copyList` and `operator=` · 15 pts
After `b = a;` (or `linkedListType<int> b(a);`), `b` must hold the same values in its **own new nodes**: changing `b` must never change `a`.

* **`copyList(otherList)`**: this list is empty when it's called. Append a **new** node for every node of `otherList`, same order. (`insertLast` helps.) The given copy constructor calls it.
* **`operator=`**:
    1. `a = a;` must leave `a` unchanged. Check `this != &otherList`!
    2. `delete` the nodes this list had before (otherwise: memory leak).
    3. Copy `otherList` (use `copyList`).
    4. `return *this;` so that `c = b = a;` works.

> ⚠️ `first = otherList.first;` is a **shallow** copy: both lists would own the same nodes and delete them twice.

### Task 6 — `void reverse()` · 15 pts
Reverse the list **in place**: only the links change.

* `{1, 2, 3, 4}` → `{4, 3, 2, 1}`
* **No `new`, no `delete`, no copying values**, and **no recursion** (a 1,000,000-node list would overflow the stack).
* `first` and `last` swap roles.

> 💡 Use three pointers: `prev`, `current`, `next`. In each step, turn one arrow around.

---

## ▶️ Run Your Program

`MainProgram.cpp` works **from the very first minute**:

```bash
make run      # builds and runs YOUR main()
make grade    # runs the official tests: every check + your score out of 100
make clean    # removes build files
```

(No `make`? `g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main`)

The `main()` at the bottom of the file tries every task. Unfinished tasks print `... not implemented yet`. **Add your own tests to `main()`** — the autograder never runs it.

A finished solution prints:

```text
=== Task 1: insertFirst / insertLast ===
20, 30, then 10 : { 10 20 30 }  (size 3)
front / back    : 10 / 30

=== Task 2: insertAt ===
before          : { 10 20 30 }  (size 3)
insertAt(1, 99) : { 10 99 20 30 }  (size 4)
insertAt(0, 5)  : { 5 10 99 20 30 }  (size 5)
insertAt(5, 77) : { 5 10 99 20 30 77 }  (size 6)
back()          : 77

=== Task 3: removeAt ===
before          : { 10 20 30 40 }  (size 4)
removeAt(1)     : { 10 30 40 }  (size 3)
removeAt(2)     : { 10 30 }  (size 2)
insertLast(99)  : { 10 30 99 }  (size 3)

=== Task 4: removeAll ===
before          : { 7 5 7 7 3 7 }  (size 6)
removeAll(7)    : { 5 3 }  (size 2)
removed         : 4

=== Task 5: deep copy ===
original        : { 1 2 3 }  (size 3)
copy1 + 4       : { 1 2 3 4 }  (size 4)
0 + copy2       : { 0 1 2 3 }  (size 4)

=== Task 6: reverse ===
before          : { 1 2 3 4 5 }  (size 5)
reverse()       : { 5 4 3 2 1 }  (size 5)
front / back    : 5 / 1
```

---

## 🧪 How It Will Be Tested

* When you **push**, Classroom 50 builds your `MainProgram.cpp` with the instructor's copy of `autograder.cpp` (your copy is ignored) and runs **29 checks**.
* Every check also verifies the **structure** of your list: `first`, `last`, `count`, and `last->link == nullptr`.
* **Memory** checks count the nodes that exist, so leaks and extra copies are caught.
* **Speed** checks use lists of up to 1,000,000 nodes with a 3-second limit: O(n²) or recursive solutions fail them.
* A crash, an infinite loop or a cycle in your links only fails the check where it happens.
* Your score appears under **Releases** in your repository a minute after you push.

Run `make grade` to see exactly what the autograder will give you:

```text
Task 3 - removeAt()   (20 pts)
  [PASS]  5/5   remove from the middle
  [PASS]  4/4   remove the first / the only node
  [FAIL]  0/5   remove the last node (last is updated)
         -> last does not point to the final node of the list (after removing the last node)
...
  TOTAL: 92 / 100
```

### 💯 Grading breakdown

| Task | Function | Checks | Points |
|------|----------|:------:|:------:|
| 1 | `insertFirst()` / `insertLast()` | 4 | 15 |
| 2 | `insertAt()` | 4 | 15 |
| 3 | `removeAt()` | 5 | 20 |
| 4 | `removeAll()` | 6 | 20 |
| 5 | deep copy: `copyList()` / `operator=` | 5 | 15 |
| 6 | `reverse()` | 5 | 15 |
| | **Total** | **29** | **100** |

> The tests build their lists **without** your `insertFirst` / `insertLast`, so a bug in Task 1 never costs points in Tasks 3, 4 and 6. (Tasks 2 and 5 may call them, which is fine.)

### 🔍 What the checks look for

| Function | Things to get right |
|----------|---------------------|
| `insertFirst` / `insertLast` | empty list (`first` **and** `last` set) · order · mixing both · **O(1) insertLast** |
| `insertAt` | middle · index 0 / empty list · **index `count` (update `last`)** · invalid index |
| `removeAt` | middle · first / only node · **last node (update `last`)** · invalid index · removed nodes deleted |
| `removeAll` | order kept · runs at the front · **runs at the end (update `last`)** · all / none / empty · no leaks · **one O(n) pass** |
| deep copy | copy constructor makes **new nodes** · `b = a` independent of `a` · old nodes of `b` deleted · `a = a` · returns `*this` · empty list |
| `reverse` | values reversed · empty / 1 / 2 nodes · **same nodes, links only** · reverse twice · **1,000,000 nodes** |

---

## ⚠️ Rules & Grading

* ✅ **Only edit `MainProgram.cpp`**: the `TODO` functions, plus `main()` for your own experiments.
* ❌ **Do not modify**: `Makefile`, `autograder.cpp`, `.github/`, `.classroom50.yaml`, or rename `MainProgram.cpp`. Grading uses the instructor's copies anyway.
* 🚫 **No `std::vector`, `std::list` or other STL containers** in your solution.
* 🧹 Your code must compile with **no warnings** (`-Wall`) using **C++17**.
* 🔍 Partial credit is given per check.

---

<p align="center">
  <sub>
    🎓 <strong>Bahçeşehir University</strong> — CMP2003 Data Structures &amp; Algorithms (C++) · 2026–2027<br>
    Prepared by <strong>Ismail Taha Samed ÖZKAN</strong>
  </sub>
</p>
