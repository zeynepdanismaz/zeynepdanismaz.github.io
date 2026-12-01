#!/usr/bin/env bash
# Runs each question's tests in isolation against the compiled ./lab3Test
# binary and prints a PASS/FAIL summary for partial-credit grading.
# Each question has a 5-second time limit (a correct solution needs < 1 s).
# Usage: make grade   (builds lab3Test first, then runs this script)

set -u

BIN="./lab3Test"
QUESTIONS=(q1 q2 q3 q4)
NAMES=("maxSubarrayCubic   O(n^3)" "maxSubarrayQuadratic O(n^2)" "maxSubarrayLinear  O(n)" "timing & Big-O analysis")
POINTS_PER_Q=$((100 / ${#QUESTIONS[@]}))
TIME_LIMIT=5

if [[ ! -x "$BIN" ]]; then
    echo "error: $BIN not found — run 'make lab3Test' first" >&2
    exit 1
fi

TMPDIR="$(mktemp -d)"
trap 'rm -rf "$TMPDIR"' EXIT

run_limited() {
    if command -v timeout >/dev/null 2>&1; then
        timeout "$TIME_LIMIT" "$@"
    else
        "$@"
    fi
}

total=0
echo "==================== LAB 3 — Per-question grading ===================="
for i in "${!QUESTIONS[@]}"; do
    q="${QUESTIONS[$i]}"
    run_limited "$BIN" "[$q]" > "$TMPDIR/lab3_${q}.log" 2>&1
    rc=$?
    if [[ $rc -eq 0 ]]; then
        status="PASS"
        total=$((total + POINTS_PER_Q))
    elif [[ $rc -eq 124 ]]; then
        status="TIME"   # exceeded the time limit — wrong complexity?
    else
        status="FAIL"
    fi
    printf "%-4s : %-4s (%s pts)  %s\n" "$q" "$status" "$POINTS_PER_Q" "${NAMES[$i]}"
done
echo "-------------------------------------------------------------------"
echo "Total: ${total} / 100"
echo "======================================================================="
