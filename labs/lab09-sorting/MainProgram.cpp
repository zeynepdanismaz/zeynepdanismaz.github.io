/************************************************************
 CMP2003 - Data Structures
 LAB 9 - Sorting
 ------------------------------------------------------------
 THIS IS THE ONLY FILE YOU EDIT AND SUBMIT.

 Build & run (no other files needed):
     make run
 or  g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main

 The program compiles and runs from the start: unfinished
 functions just print a "not implemented" message in main().
 Push to GitHub to get your score (see 'Releases').

 YOUR TASKS  (about 45 minutes in total - do them in order)
   PART A - SIMPLE SORTS, O(n^2)                      (18 min)
     Q1 - selectionSort                    8 min  20 pts
     Q2 - insertionSort                   10 min  20 pts
   PART B - FAST SORTS, O(n log n)                    (27 min)
     Q3 - merge      (used by mergeSort)  15 min  30 pts
     Q4 - partition  (used by quickSort)  12 min  30 pts

 Every TODO has a full description above it: what the function
 does, a worked example, the steps, the special cases and the
 cost. Read it slowly, then write the code.

 RULES (the tests check them)
   - every sort puts the numbers in ASCENDING order (smallest
     first), IN PLACE: you change the array you receive
   - stay inside the array: only list[0] ... list[length - 1]
     (for merge / partition only list[first] ... list[last])
   - Q3 uses ONE temporary array: new int[...] and delete[]
     Q1, Q2 and Q4 need no extra array
   - no std::sort, std::vector, std::swap, std::merge,
     std::partition or other STL helpers in your solution
     (use the given swapItems)
   - the code must compile with -Wall and C++17, no warnings
************************************************************/
#include <iostream>
#include <string>
#include <stdexcept>
#include <chrono>
using namespace std;

// ##########################################################
//  GIVEN HELPERS
// ##########################################################

// Exchange list[i] and list[j].
void swapItems(int list[], int i, int j) {
    int temp = list[i];
    list[i] = list[j];
    list[j] = temp;
}

// Print the list like  {5, 2, 9}  and go to the next line.
void printList(const int list[], int length) {
    cout << "{";
    for (int i = 0; i < length; i++) {
        if (i > 0) cout << ", ";
        cout << list[i];
    }
    cout << "}" << endl;
}


// ##########################################################
//  PART A - SIMPLE SORTS  (about n * n steps)
// ##########################################################

// ----------------------------------------------------------
// Q1 - Selection sort  (20 pts)                       O(n^2)
//
// IDEA: the list has a SORTED part on the left (at the start it
// is empty) and an UNSORTED part on the right. In every pass,
// SELECT the smallest item of the unsorted part and swap it to
// the front of the unsorted part. After the pass, the sorted
// part is one item longer.
//
// EXAMPLE  list = [29, 10, 14, 37, 13]     ( | = end of sorted part)
//
//   start   | 29  10  14  37  13
//   pass 0: smallest of list[0..4] is 10 (index 1)  swap 0 and 1
//           10 | 29  14  37  13
//   pass 1: smallest of list[1..4] is 13 (index 4)  swap 1 and 4
//           10  13 | 14  37  29
//   pass 2: smallest of list[2..4] is 14 (index 2)  swap 2 and 2 (no change)
//           10  13  14 | 37  29
//   pass 3: smallest of list[3..4] is 29 (index 4)  swap 3 and 4
//           10  13  14  29 | 37
//   The last item is already in place: length - 1 = 4 passes only.
//
// STEPS
//   for i = 0, 1, ..., length - 2:                 (one pass per i)
//       smallest = i                                (index of the smallest so far)
//       for j = i + 1, ..., length - 1:
//           if list[j] < list[smallest]:
//               smallest = j
//       swapItems(list, i, smallest)
//
// SPECIAL CASES
//   - length 0 or 1: nothing to do (the loops simply do not run)
//   - never touch list[-1] or list[length]
//
// COST  The inner loop runs (n-1) + (n-2) + ... + 1 times, always,
//       even if the list is already sorted:
//       best O(n^2)   worst O(n^2)   (but at most n - 1 swaps)
// ----------------------------------------------------------
void selectionSort(int list[], int length) {
    for (int i = 0; i < length - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < length; j++) {
            if (list[j] < list[smallest]) 
                smallest = j;
            }
    

        swapItems(list,i,smallest);
    }
}
        

// ----------------------------------------------------------
// Q2 - Insertion sort  (20 pts)                       O(n^2)
//
// IDEA: sort a hand of cards. The LEFT part is sorted (at the
// start: just list[0]). Take the next item (the "key"), slide
// every bigger item of the sorted part one place to the RIGHT,
// and drop the key into the gap.
//
// EXAMPLE  list = [5, 2, 4, 1, 3]            ( | = end of sorted part)
//
//   start   5 | 2  4  1  3
//   i = 1:  key = 2   5 > 2 slides right        gap at 0 -> put 2 there
//           2  5 | 4  1  3
//   i = 2:  key = 4   5 > 4 slides right,       gap at 1 -> put 4 there
//                     2 > 4 is false: stop
//           2  4  5 | 1  3
//   i = 3:  key = 1   5, 4, 2 all slide right,  gap at 0 -> put 1 there
//           1  2  4  5 | 3
//   i = 4:  key = 3   5, 4 slide right,         gap at 2 -> put 3 there
//                     2 > 3 is false: stop
//           1  2  3  4  5
//
// STEPS
//   for i = 1, 2, ..., length - 1:
//       key = list[i]
//       j = i - 1
//       while j >= 0  AND  list[j] > key:      (check j >= 0 FIRST!)
//           list[j + 1] = list[j]               (slide right)
//           j = j - 1
//       list[j + 1] = key                       (drop the key into the gap)
//
// SPECIAL CASES
//   - length 0 or 1: nothing to do
//   - use  >  and not  >= : an item that is EQUAL to the key must not
//     slide (it would be useless work)
//   - j >= 0 must be tested before list[j], or you read list[-1]
//
// COST  Already sorted list: the while loop never runs -> O(n).
//       Reversed list: every key slides all the way -> O(n^2).
//       best O(n)   worst O(n^2)   (fast on nearly sorted data!)
// ----------------------------------------------------------
void insertionSort(int list[], int length) {
    for (int i = 1; i < length; i++) {
        int key = list[i];
        int j = i - 1;

        while (j >= 0 && list[j] > key) {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}


// ##########################################################
//  PART B - FAST SORTS  (about n * log n steps)
// ##########################################################

// ----------------------------------------------------------
// Q3 - merge  (30 pts)                                  O(n)
//
// Merge sort splits the list in halves, sorts each half
// (recursively) and then MERGES the two sorted halves into one
// sorted list. The splitting and the recursion are GIVEN (see
// mergeSort below). YOU write the merge.
//
// merge(list, first, mid, last):
//   the part  list[first..mid]     is sorted   (left half)
//   the part  list[mid+1..last]    is sorted   (right half)
//   -> afterwards list[first..last] is ONE sorted part.
//   Items outside first..last must NOT be changed.
//
// EXAMPLE  first = 0, mid = 2, last = 5
//
//   list =  [ 2  8 15 |  3  9 20 ]
//             i          j            k = 0   temp = [ ]
//
//   compare list[i] = 2  and list[j] = 3   2 is smaller -> temp = [2]
//   compare list[i] = 8  and list[j] = 3   3 is smaller -> temp = [2 3]
//   compare list[i] = 8  and list[j] = 9   8 is smaller -> temp = [2 3 8]
//   compare list[i] = 15 and list[j] = 9   9 is smaller -> temp = [2 3 8 9]
//   compare list[i] = 15 and list[j] = 20  15 is smaller -> temp = [2 3 8 9 15]
//   the left half is finished: copy what is LEFT of the right half (20)
//                                                      -> temp = [2 3 8 9 15 20]
//   copy temp back to list[first], list[first+1], ...
//   list =  [ 2  3  8  9 15 20 ]
//
//   (If the right half finishes first, copy the rest of the LEFT half.)
//
// STEPS
//   size = last - first + 1
//   temp = new int[size]                   (the temporary array)
//   i = first          (next unused item of the left half)
//   j = mid + 1        (next unused item of the right half)
//   k = 0              (next free place in temp)
//
//   while i <= mid  AND  j <= last:        (both halves still have items)
//       if list[i] <= list[j]:
//           temp[k] = list[i]
//           i = i + 1
//       else:
//           temp[k] = list[j]
//           j = j + 1
//       k = k + 1
//
//   while i <= mid:                        (left half has items left)
//       temp[k] = list[i],  i = i + 1,  k = k + 1
//   while j <= last:                       (right half has items left)
//       temp[k] = list[j],  j = j + 1,  k = k + 1
//
//   for k = 0, 1, ..., size - 1:           (copy back)
//       list[first + k] = temp[k]          (NOT list[k]!)
//   delete[] temp
//
// SPECIAL CASES
//   - one half may have only ONE item (first == mid, or mid + 1 == last)
//   - one half can finish long before the other: do not forget the two
//     "items left" loops
//   - first is often NOT 0: temp starts at 0, but list starts at first
//
// COST  Every item is copied a constant number of times: O(n) for n items.
//       mergeSort halves the list log n times -> O(n log n) in the best,
//       average AND worst case (it needs the extra temp array).
// ----------------------------------------------------------
void merge(int list[], int first, int mid, int last) {
    int size = last - first + 1;
    int* temp = new int[size];
    int i = first;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= last) {
        
        if (list[i] <= list[j]) {
            temp[k] = list[i];
            i = i + 1;}
        else {
            temp[k] = list[j];
            j = j + 1;}
        k = k + 1;}
    

    while (i <= mid) {
        temp[k] = list[i];
        i = i + 1;
        k = k + 1;}
    

    while (j <= last) {
        temp[k] = list[j];
        j = j +1;
        k = k + 1;
    }

    for (k = 0; k < size; k++) {
        list[first + k] = temp[k];
    }

    delete[] temp;

}

// ---------- given: merge sort (uses YOUR merge) ----------
//   sort list[first..last]: split in the middle, sort both halves, merge them
void mergeSort(int list[], int first, int last) {
    if (first >= last)                 // 0 or 1 item: already sorted
        return;
    int mid = (first + last) / 2;
    mergeSort(list, first, mid);
    mergeSort(list, mid + 1, last);
    merge(list, first, mid, last);
}
void mergeSort(int list[], int length) {
    mergeSort(list, 0, length - 1);
}

// ----------------------------------------------------------
// Q4 - partition  (30 pts)                              O(n)
//
// Quick sort picks a PIVOT, moves the small items to its left and
// the big items to its right (this is the PARTITION), and then
// sorts the left part and the right part (recursively). The
// recursion is GIVEN (see quickSort below). YOU write partition.
//
// partition(list, first, last) works on list[first..last]:
//   - the pivot is the LAST item: pivot = list[last]
//   - afterwards: everything to the left of the pivot is <= pivot,
//     everything to the right is > pivot, and the pivot is at its
//     FINAL place. Return the index of the pivot.
//   - Items outside first..last must NOT be changed.
//
// Follow EXACTLY these steps (the tests compare the whole array):
//
//   pivot = list[last]
//   i = first - 1            (i = last place of the "small items" zone)
//   for j = first, ..., last - 1:
//       if list[j] <= pivot:
//           i = i + 1
//           swapItems(list, i, j)
//   swapItems(list, i + 1, last)     (put the pivot between the zones)
//   return i + 1
//
// EXAMPLE  list = [8, 3, 9, 1, 7, 5]   first = 0, last = 5, pivot = 5
//          (|5| = the pivot;  i = index of the last small item)
//
//   start         8  3  9  1  7 |5|      i = -1 (zone is empty)
//   j = 0:  8 <= 5 ? no                   8  3  9  1  7 |5|     i = -1
//   j = 1:  3 <= 5 ? yes: i = 0, swap list[0] and list[1]
//                                         3  8  9  1  7 |5|     i = 0
//   j = 2:  9 <= 5 ? no                   3  8  9  1  7 |5|     i = 0
//   j = 3:  1 <= 5 ? yes: i = 1, swap list[1] and list[3]
//                                         3  1  9  8  7 |5|     i = 1
//   j = 4:  7 <= 5 ? no                   3  1  9  8  7 |5|     i = 1
//   end:    swap list[i + 1] = list[2] and list[last] = list[5]
//                                         3  1 |5| 8  7  9
//   return i + 1 = 2         (3, 1 are <= 5 on the left; 8, 7, 9 are > 5 on the right)
//
// SPECIAL CASES
//   - first == last (one item): the loop does not run, the pivot
//     swaps with itself, return first
//   - pivot is the smallest item: no item is moved to the left, the
//     pivot goes to list[first] and you return first
//   - pivot is the biggest item (or all items are equal): every item
//     is <= pivot, so you return last
//   - use  <=  and not  <  (items equal to the pivot go to the left)
//   - return i + 1, not i
//
// COST  One pass over list[first..last]: O(n) for n items.
//       quickSort: best/average O(n log n); worst O(n^2), when the pivot
//       is always the smallest or biggest item (e.g. a sorted list).
// ----------------------------------------------------------
int partition(int list[], int first, int last) {
    int pivot = list[last];
    int i = first - 1;

    for (int j = first; j < last; j++) {
        if (list[j] <= pivot) {
            i = i + 1;
            swapItems(list, i, j);
        }
    
    }
    swapItems(list, i + 1, last);;

    return i + 1;
}


// ---------- given: quick sort (uses YOUR partition) ----------
//   sort list[first..last]: partition, then sort the part left of the
//   pivot and the part right of the pivot (the pivot is already in place)
void quickSort(int list[], int first, int last) {
    if (first >= last)                 // 0 or 1 item: already sorted
        return;
    int p = partition(list, first, last);
    quickSort(list, first, p - 1);
    quickSort(list, p + 1, last);
}
void quickSort(int list[], int length) {
    quickSort(list, 0, length - 1);
}


// ==========================================================
// EXAMPLE MAIN - try your functions here, add your own tests!
// (the tests compile this file without this main)
// ==========================================================
#ifndef AUTOGRADING

// fill the list with "random" numbers 0..99999 (same numbers for the same seed)
static void fillRandom(int list[], int length, unsigned seed) {
    for (int i = 0; i < length; i++) {
        seed = seed * 1103515245u + 12345u;
        list[i] = (int)((seed / 65536u) % 100000u);
    }
}

static bool isSorted(const int list[], int length) {
    for (int i = 1; i < length; i++)
        if (list[i - 1] > list[i])
            return false;
    return true;
}

// sort a small list and show it before / after
static void demo(const char* name, void (*sortFunction)(int[], int)) {
    int list[] = { 29, 10, 14, 37, 13, 5, 22, 10 };
    const int n = 8;
    cout << name << endl;
    cout << "  before: "; printList(list, n);
    try {
        sortFunction(list, n);
        cout << "  after : "; printList(list, n);
    } catch (const exception& e) { cout << "  " << e.what() << endl; }
}

// sort 20000 random numbers and show how long it took
static void timeIt(const char* name, void (*sortFunction)(int[], int)) {
    const int N = 20000;
    int* list = new int[N];
    fillRandom(list, N, 2024);
    cout << "  " << name << ": ";
    try {
        auto start = chrono::steady_clock::now();
        sortFunction(list, N);
        auto stop = chrono::steady_clock::now();
        long ms = (long)chrono::duration_cast<chrono::milliseconds>(stop - start).count();
        cout << ms << " ms   (sorted: " << (isSorted(list, N) ? "yes" : "NO") << ")" << endl;
    } catch (const exception& e) { cout << e.what() << endl; }
    delete[] list;
}

int main() {
    cout << "=== Q1-Q2: simple sorts on a small list ===" << endl;
    demo("selectionSort", selectionSort);
    demo("insertionSort", insertionSort);

    cout << "\n=== Q3: merge two sorted halves ===" << endl;
    try {
        int a[] = { 2, 8, 15, 3, 9, 20 };
        cout << "before (halves {2, 8, 15} and {3, 9, 20}): "; printList(a, 6);
        merge(a, 0, 2, 5);
        cout << "after merge(a, 0, 2, 5)                  : "; printList(a, 6);
        int b[] = { 29, 10, 14, 37, 13, 5, 22, 10 };
        mergeSort(b, 8);
        cout << "mergeSort of {29, 10, 14, 37, 13, 5, 22, 10}: "; printList(b, 8);
    } catch (const exception& e) { cout << e.what() << endl; }

    cout << "\n=== Q4: partition around the last item ===" << endl;
    try {
        int p[] = { 8, 3, 9, 1, 7, 5 };
        cout << "before (pivot = 5): "; printList(p, 6);
        int where = partition(p, 0, 5);
        cout << "after partition   : "; printList(p, 6);
        cout << "the pivot is at index " << where << endl;
        int q[] = { 29, 10, 14, 37, 13, 5, 22, 10 };
        quickSort(q, 8);
        cout << "quickSort of {29, 10, 14, 37, 13, 5, 22, 10}: "; printList(q, 8);
    } catch (const exception& e) { cout << e.what() << endl; }

    cout << "\n=== Speed: 20000 random numbers (your times will differ) ===" << endl;
    timeIt("selectionSort", selectionSort);
    timeIt("insertionSort", insertionSort);
    timeIt("mergeSort    ", mergeSort);
    timeIt("quickSort    ", quickSort);

    cout << "\n=== DONE ===  (push to GitHub to see your score)" << endl;
    return 0;
}
#endif
