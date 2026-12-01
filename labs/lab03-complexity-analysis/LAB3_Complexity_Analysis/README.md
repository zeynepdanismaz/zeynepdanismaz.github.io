# 🚀 Lab Assignment 3 — Complexity Analysis

Welcome to **Lab 3**!
You will solve **one problem with three different algorithms** — O(n³), O(n²) and O(n) — then build the tools to **measure and compare their running times** ⏱️.

Everything is implemented in a single file, `MainProgram.cpp` (a starter version with stubs is provided). The other files are part of the testing & build system.
⚠️ **Do not edit any other files** — your grade depends on this!

---

## 📂 Project Structure

```text
.
├── README.md              # This file
├── Makefile               # Builds & runs tests (don't touch)
├── functions.hpp          # Function prototypes you must implement (don't touch)
├── catch_amalgamated.hpp  # Catch2 testing library (don't touch)
├── catch_amalgamated.cpp  # Catch2 testing library (don't touch)
├── test_lab3.cpp          # Automated tests (don't touch)
├── grade.sh               # Per-question grading script (don't touch)
├── ANALYSIS.md            # ← ✍️ Your benchmark results & answers (not auto-graded)
└── MainProgram.cpp        # ← ✍️ YOU WRITE THIS FILE (functions + your own main())
```

---

## 🧩 The Problem: Maximum Subarray Sum

Given an array `arr[0..n-1]` of integers (`n >= 1`), find the **largest sum of a non-empty contiguous subarray** `arr[i..j]`.

```text
arr = { -2, 1, -3, 4, -1, 2, 1, -5, 4 }   →   6      (4 + -1 + 2 + 1)
arr = { -3, -7, -1, -4 }                  →  -1      (the subarray must be non-empty!)
```

All three algorithms return a `long long` and must give the **same answer**. Use `long long` for every running sum — with large inputs the answer does not fit in an `int`.

### 🔢 Counting steps

Every algorithm receives a parameter `long long& steps`. The caller sets it to `0` before calling. **Add 1 to `steps` every time you add an array element to a running sum** — i.e. once per execution of your innermost loop body. The tests check the exact counts, so your loops must have the structure described below:

| Question | Algorithm | Required `steps` for input size n |
|---|---|---|
| Q1 | Brute force, 3 loops | n(n+1)(n+2)/6 → **Θ(n³)** |
| Q2 | Running sum, 2 loops | n(n+1)/2 → **Θ(n²)** |
| Q3 | Kadane, 1 loop | n (or n−1 if you handle `arr[0]` before the loop) → **Θ(n)** |

> 💡 *Why these formulas?* Q2's inner loop runs n + (n−1) + … + 1 times. Work out Q1's sum yourself in `ANALYSIS.md`!

---

## 🧑‍💻 Your Tasks (4 × 25 points)

### Q1 — `long long maxSubarrayCubic(const int arr[], int n, long long& steps)` — O(n³)
For every pair `(i, j)` with `0 <= i <= j < n`, compute the sum of `arr[i..j]` **from scratch** with a third loop `k = i..j`, and keep the best. `steps++` inside the `k` loop.

### Q2 — `long long maxSubarrayQuadratic(const int arr[], int n, long long& steps)` — O(n²)
Notice that `sum(i..j) = sum(i..j-1) + arr[j]`. For every start `i`, extend `j = i..n-1` while keeping a **running sum** — no third loop. `steps++` inside the `j` loop.

### Q3 — `long long maxSubarrayLinear(const int arr[], int n, long long& steps)` — O(n)
**Kadane's algorithm**: scan the array once, keeping `current` = the best sum of a subarray that **ends at position i**:
* if `current` (ending at i−1) is positive, extend it: `current += arr[i]`
* otherwise start fresh: `current = arr[i]`

The answer is the largest `current` seen. `steps++` once per element. Tested with **n = 1,000,000** — only a linear algorithm finishes in time.

### Q4 — Empirical complexity analysis (all three parts must pass)

```cpp
using MaxSubarrayFn = long long (*)(const int arr[], int n, long long& steps);
```

**Q4a — `double timeAlgorithmMs(MaxSubarrayFn alg, const int arr[], int n, int repeats)`**
Call `alg(arr, n, steps)` exactly `repeats` times and return the **average time of one call in milliseconds**. Use `std::chrono::steady_clock`:

```cpp
auto start = std::chrono::steady_clock::now();
// ... work ...
auto end = std::chrono::steady_clock::now();
std::chrono::duration<double, std::milli> elapsed = end - start;   // elapsed.count() is in ms
```

**Q4b — `double estimateExponent(int n1, double t1, int n2, double t2)`**
If `T(n) ≈ c·nᵏ`, then `t2 / t1 = (n2 / n1)ᵏ`, so

```text
k = log(t2 / t1) / log(n2 / n1)
```

⚠️ `n2 / n1` with two `int`s is **integer division** — convert to `double` first.

**Q4c — `std::string bigOFromExponent(double k)`**
Round `k` to the nearest integer `r` (`std::lround`), then return `"O(1)"` if `r <= 0`, `"O(n)"` if `r == 1`, otherwise `"O(n^r)"` — e.g. `"O(n^2)"`, `"O(n^3)"`, `"O(n^4)"`.

---

## ▶️ Your `main()` — see your results in class (not graded)

`MainProgram.cpp` ends with a ready-made `main()`. Build and run it with:

```bash
make run
```

It (1) runs all three algorithms on the example array and prints their answers and step counts, (2) times each algorithm while doubling `n`, using **your** `timeAlgorithmMs`, `estimateExponent` and `bigOFromExponent`, and (3) compares all three on the same array.

**Your `main()` is never executed by the autograder.** When the tests are built, the Makefile compiles your file with `-Dmain=student_main`, which renames `main` so it does not clash with the test framework's own `main`. So you can change `main()` freely — try your own arrays, other sizes, extra `printf`s — without affecting your grade. (Do keep your file compiling, though: a compile error anywhere means 0 for every question.)

Example output:

```text
Q2  quadratic  O(n^2)
           n  avg time (ms)            steps   t/t_prev  k est.    Big-O
        1000         0.3021           500500          -       -        -
        2000         1.2343          2001000       4.09    2.03   O(n^2)
        4000         4.9411          8002000       4.00    2.00   O(n^2)
...
```

Copy the output of `make run` into **`ANALYSIS.md`** and answer the questions there.

---

## 🧪 How It Will Be Tested

* The tests are written using [Catch2](https://github.com/catchorg/Catch2), one `TEST_CASE` per question, tagged `[q1]` … `[q4]`.
* Each question checks **correctness** (normal cases, all-negative arrays, single elements, large random arrays) **and** the exact **step count**.
* Each question must finish within **5 seconds** (a correct solution needs only a few milliseconds). A wrong complexity → `TIME` / `FAIL`.
* When you submit (push), **Classroom 50** grades your repository on GitHub: it builds the tests with the instructor's copies of all files — **only your `MainProgram.cpp` is taken from your repository** — and runs the four questions. Your score appears as a **Release** in your repository a few seconds later.

### Build & run locally

```bash
make            # cleans, builds, and runs ALL tests
make test       # builds (if needed) and runs ALL tests
make test-q1    # only Q1   (also: test-q2, test-q3, test-q4)
make grade      # per-question PASS/FAIL and score out of 100
make run        # runs YOUR main(): results + runtime comparison
make clean      # removes build artifacts
```

> The first build takes ~10 seconds (compiling Catch2). Later builds reuse `catch_amalgamated.o` and are almost instant.

A passing `make grade` prints:

```text
==================== LAB 3 — Per-question grading ====================
q1   : PASS (25 pts)  maxSubarrayCubic   O(n^3)
q2   : PASS (25 pts)  maxSubarrayQuadratic O(n^2)
q3   : PASS (25 pts)  maxSubarrayLinear  O(n)
q4   : PASS (25 pts)  timing & Big-O analysis
-------------------------------------------------------------------
Total: 100 / 100
```

---

## ⚠️ Rules & Grading

* ✅ **Only edit `MainProgram.cpp`** (and fill in `ANALYSIS.md`).
* ❌ **Do not modify**: `Makefile`, `functions.hpp`, `test_lab3.cpp`, `grade.sh`, `.github/`, `.classroom50.yaml`, or any `catch_*.cpp/.hpp` files. (Grading uses the instructor's copies anyway, so changing them only breaks your local build.)
* 🔍 Your submission is automatically tested — **25 points per question**, partial credit per question.
* Each function must use the algorithm its question asks for. Faking the step count (e.g. computing the formula instead of counting) or submitting the same algorithm three times will be checked manually and earns **zero** for those questions.
* Changing other files can result in **zero points**.

---

<p align="center">
  <sub>
    🎓 <strong>Bahçeşehir University</strong> — CMP2003 Data Structures &amp; Algorithms (C++) · 2026–2027<br>
    Prepared by <strong>Ismail Taha Samed ÖZKAN</strong>
  </sub>
</p>
