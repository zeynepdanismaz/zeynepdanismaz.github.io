# 🚀 Lab Assignment 9 — Sorting

Welcome to **Lab 9**!
You will write **two simple sorts** and the **key step of two fast sorts**, then watch how much faster the fast ones are on 20,000 numbers.

| Algorithm | How it works | Best | Worst |
|---|---|---|---|
| Selection sort | find the smallest item, swap it to the front, repeat | **O(n²)** | **O(n²)** |
| Insertion sort | take the next item and slide it left into the sorted part | **O(n)** | **O(n²)** |
| Merge sort | sort both halves, then **merge** them | **O(n log n)** | **O(n log n)** |
| Quick sort | **partition** around a pivot, then sort both sides | **O(n log n)** | **O(n²)** |

Everything happens in **one file**, `MainProgram.cpp`. There are **4 questions, about 45 minutes in total**: do them in order. The other files are part of the grading system.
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

## 🧑‍💻 Your Tasks (4 questions, 100 points)

`swapItems` and `printList` are given. So are the **recursive parts** of merge sort and quick sort (`mergeSort`, `quickSort`): they call **your** `merge` and **your** `partition`. Look for the `// TODO` markers. **Every TODO has a full description above it**: what the function does, a worked example, the steps, the special cases and the cost. Read it slowly, then write the code.

### 📏 Rules (checked by the tests)

| Rule | |
|---|---|
| Every sort | puts the numbers in **ascending** order (smallest first), **in place** |
| Stay inside the array | only `list[0]` … `list[length - 1]` (for `merge` / `partition`: `list[first]` … `list[last]`). The tests put "trap" values around the arrays |
| Extra array | only in `merge` (`new int[...]` and `delete[]`). Q1, Q2, Q4 need none |
| Not allowed | `std::sort`, `std::vector`, `std::swap`, `std::merge`, `std::partition`, … (use the given `swapItems`) |

### Part A — Simple sorts (18 min)

#### Q1 — `selectionSort` (8 min, 20 pts)

The left part is sorted, the right part is not. Each pass **selects** the smallest item of the unsorted part and swaps it to the front of the unsorted part.

```text
list = [29, 10, 14, 37, 13]        ( | = end of sorted part)
pass 0: smallest is 10  ->  10 | 29  14  37  13
pass 1: smallest is 13  ->  10  13 | 14  37  29
pass 2: smallest is 14  ->  10  13  14 | 37  29
pass 3: smallest is 29  ->  10  13  14  29 | 37      (done: 4 passes)
```

#### Q2 — `insertionSort` (10 min, 20 pts)

Like sorting a hand of cards: take the next item (the **key**), slide every bigger item of the sorted part one place to the right, drop the key into the gap.

```text
list = [5, 2, 4, 1, 3]
i = 1: key 2  ->  2  5 | 4  1  3
i = 2: key 4  ->  2  4  5 | 1  3
i = 3: key 1  ->  1  2  4  5 | 3
i = 4: key 3  ->  1  2  3  4  5
```

* Test `j >= 0` **before** `list[j]`, or you read `list[-1]`.
* Use `>` (not `>=`): an item equal to the key must not slide.
* On a sorted list the `while` loop never runs: **O(n)**.

### Part B — Fast sorts (27 min)

#### Q3 — `merge` (15 min, 30 pts)

`mergeSort` (given) splits the list in halves, sorts each half and calls **your** `merge(list, first, mid, last)`. The parts `list[first..mid]` and `list[mid+1..last]` are already sorted: merge them into one sorted part with a **temporary array**.

```text
first = 0, mid = 2, last = 5        list = [ 2  8 15 |  3  9 20 ]
2 vs 3 -> 2    8 vs 3 -> 3    8 vs 9 -> 8    15 vs 9 -> 9    15 vs 20 -> 15
left half finished: copy what is left of the right half (20)
temp = [2 3 8 9 15 20]   ->  copy back to list[first], list[first + 1], ...
```

* Do not forget the items **left over** when one half finishes first.
* Copy back to `list[first + k]`, not `list[k]`. Items outside `first..last` must not change.
* `delete[] temp` at the end.

#### Q4 — `partition` (12 min, 30 pts)

`quickSort` (given) calls **your** `partition(list, first, last)`. The pivot is the **last** item. Afterwards everything left of the pivot is `<=` pivot, everything right of it is `>`, the pivot is at its final place, and you **return its index**. Follow **exactly** these steps (the tests compare the whole array):

```text
pivot = list[last];  i = first - 1
for j = first ... last - 1:   if list[j] <= pivot:  i++,  swapItems(list, i, j)
swapItems(list, i + 1, last);   return i + 1
```

```text
list = [8, 3, 9, 1, 7, 5]   pivot = 5
j = 1: 3 <= 5  ->  3  8  9  1  7 |5|        j = 3: 1 <= 5  ->  3  1  9  8  7 |5|
end: swap list[i + 1] and the pivot  ->  3  1 |5| 8  7  9      returns 2
```

> 💡 Run `make run`: on 20,000 random numbers, selection and insertion sort need about **a tenth of a second** each. Merge sort and quick sort need **a few milliseconds**, and with 200,000 numbers selection sort would need about 15 seconds while merge sort still needs a few hundredths of a second.

---

## ▶️ Run Your Program

```bash
make run      # builds and runs YOUR main()
make clean    # removes build files
```

(No `make`? `g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main`)

`main()` tries every question. Unfinished ones print `... not implemented yet`. **Add your own tests to `main()`**: the official tests never run it.

The official tests are **hidden**: they run on GitHub every time you push, and your score appears under **Releases**.

A finished solution prints (the times will differ on your computer):

```text
=== Q1-Q2: simple sorts on a small list ===
selectionSort
  before: {29, 10, 14, 37, 13, 5, 22, 10}
  after : {5, 10, 10, 13, 14, 22, 29, 37}
insertionSort
  before: {29, 10, 14, 37, 13, 5, 22, 10}
  after : {5, 10, 10, 13, 14, 22, 29, 37}

=== Q3: merge two sorted halves ===
before (halves {2, 8, 15} and {3, 9, 20}): {2, 8, 15, 3, 9, 20}
after merge(a, 0, 2, 5)                  : {2, 3, 8, 9, 15, 20}
mergeSort of {29, 10, 14, 37, 13, 5, 22, 10}: {5, 10, 10, 13, 14, 22, 29, 37}

=== Q4: partition around the last item ===
before (pivot = 5): {8, 3, 9, 1, 7, 5}
after partition   : {3, 1, 5, 8, 7, 9}
the pivot is at index 2
quickSort of {29, 10, 14, 37, 13, 5, 22, 10}: {5, 10, 10, 13, 14, 22, 29, 37}

=== Speed: 20000 random numbers (your times will differ) ===
  selectionSort: 176 ms   (sorted: yes)
  insertionSort: 116 ms   (sorted: yes)
  mergeSort    : 2 ms   (sorted: yes)
  quickSort    : 1 ms   (sorted: yes)

=== DONE ===  (push to GitHub to see your score)
```

---

## 🧪 How It Will Be Tested

* When you **push**, Classroom 50 builds your `MainProgram.cpp` with the instructor's hidden tests and runs **20 checks**.
* `merge` and `partition` are tested **directly** on prepared arrays, without your other functions. So a bug in Q3 never costs points in Q4.
* Every array sits between "trap" values: reading or writing outside it is caught. Sorted results are compared with the correct answer, and `partition` is compared **exactly** (array and returned index).
* Q2 also checks that insertion sort is **fast on sorted and nearly sorted data** (200,000 numbers).
* A crash or an infinite loop only fails the check where it happens.
* Your score appears under **Releases** in your repository a minute after you push.

### 💯 Grading breakdown

| Q | Function | Checks | Points |
|---|----------|:------:|:------:|
| 1 | `selectionSort` | 4 | 20 |
| 2 | `insertionSort` | 5 | 20 |
| 3 | `merge` | 5 | 30 |
| 4 | `partition` | 6 | 30 |
| | **Total** | **20** | **100** |

---

## ⚠️ Rules & Grading

* ✅ **Only edit `MainProgram.cpp`**: the `TODO` functions, plus `main()` for your own experiments.
* ❌ **Do not modify**: `Makefile`, `.github/`, `.classroom50.yaml`, or rename `MainProgram.cpp`. Grading uses the instructor's copies anyway.
* 🚫 **No STL containers or algorithms** in your solution.
* 🧹 Your code must compile with **no warnings** (`-Wall`) using **C++17**.
* 🔍 Partial credit is given per check.

---
