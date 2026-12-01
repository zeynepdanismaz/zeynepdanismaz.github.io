# Lab 3 — Analysis

> Not auto-graded. Fill this in after `make run` and push it with your code.

**Name:**
**Student ID:**

---

## 1. Benchmark output

Paste the full output of `make run` here:

```text

```

## 2. Questions

**2.1** Doubling `n` multiplies the running time of an O(nᵏ) algorithm by about 2ᵏ. Do your `t / t_prev` columns match ×8, ×4 and ×2? Where do they differ most, and why might that be (very small times, timer resolution, CPU caches, other programs running...)?

>

**2.2** Show that the innermost loop of Q1 runs exactly n(n+1)(n+2)/6 times. *(Hint: for fixed `i` and `j` it runs `j − i + 1` times.)*

>

**2.3** In the head-to-head table, how many times faster is the linear algorithm than the cubic one for n = 1500? Using your measured exponents, estimate how long the cubic algorithm would need for n = 1,000,000.

>

**2.4** Kadane's algorithm discards `current` when it is not positive. In one or two sentences, explain why a subarray with a non-positive sum can never help a subarray that comes after it.

>
