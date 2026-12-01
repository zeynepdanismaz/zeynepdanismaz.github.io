// =====================================================================
// LAB 3 — Runtime comparison (NOT graded automatically). Do NOT edit.
//
//   make benchmark
//
// Uses YOUR functions from MainProgram.cpp: the three algorithms, plus
// timeAlgorithmMs / estimateExponent / bigOFromExponent from Q4.
// Copy the output into ANALYSIS.md and answer the questions there.
// =====================================================================
#include "functions.hpp"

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

void benchmarkOne(const char* name, MaxSubarrayFn alg,
                  const std::vector<int>& sizes, int repeats) {
    std::printf("\n%s\n", name);
    std::printf("  %10s %14s %18s %10s %8s %10s\n",
                "n", "avg time (ms)", "steps", "t / t_prev", "k est.", "Big-O");

    const double BUDGET_MS = 1500.0;   // stop growing n once one run gets this slow
    int prevN = 0;
    double prevT = 0.0;

    for (int n : sizes) {
        std::vector<int> arr = randomArray(n, 2003u + n);

        long long steps = 0;
        alg(arr.data(), n, steps);                      // warm-up + step count
        double t = timeAlgorithmMs(alg, arr.data(), n, repeats);

        if (prevN > 0 && prevT > 0.0 && t > 0.0) {
            double k = estimateExponent(prevN, prevT, n, t);
            std::printf("  %10d %14.4f %18lld %10.2f %8.2f %10s\n",
                        n, t, steps, t / prevT, k, bigOFromExponent(k).c_str());
        } else {
            std::printf("  %10d %14.4f %18lld %10s %8s %10s\n",
                        n, t, steps, "-", "-", "-");
        }

        prevN = n;
        prevT = t;
        if (t > BUDGET_MS) {
            std::printf("  (stopping: next size would take too long)\n");
            break;
        }
    }
}

} // namespace

int main() {
    std::printf("============== LAB 3 — Maximum Subarray: runtime comparison ==============\n");
    std::printf("Each row doubles n. For T(n) ~ n^k, doubling n multiplies time by 2^k:\n");
    std::printf("  O(n) -> x2      O(n^2) -> x4      O(n^3) -> x8\n");

    benchmarkOne("Q1  maxSubarrayCubic      O(n^3)", maxSubarrayCubic,
                 {100, 200, 400, 800, 1600}, 2);
    benchmarkOne("Q2  maxSubarrayQuadratic  O(n^2)", maxSubarrayQuadratic,
                 {1000, 2000, 4000, 8000, 16000}, 3);
    benchmarkOne("Q3  maxSubarrayLinear     O(n)", maxSubarrayLinear,
                 {250000, 500000, 1000000, 2000000, 4000000}, 10);

    // Head-to-head on the SAME input.
    const int N = 1500;
    std::vector<int> arr = randomArray(N, 42u);
    std::printf("\nHead-to-head, same array, n = %d\n", N);
    std::printf("  %-24s %14s %16s %10s\n", "algorithm", "avg time (ms)", "steps", "answer");
    struct Row { const char* name; MaxSubarrayFn fn; int reps; } rows[] = {
        {"cubic     O(n^3)", maxSubarrayCubic, 1},
        {"quadratic O(n^2)", maxSubarrayQuadratic, 20},
        {"linear    O(n)",   maxSubarrayLinear, 2000},
    };
    for (const Row& r : rows) {
        long long steps = 0;
        long long ans = r.fn(arr.data(), N, steps);
        double t = timeAlgorithmMs(r.fn, arr.data(), N, r.reps);
        std::printf("  %-24s %14.6f %16lld %10lld\n", r.name, t, steps, ans);
    }
    std::printf("==========================================================================\n");
    return 0;
}
