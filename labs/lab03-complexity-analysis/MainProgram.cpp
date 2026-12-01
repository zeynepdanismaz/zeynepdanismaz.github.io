// =====================================================================
// LAB 3 — Complexity Analysis
// ✍️ This is the ONLY file you edit. Replace every TODO below.
// The stubs compile, so you can submit (and get partial credit) after
// finishing each question.
// =====================================================================
#include "functions.hpp"

#include <chrono>
#include <cmath>
#include <string>

// ---------------- Q1: O(n^3) brute force ----------------
long long maxSubarrayCubic(const int arr[], int n, long long& steps) {
    if (n <= 0) return 0;
    long long best = arr[0];
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            long long sum = 0;
            for (int k = i; k <= j; k++) {
                sum += arr[k];
                steps++;
            }
            if (sum > best) best = sum;
        }
    }
    return best;
}
// ---------------- Q2: O(n^2) running sum ----------------
long long maxSubarrayQuadratic(const int arr[], int n, long long& steps) {
    if (n <= 0) return 0;
    long long best = arr[0];
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += arr[j];
            steps++;
            if (sum > best) best = sum;
        }
    }
    return best;
}
// ---------------- Q3: O(n) Kadane ----------------
long long maxSubarrayLinear(const int arr[], int n, long long& steps) {
    if (n <= 0) return 0;
    long long current = arr[0];
    long long best = arr[0];
    steps++;
    for (int i = 1; i < n; i++) {
        if (current > 0) current += arr[i];
        else current = arr[i];
        steps++;
        if (current > best) best = current;
    }
    return best;
}
// ---------------- Q4a ----------------
double timeAlgorithmMs(MaxSubarrayFn alg, const int arr[], int n, int repeats) {
    if (repeats <= 0) return 0.0;
    long long steps = 0;
    auto start = std::chrono::steady_clock::now();
    for (int r = 0; r < repeats; r++) {
        alg(arr, n, steps);
    }
    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;
    return elapsed.count() / repeats;
}
// ---------------- Q4b ----------------
double estimateExponent(int n1, double t1, int n2, double t2) {
    return std::log(t2 / t1) / std::log(static_cast<double>(n2) / n1);
}
// ---------------- Q4c ----------------
std::string bigOFromExponent(double k) {
    long r = std::lround(k);
    if (r <= 0) return "O(1)";
    if (r == 1) return "O(n)";
    return "O(n^" + std::to_string(r) + ")";
}

// =====================================================================
// main() — YOUR playground for class.        Run it with:   make run
//
// The autograder never runs this function: when the tests are built,
// the Makefile renames it (-Dmain=student_main), so whatever you write
// here cannot affect your grade. Change it as much as you like —
// try your own arrays, other sizes, print debugging info, ...
// =====================================================================
#include <cstdio>
#include <random>
#include <vector>

namespace {

std::vector<int> randomArray(int n, unsigned seed) {
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dist(-1000, 1000);
    std::vector<int> v(n);
    for (int& x : v) x = dist(gen);
    return v;
}

// Times `alg` for growing n (doubling) and estimates its complexity.
void compareGrowth(const char* title, MaxSubarrayFn alg,
                   const std::vector<int>& sizes, int repeats) {
    std::printf("\n%s\n", title);
    std::printf("  %10s %14s %16s %10s %7s %8s\n",
                "n", "avg time (ms)", "steps", "t/t_prev", "k est.", "Big-O");
    int prevN = 0;
    double prevT = 0.0;
    for (int n : sizes) {
        std::vector<int> arr = randomArray(n, 2003u + n);
        double t = timeAlgorithmMs(alg, arr.data(), n, 1);         // first (warm-up) run
        if (t < 200.0 && repeats > 1)
            t = timeAlgorithmMs(alg, arr.data(), n, repeats);     // average of several runs
        long long steps = 0;
        if (t < 1500.0) alg(arr.data(), n, steps);                 // count steps (if not too slow)

        if (prevT > 0.0 && t > 0.0) {
            double k = estimateExponent(prevN, prevT, n, t);
            std::printf("  %10d %14.4f %16lld %10.2f %7.2f %8s\n",
                        n, t, steps, t / prevT, k, bigOFromExponent(k).c_str());
        } else {
            std::printf("  %10d %14.4f %16lld %10s %7s %8s\n", n, t, steps, "-", "-", "-");
        }
        prevN = n;
        prevT = t;
        if (t > 1500.0) {                                  // don't wait forever
            std::printf("  (stopping here: the next size would take too long)\n");
            break;
        }
    }
}

} // namespace

int main() {
    // ---- 1) Do all three algorithms agree? ----
    int demo[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    int n = 9;
    std::printf("Array: {-2, 1, -3, 4, -1, 2, 1, -5, 4}   (expected answer: 6)\n\n");
    std::printf("  %-12s %8s %8s\n", "algorithm", "answer", "steps");
    long long s1 = 0, s2 = 0, s3 = 0;
    long long a1 = maxSubarrayCubic(demo, n, s1);
    long long a2 = maxSubarrayQuadratic(demo, n, s2);
    long long a3 = maxSubarrayLinear(demo, n, s3);
    std::printf("  %-12s %8lld %8lld   (should be 165)\n", "cubic",     a1, s1);
    std::printf("  %-12s %8lld %8lld   (should be 45)\n",  "quadratic", a2, s2);
    std::printf("  %-12s %8lld %8lld   (should be 9)\n",   "linear",    a3, s3);

    // ---- 2) How does each running time grow when n doubles? ----
    std::printf("\nDoubling n multiplies the time by about:  O(n) x2,  O(n^2) x4,  O(n^3) x8\n");
    compareGrowth("Q1  cubic      O(n^3)", maxSubarrayCubic,     {100, 200, 400, 800, 1600}, 2);
    compareGrowth("Q2  quadratic  O(n^2)", maxSubarrayQuadratic, {1000, 2000, 4000, 8000, 16000}, 3);
    compareGrowth("Q3  linear     O(n)",   maxSubarrayLinear,    {250000, 500000, 1000000, 2000000, 4000000}, 10);

    // ---- 3) Head-to-head on the SAME array ----
    const int N = 1500;
    std::vector<int> arr = randomArray(N, 42u);
    std::printf("\nHead-to-head on the same array, n = %d\n", N);
    std::printf("  %-12s %14s %14s %10s\n", "algorithm", "avg time (ms)", "steps", "answer");
    struct Row { const char* name; MaxSubarrayFn fn; int repeats; };
    Row rows[] = {
        {"cubic",     maxSubarrayCubic,     1},
        {"quadratic", maxSubarrayQuadratic, 20},
        {"linear",    maxSubarrayLinear,    2000},
    };
    for (const Row& r : rows) {
        long long steps = 0;
        long long ans = r.fn(arr.data(), N, steps);
        double t = timeAlgorithmMs(r.fn, arr.data(), N, r.repeats);
        std::printf("  %-12s %14.6f %14lld %10lld\n", r.name, t, steps, ans);
    }
    return 0;
}
