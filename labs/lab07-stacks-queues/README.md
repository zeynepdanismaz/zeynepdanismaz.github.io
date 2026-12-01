# 🚀 Lab Assignment 7 — Stacks and Queues

Welcome to **Lab 7**!
You will write the **most important operations** of the two classic "restricted lists", each in both of its usual implementations, and then use a stack to solve a real problem.

| | Stack | Queue |
|---|---|---|
| Rule | **LIFO**: Last In, First Out | **FIFO**: First In, First Out |
| Real life | a pile of plates | a line at the cashier |
| Add | `push` (on top) | `addQueue` / enqueue (at the rear) |
| Remove | `pop` (from the top) | `deleteQueue` / dequeue (from the front) |
| Look | `top` | `front`, `back` |
| Every operation is | **O(1)** | **O(1)** |

Everything happens in **one file**, `MainProgram.cpp`. There are **7 questions of about 10 minutes each**: do them in order. The other files are part of the grading system.
⚠️ **Do not edit any other files** — your grade depends on this!

---

## 📂 Project Structure

```text
.
├── README.md          # This file
├── Makefile           # Builds & runs your program (don't touch)
└── MainProgram.cpp    # ← ✍️ YOU WRITE THIS FILE
```

---

## 🧑‍💻 Your Tasks (7 questions, 100 points)

Each class is already declared, and its constructor, destructor, `initialize…`, `isEmpty…` and `isFull…` are given. Look for the `// TODO` markers.

### ✅ Error rules (checked by the tests)

| Situation | What your code must do |
|---|---|
| `push` / `addQueue` on a **full** array structure | print a message to `cerr`, change **nothing** |
| `pop` / `deleteQueue` on an **empty** structure | print a message to `cerr`, change **nothing**, don't crash |
| `top` / `front` / `back` on an **empty** structure | `assert(...)`: there is no value to return |
| removing a node (linked versions) | `delete` it (no memory leaks) |

---

### 🥞 Part A — Array stack `stackType`

```text
push 10, 20, 30:     list: [10][20][30][  ][  ]       stackTop = 3
                                    ▲
                           top = list[stackTop - 1]
```

`stackTop` is the **number of elements**, which is also the index of the **next free slot**.

#### Q1 — `push(newItem)` · 10 pts
Store the item in the next free slot and grow the stack. Full → error message, no change.

#### Q2 — `top()` and `pop()` · 15 pts
* `top()`: return the top element **without removing it**. Empty → `assert`.
* `pop()`: remove the top element. Empty → error message, no change.

> 💡 An array stack doesn't really "erase" anything: moving `stackTop` is enough.

---

### 🔗 Part B — Linked stack `linkedStackType`

```text
push 10, 20, 30:   stackTop ──► [30] ──► [20] ──► [10] ──► nullptr
```

#### Q3 — `push`, `top`, `pop` · 15 pts
* `push`: new node **in front of** `stackTop`. A linked stack is never full.
* `top`: value of the top node. Empty → `assert`.
* `pop`: unlink the top node and **`delete`** it. Empty → error message, no crash.

---

### 🔄 Part C — Circular array queue `queueType`

```text
maxQueueSize = 5:
  list: [60][20][30][40][50]      queueFront = 1, queueRear = 0, count = 5
          ▲   ▲
       rear   front                (the rear WRAPPED AROUND to index 0)
```

* `queueFront`: index of the first element. `queueRear`: index of the last element. `count`: number of elements.
* The array is a **circle**. The next index is always `(index + 1) % maxQueueSize`.
* An empty queue starts with `queueFront = 0`, `queueRear = maxQueueSize - 1` (given), so the first item lands at index 0.

#### Q4 — `addQueue(newItem)` (enqueue) · 15 pts
Move `queueRear` one step forward **on the circle**, store the item there, update `count`. Full → error message, no change.

#### Q5 — `front()`, `back()`, `deleteQueue()` (dequeue) · 15 pts
* `front()` / `back()`: the first / last element. Empty → `assert`.
* `deleteQueue()`: move `queueFront` one step forward **on the circle**, update `count`. Empty → error message, no change.

> ⚠️ Forgetting `% maxQueueSize` works until the queue reaches the end of the array — then it breaks. The tests check exactly that.

---

### 🔗 Part D — Linked queue `linkedQueueType`

```text
queueFront ──► [10] ──► [20] ──► [30] ──► nullptr
                                  ▲
                              queueRear
```

#### Q6 — `addQueue` and `deleteQueue` · 15 pts
* `addQueue`: new node **after** `queueRear`. Empty queue → the new node is `queueFront` **and** `queueRear`.
* `deleteQueue`: unlink the **front** node and `delete` it. If the queue becomes empty, set **`queueRear = nullptr`** too! Empty → error message, no crash.

---

### 🧩 Part E — Application

#### Q7 — `bool isBalanced(const string& text)` · 15 pts
Return `true` if every bracket `( ) [ ] { }` is closed by its partner, in the right order. Ignore all other characters.

| Input | Result | Why |
|---|---|---|
| `{[()()]}` | `true` | |
| `if (a[i]) { x(); }` | `true` | other characters are ignored |
| `([)]` | `false` | wrong order |
| `(()` | `false` | not closed |
| `())` | `false` | nothing to close |

> 💡 Push every **opening** bracket. On a **closing** bracket, the top must be its partner: pop it. At the end, the stack must be **empty**.
> Use your `linkedStackType<char>`: the tests use 10,000 nested brackets, which overflows a 100-slot array stack.

---

## ▶️ Run Your Program

```bash
make run      # builds and runs YOUR main()
make clean    # removes build files
```

(No `make`? `g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main`)

`main()` tries every question. Unfinished ones print `... not implemented yet`. **Add your own tests to `main()`**: the official tests never run it.

The official tests are **hidden**: they run on GitHub every time you push, and your score appears under **Releases**.

A finished solution prints:

```text
=== Q1-Q2: array stack ===
pushed 10 20 30, size = 3
top = 30
after pop, top = 20

=== Q3: linked stack ===
pop order (LIFO): c b a

=== Q4-Q5: circular queue ===
front / back = 1 / 3
after delete + add 4: front / back = 2 / 4
dequeue order (FIFO): 2 3 4

=== Q6: linked queue ===
dequeue order (FIFO): 5 6 7
after emptying + add 8: front / back = 8 / 8

=== Q7: isBalanced ===
true   {[()()]}
true   if (a[i]) { x(); }
false  ([)]
false  (()
false  ())
```

---

## 🧪 How It Will Be Tested

* When you **push**, Classroom 50 builds your `MainProgram.cpp` with the instructor's hidden tests and runs **27 checks**.
* The tests fill the stacks and queues **directly**, without your `push` / `addQueue`. So, for example, a bug in Q1 never costs points in Q2. (Only Q7 uses your stack, as intended.)
* The checks look inside your structures: `stackTop`, `queueFront`, `queueRear`, `count` and the links must be exactly right.
* A crash or an infinite loop only fails the check where it happens.
* Your score appears under **Releases** in your repository a minute after you push.

### 💯 Grading breakdown

| Q | Operation | Checks | Points |
|---|-----------|:------:|:------:|
| 1 | array stack `push` | 3 | 10 |
| 2 | array stack `top`, `pop` | 4 | 15 |
| 3 | linked stack `push`, `top`, `pop` | 5 | 15 |
| 4 | circular queue `addQueue` | 3 | 15 |
| 5 | circular queue `front`, `back`, `deleteQueue` | 5 | 15 |
| 6 | linked queue `addQueue`, `deleteQueue` | 4 | 15 |
| 7 | `isBalanced` | 3 | 15 |
| | **Total** | **27** | **100** |

---

## ⚠️ Rules & Grading

* ✅ **Only edit `MainProgram.cpp`**: the `TODO` functions, plus `main()` for your own experiments.
* ❌ **Do not modify**: `Makefile`, `.github/`, `.classroom50.yaml`, or rename `MainProgram.cpp`. Grading uses the instructor's copies anyway.
* 🚫 **No `std::stack`, `std::queue`, `std::vector`** or other STL containers in your solution.
* 🧹 Your code must compile with **no warnings** (`-Wall`) using **C++17**.
* 🔍 Partial credit is given per check.

---

<p align="center">
  <sub>
    🎓 <strong>Bahçeşehir University</strong> — CMP2003 Data Structures &amp; Algorithms (C++) · 2026–2027<br>
    Prepared by <strong>Ismail Taha Samed ÖZKAN</strong>
  </sub>
</p>
