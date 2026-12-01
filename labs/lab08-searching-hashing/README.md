# 🚀 Lab Assignment 8 — Searching and Hashing

Welcome to **Lab 8**!
You will write **three ways to search** a list and compare how many comparisons each one needs. Then you will build a **hash table** two ways, so a search jumps straight to the right place.

| Method | List must be | How it works | Cost |
|---|---|---|---|
| Sequential search | anything | look at every element in turn | **O(n)** |
| Binary search | **sorted** | look in the middle, throw away half | **O(log n)** |
| Interpolation search | **sorted** | *guess* the position from the value | **O(log log n)** on evenly spread values |
| Hashing | — | compute the index: `key % HTSize` | **O(1)** on average |

Everything happens in **one file**, `MainProgram.cpp`. There are **7 questions, about 60 minutes in total**: do them in order. The other files are part of the grading system.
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

The classes, constructors, destructors, `hashFunction` and `print` are given. Look for the `// TODO` markers.

### 📏 Rules (checked by the tests)

| Rule | |
|---|---|
| Every search returns | the **index** of the item, or **-1** if it is not there |
| `comparisons` | start from **0**, add **1 every time you look at an element** (`list[i]`, `list[mid]`, `list[pos]`) |
| Hash table slot is free | it holds **-1** (the constant `EMPTY`); keys are always `>= 0` |
| `insert` of a key that is **already there**, or into a **full** table | print a message to `cerr`, change **nothing** |
| Not allowed | `std::vector`, `std::map`, `std::unordered_map`, `std::find`, `std::binary_search`, … |

### Part A — Searching (25 min)

#### Q1 — `seqSearch` (5 min, 10 pts)

Look at `list[0]`, `list[1]`, … until you find `item`.

```text
list: [7][3][9][4]   item = 9  ->  returns 2,  comparisons = 3
list: [7][3][9][4]   item = 5  ->  returns -1, comparisons = 4
```

#### Q2 — `binarySearch` (10 min, 15 pts)

The list is **sorted**. Look at the middle, `mid = (first + last) / 2`. If `list[mid] > item`, continue in the left half (`last = mid - 1`). If it is smaller, continue in the right half (`first = mid + 1`).

```text
list: [2][5][8][12][16][23][38]   item = 23
mid = 3 (12 < 23)  ->  mid = 5 (found)      returns 5, comparisons = 2
```

#### Q3 — `interpolationSearch` (10 min, 15 pts)

Like binary search, but instead of the middle it **guesses** where the item is, the way you open a dictionary near the end for a word starting with *w*:

```text
pos = low + (item - list[low]) * (high - low) / (list[high] - list[low])
```

* Loop while `low <= high` **and** `list[low] <= item <= list[high]`.
* If `list[low] == list[high]`, use `pos = low`: **never divide by 0!**

```text
list: [10][20][30][40][50][60][70]   item = 60
pos = 0 + (60 - 10) * 6 / (70 - 10) = 5   ->  found at once: comparisons = 1
```

> 💡 Run `make run`: on 1000 evenly spread numbers, sequential needs up to **1000** comparisons, binary **10**, interpolation **1**.

### Part B — Hashing (35 min)

`hashFunction(key) = key % HTSize` gives the slot. Two keys with the same slot cause a **collision**.

#### Q4 — `hashTable::insert` with linear probing (12 min, 20 pts)

If the slot is taken, try the next one: `(index + 1) % HTSize`. The `%` wraps around to slot 0.

```text
HTSize = 13, insert 18, 44, 31   (18 % 13 = 44 % 13 = 31 % 13 = 5)
index:  0   1   2   3   4   5   6   7   8 ...
table: -1  -1  -1  -1  -1  18  44  31  -1 ...
```

#### Q5 — `hashTable::search` with linear probing (8 min, 15 pts)

Follow the **same** probe sequence and return the **index** of the key, or -1.
* An **EMPTY** slot means the key is not there: stop.
* If the table is **full**, you never meet an EMPTY slot: stop after `HTSize` slots, or you loop forever!

#### Q6 — `chainHashTable::insert` with chaining (8 min, 15 pts)

Every slot holds a **linked list**. If the key is not in its list yet, put a **new node at the FRONT** of the list.

```text
HTSize = 7, insert 50, 85, 92   (all % 7 = 1)
[1]: 92 -> 85 -> 50 -> nullptr
```

#### Q7 — `chainHashTable::search` with chaining (7 min, 10 pts)

Walk **only one** list, `table[hashFunction(key)]`, and return `true` if the key is in it.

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
=== Q1-Q3: searching a sorted list of 1000 numbers ===
search 2997:
  sequential    -> index 999, 1000 comparisons
  binary        -> index 999, 10 comparisons
  interpolation -> index 999, 1 comparisons
search 1500:
  sequential    -> index 500, 501 comparisons
  binary        -> index 500, 9 comparisons
  interpolation -> index 500, 1 comparisons
search 1501:
  sequential    -> index -1, 1000 comparisons
  binary        -> index -1, 10 comparisons
  interpolation -> index -1, 1 comparisons

=== Q4-Q5: linear probing (HTSize = 13) ===
insert 18 (hash 5)
insert 41 (hash 2)
insert 22 (hash 9)
insert 44 (hash 5)
insert 59 (hash 7)
insert 32 (hash 6)
insert 31 (hash 5)
insert 73 (hash 8)
[0] -   [1] -   [2] 41   [3] -   [4] -   [5] 18   [6] 44   [7] 59   [8] 32   [9] 22   [10] 31   [11] 73   [12] -
search 31 -> index 10
search 99 -> index -1

=== Q6-Q7: chaining (HTSize = 7) ===
[0]: 700 -> nullptr
[1]: 92 -> 85 -> 50 -> nullptr
[2]: nullptr
[3]: 101 -> 73 -> nullptr
[4]: nullptr
[5]: nullptr
[6]: 76 -> nullptr
search 85 -> true
search 99 -> false
```

---

## 🧪 How It Will Be Tested

* When you **push**, Classroom 50 builds your `MainProgram.cpp` with the instructor's hidden tests and runs **22 checks**.
* The tests fill the hash tables **directly**, without your `insert`. So, for example, a bug in Q4 never costs points in Q5.
* The checks look inside your tables (`table`, `length`) and check the **comparisons** count of every search.
* A crash or an infinite loop only fails the check where it happens.
* Your score appears under **Releases** in your repository a minute after you push.

### 💯 Grading breakdown

| Q | Operation | Checks | Points |
|---|-----------|:------:|:------:|
| 1 | sequential search | 3 | 10 |
| 2 | binary search | 3 | 15 |
| 3 | interpolation search | 4 | 15 |
| 4 | linear probing `insert` | 4 | 20 |
| 5 | linear probing `search` | 3 | 15 |
| 6 | chaining `insert` | 3 | 15 |
| 7 | chaining `search` | 2 | 10 |
| | **Total** | **22** | **100** |

---

## ⚠️ Rules & Grading

* ✅ **Only edit `MainProgram.cpp`**: the `TODO` functions, plus `main()` for your own experiments.
* ❌ **Do not modify**: `Makefile`, `.github/`, `.classroom50.yaml`, or rename `MainProgram.cpp`. Grading uses the instructor's copies anyway.
* 🚫 **No STL containers or algorithms** in your solution.
* 🧹 Your code must compile with **no warnings** (`-Wall`) using **C++17**.
* 🔍 Partial credit is given per check.

---
