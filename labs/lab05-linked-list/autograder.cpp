/************************************************************
 CMP2003 Lab 5 - Linked List : AUTOGRADER
 One file. It includes the student's MainProgram.cpp (without
 its example main) and runs 29 small tests worth 100 points.

 Every test also checks the list's structure (first, last,
 count, last->link == nullptr) and, where it matters, memory
 (no leaked or extra nodes) and speed (big lists, 3 s limit).

 Build : g++ -Wall --std=c++17 -O2 autograder.cpp -o grader
 Report: ./grader                (all tests, prints total)
 Single: ./grader --test <id>    (exit code 0 = pass)
 List  : ./grader --list
************************************************************/
#define AUTOGRADING
#include "MainProgram.cpp"

#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <initializer_list>
#include <csignal>
#include <csetjmp>
#ifndef _WIN32
#include <unistd.h>
#include <fcntl.h>
#endif

namespace grader {

struct Failure { string msg; };

// ---------- crash / timeout protection ----------
#ifdef _WIN32
typedef jmp_buf GrJmpBuf;
#define GR_SETJMP(b) setjmp(b)
#define GR_LONGJMP(b, v) longjmp(b, v)
#else
typedef sigjmp_buf GrJmpBuf;
#define GR_SETJMP(b) sigsetjmp(b, 1)
#define GR_LONGJMP(b, v) siglongjmp(b, v)
#endif

static GrJmpBuf gJmp;
static volatile sig_atomic_t gSig = 0;
static string gMsg;
static volatile int gPassed = 0;

extern "C" void onSignal(int s) {
    gSig = s;
    GR_LONGJMP(gJmp, 1);
}

// ---------- element types used by the tests ----------
// Tracked counts how many values are alive: every node holds one,
// so `Tracked::live` tells us how many nodes exist (leak detector).
struct Tracked {
    int v;
    static long live;
    Tracked(int x = 0) : v(x) { ++live; }
    Tracked(const Tracked& o) : v(o.v) { ++live; }
    Tracked& operator=(const Tracked& o) { v = o.v; return *this; }
    ~Tracked() { --live; }
};
long Tracked::live = 0;
bool operator==(const Tracked& a, const Tracked& b) { return a.v == b.v; }
bool operator!=(const Tracked& a, const Tracked& b) { return a.v != b.v; }
bool operator<(const Tracked& a, const Tracked& b) { return a.v < b.v; }
bool operator>(const Tracked& a, const Tracked& b) { return a.v > b.v; }
bool operator<=(const Tracked& a, const Tracked& b) { return a.v <= b.v; }
bool operator>=(const Tracked& a, const Tracked& b) { return a.v >= b.v; }
ostream& operator<<(ostream& os, const Tracked& t) { return os << t.v; }

// ---------- tiny assertion helpers ----------
template <class T> string str(const T& v) {
    ostringstream os;
    os << v;
    return os.str();
}
template <class T> string str(const vector<T>& v) {
    string s = "{";
    size_t shown = min<size_t>(v.size(), 12);
    for (size_t i = 0; i < shown; i++) {
        if (i) s += ", ";
        s += str(v[i]);
    }
    if (v.size() > shown) s += ", ... (" + to_string(v.size()) + " items)";
    return s + "}";
}
template <class A, class E>
void checkEq(const A& actual, const E& expected, const char* expr, int line) {
    if (!(actual == expected))
        throw Failure{ string(expr) + "\n          expected: " + str(expected) +
                       "\n          but got : " + str(actual) +
                       "   (line " + to_string(line) + ")" };
}
#define CHECK_EQ(actual, expected) grader::checkEq((actual), (expected), #actual, __LINE__)
#define CHECK(cond) do { if (!(cond)) throw grader::Failure{ string("check failed: ") + #cond + "   (line " + to_string(__LINE__) + ")" }; } while (0)
#define FAIL(text) throw grader::Failure{ string(text) + "   (line " + to_string(__LINE__) + ")" }

// ---------- reading the protected members (first / last / count) ----------
template <class T>
struct Peek : linkedListType<T> {
    static nodeType<T>* linkedListType<T>::* firstP() { return &Peek::first; }
    static nodeType<T>* linkedListType<T>::* lastP()  { return &Peek::last; }
    static int linkedListType<T>::* countP()          { return &Peek::count; }
};
template <class T> nodeType<T>* F(const linkedListType<T>& l) { return l.*(Peek<T>::firstP()); }
template <class T> nodeType<T>* L(const linkedListType<T>& l) { return l.*(Peek<T>::lastP()); }
template <class T> int C(const linkedListType<T>& l) { return l.*(Peek<T>::countP()); }

static const long WALK_LIMIT = 3000000;   // longer than any test list: a longer walk means a cycle

// Checks first / last / count / last->link. Throws with a clear message.
template <class T>
void checkStructure(const linkedListType<T>& l, const char* when) {
    nodeType<T>* f = F(l);
    nodeType<T>* la = L(l);
    int c = C(l);
    string w = string(" (") + when + ")";
    if (f == nullptr) {
        if (la != nullptr) FAIL("list is empty (first == nullptr) but last is not nullptr" + w);
        if (c != 0) FAIL("list is empty (first == nullptr) but count == " + to_string(c) + w);
        return;
    }
    long n = 1;
    nodeType<T>* cur = f;
    while (cur->link != nullptr) {
        cur = cur->link;
        if (++n > WALK_LIMIT) FAIL("the links form a cycle - the list never ends" + w);
    }
    if (n != c) FAIL("count == " + to_string(c) + " but the list really has " + to_string(n) + " nodes" + w);
    if (la == nullptr) FAIL("list is not empty but last == nullptr" + w);
    if (la != cur) FAIL("last does not point to the final node of the list" + w);
}

template <class T>
vector<T> vals(const linkedListType<T>& l) {
    vector<T> v;
    long n = 0;
    for (nodeType<T>* cur = F(l); cur != nullptr; cur = cur->link) {
        if (++n > WALK_LIMIT) FAIL("the links form a cycle - the list never ends");
        v.push_back(cur->info);
    }
    return v;
}
template <class T>
vector<const void*> addrs(const linkedListType<T>& l) {
    vector<const void*> v;
    long n = 0;
    for (nodeType<T>* cur = F(l); cur != nullptr; cur = cur->link) {
        if (++n > WALK_LIMIT) FAIL("the links form a cycle - the list never ends");
        v.push_back(cur);
    }
    return v;
}
template <class T> nodeType<T>*& Fref(linkedListType<T>& l) { return l.*(Peek<T>::firstP()); }
template <class T> nodeType<T>*& Lref(linkedListType<T>& l) { return l.*(Peek<T>::lastP()); }
template <class T> int& Cref(linkedListType<T>& l) { return l.*(Peek<T>::countP()); }

// The grader's OWN "insert at end": it trusts the list's `last` pointer, exactly
// like a correct insertLast would, so a wrong `last` shows up here.
template <class T>
void append(linkedListType<T>& l, const T& x) {
    nodeType<T>* n = new nodeType<T>;
    n->info = x;
    n->link = nullptr;
    if (Fref(l) == nullptr) {
        Fref(l) = n;
    } else {
        if (Lref(l) == nullptr) { delete n; FAIL("list is not empty but last == nullptr"); }
        Lref(l)->link = n;
    }
    Lref(l) = n;
    Cref(l)++;
}
template <class T>
void prepend(linkedListType<T>& l, const T& x) {
    nodeType<T>* n = new nodeType<T>;
    n->info = x;
    n->link = Fref(l);
    Fref(l) = n;
    if (Lref(l) == nullptr) Lref(l) = n;
    Cref(l)++;
}
template <class T>
void fill(linkedListType<T>& l, initializer_list<T> items) {
    for (const T& x : items) append(l, x);
}
static vector<int> V(initializer_list<int> a) { return vector<int>(a); }
template <class T> vector<int> ints(const linkedListType<T>& l) {
    vector<int> out;
    for (const T& x : vals(l)) out.push_back((int)x.v);
    return out;
}

// ==========================================================
// TESTS
// ==========================================================

// ---------------- Task 1 : insertFirst / insertLast ----------------
static void t_insertFirst_basic() {
    linkedListType<int> l;
    l.insertFirst(1);                                  // into an empty list
    checkStructure(l, "insertFirst into an empty list");
    CHECK_EQ(vals(l), V({1}));
    l.insertFirst(2);
    l.insertFirst(3);
    checkStructure(l, "after insertFirst 1, 2, 3");
    CHECK_EQ(vals(l), V({3, 2, 1}));
    CHECK_EQ(L(l)->info, 1);                           // last stays on the first-inserted node
}
static void t_insertLast_basic() {
    linkedListType<int> l;
    l.insertLast(1);                                   // into an empty list
    checkStructure(l, "insertLast into an empty list");
    CHECK_EQ(vals(l), V({1}));
    l.insertLast(2);
    l.insertLast(3);
    checkStructure(l, "after insertLast 1, 2, 3");
    CHECK_EQ(vals(l), V({1, 2, 3}));
    CHECK_EQ(F(l)->info, 1);
}
static void t_insert_mixed() {
    linkedListType<int> l;
    l.insertLast(20);
    l.insertFirst(10);
    l.insertLast(30);
    l.insertFirst(5);
    l.insertLast(40);
    checkStructure(l, "after mixing insertFirst and insertLast");
    CHECK_EQ(vals(l), V({5, 10, 20, 30, 40}));
    linkedListType<int> m;
    m.insertFirst(2);                                  // empty list via insertFirst ...
    m.insertLast(3);                                   // ... then insertLast must use the right `last`
    checkStructure(m, "insertFirst then insertLast");
    CHECK_EQ(vals(m), V({2, 3}));
}
static void t_insertLast_speed() {
    Tracked::live = 0;
    {
        linkedListType<int> l;
        const int N = 200000;
        for (int i = 0; i < N; i++) l.insertLast(i);   // must be O(1) each: use `last`
        checkStructure(l, "200,000 insertLast calls");
        CHECK_EQ(F(l)->info, 0);
        CHECK_EQ(L(l)->info, N - 1);
    }
}

// ---------------- Task 2 : insertAt ----------------
static void t_insertAt_middle() {
    linkedListType<int> l;
    fill(l, {10, 20, 30});
    l.insertAt(1, 99);
    checkStructure(l, "after insertAt(1, 99)");
    CHECK_EQ(vals(l), V({10, 99, 20, 30}));
    l.insertAt(3, 5);                                  // just before the last node
    checkStructure(l, "after insertAt(3, 5)");
    CHECK_EQ(vals(l), V({10, 99, 20, 5, 30}));
    CHECK_EQ(l.back(), 30);
}
static void t_insertAt_front() {
    linkedListType<int> l;
    fill(l, {10, 20});
    l.insertAt(0, 1);
    checkStructure(l, "after insertAt(0, 1)");
    CHECK_EQ(vals(l), V({1, 10, 20}));
    CHECK_EQ(l.front(), 1);
    linkedListType<int> e;
    e.insertAt(0, 7);                                  // into an empty list
    checkStructure(e, "insertAt(0, 7) into an empty list");
    CHECK_EQ(vals(e), V({7}));
    append(e, 8);
    checkStructure(e, "adding a node at the end after insertAt into an empty list");
    CHECK_EQ(vals(e), V({7, 8}));
}
static void t_insertAt_end() {
    linkedListType<int> l;
    fill(l, {10, 20, 30});
    l.insertAt(3, 40);                                 // index == count: new last node
    checkStructure(l, "after insertAt(count, 40)");
    CHECK_EQ(l.back(), 40);
    append(l, 50);                                  // uses `last`: breaks if last was not updated
    checkStructure(l, "adding a node at the end after insertAt at the end");
    CHECK_EQ(vals(l), V({10, 20, 30, 40, 50}));
}
static void t_insertAt_invalid() {
    linkedListType<int> l;
    fill(l, {10, 20, 30});
    l.insertAt(-1, 1);
    l.insertAt(4, 1);                                  // count + 1
    l.insertAt(100, 1);
    checkStructure(l, "after invalid indexes");
    CHECK_EQ(vals(l), V({10, 20, 30}));
    linkedListType<int> e;
    e.insertAt(1, 1);                                  // empty list: only index 0 is valid
    checkStructure(e, "insertAt(1, ...) on an empty list");
    CHECK(e.isEmptyList());
}

// ---------------- Task 3 : removeAt ----------------
static void t_removeAt_middle() {
    linkedListType<int> l;
    fill(l, {10, 20, 30, 40, 50});
    l.removeAt(1);
    checkStructure(l, "after removeAt(1)");
    CHECK_EQ(vals(l), V({10, 30, 40, 50}));
    l.removeAt(2);
    checkStructure(l, "after removeAt(2)");
    CHECK_EQ(vals(l), V({10, 30, 50}));
}
static void t_removeAt_first() {
    linkedListType<int> l;
    fill(l, {10, 20, 30});
    l.removeAt(0);
    checkStructure(l, "after removeAt(0)");
    CHECK_EQ(vals(l), V({20, 30}));
    CHECK_EQ(l.front(), 20);
    linkedListType<int> one;
    append(one, 5);
    one.removeAt(0);                                   // the only node
    checkStructure(one, "after removing the only node");
    CHECK(one.isEmptyList());
    append(one, 6);                                 // must still be usable
    checkStructure(one, "adding a node at the end after the list became empty");
    CHECK_EQ(vals(one), V({6}));
}
static void t_removeAt_last() {
    linkedListType<int> l;
    fill(l, {10, 20, 30, 40});
    l.removeAt(3);                                     // the last node
    checkStructure(l, "after removing the last node");
    CHECK_EQ(l.back(), 30);
    append(l, 99);                                  // uses `last`: breaks if last was not updated
    checkStructure(l, "adding a node at the end after removing the last node");
    CHECK_EQ(vals(l), V({10, 20, 30, 99}));
}
static void t_removeAt_invalid() {
    linkedListType<int> l;
    fill(l, {10, 20, 30});
    l.removeAt(-1);
    l.removeAt(3);
    l.removeAt(100);
    checkStructure(l, "after invalid indexes");
    CHECK_EQ(vals(l), V({10, 20, 30}));
    linkedListType<int> e;
    e.removeAt(0);                                     // empty list
    checkStructure(e, "removeAt(0) on an empty list");
}
static void t_removeAt_memory() {
    Tracked::live = 0;
    {
        linkedListType<Tracked> l;
        for (int i = 1; i <= 5; i++) append(l, Tracked(i));
        long before = Tracked::live;
        l.removeAt(2);
        l.removeAt(0);
        l.removeAt(2);
        checkStructure(l, "after three removeAt calls");
        CHECK_EQ(ints(l), V({2, 4}));
        if (Tracked::live != before - 3)
            FAIL("3 nodes were removed but " + to_string(before - Tracked::live) +
                 " were deleted - every removed node must be deleted (memory leak)");
    }
}

// ---------------- Task 4 : removeAll ----------------
static void t_removeAll_basic() {
    linkedListType<int> l;
    fill(l, {5, 7, 3, 7, 9, 7, 1});
    int r = l.removeAll(7);
    checkStructure(l, "after removeAll(7)");
    CHECK_EQ(r, 3);
    CHECK_EQ(vals(l), V({5, 3, 9, 1}));                // order must be kept
}
static void t_removeAll_front() {
    linkedListType<int> l;
    fill(l, {7, 7, 7, 1, 7, 2});
    int r = l.removeAll(7);
    checkStructure(l, "item repeated at the front");
    CHECK_EQ(r, 4);
    CHECK_EQ(vals(l), V({1, 2}));
    CHECK_EQ(l.front(), 1);
}
static void t_removeAll_back() {
    linkedListType<int> l;
    fill(l, {1, 7, 2, 7, 7});
    int r = l.removeAll(7);
    checkStructure(l, "item repeated at the end");
    CHECK_EQ(r, 3);
    CHECK_EQ(l.back(), 2);
    append(l, 8);                                   // uses `last`
    checkStructure(l, "adding a node at the end after removeAll");
    CHECK_EQ(vals(l), V({1, 2, 8}));
}
static void t_removeAll_allnone() {
    linkedListType<int> all;
    fill(all, {4, 4, 4, 4});
    CHECK_EQ(all.removeAll(4), 4);
    checkStructure(all, "every node removed");
    CHECK(all.isEmptyList());
    linkedListType<int> none;
    fill(none, {1, 2, 3});
    CHECK_EQ(none.removeAll(9), 0);
    checkStructure(none, "item not in the list");
    CHECK_EQ(vals(none), V({1, 2, 3}));
    linkedListType<int> empty;
    CHECK_EQ(empty.removeAll(1), 0);
    checkStructure(empty, "removeAll on an empty list");
}
static void t_removeAll_memory() {
    Tracked::live = 0;
    {
        linkedListType<Tracked> l;
        for (int x : {3, 1, 3, 3, 2, 3}) append(l, Tracked(x));
        long before = Tracked::live;
        int r = l.removeAll(Tracked(3));
        checkStructure(l, "after removeAll");
        CHECK_EQ(r, 4);
        if (Tracked::live != before - 4)
            FAIL("4 nodes were removed but " + to_string(before - Tracked::live) +
                 " were deleted - every removed node must be deleted (memory leak)");
    }
}
static void t_removeAll_speed() {
    linkedListType<int> l;
    const int N = 200000;
    for (int i = 0; i < N; i++) append(l, i % 2);   // 0 1 0 1 ...
    int r = l.removeAll(0);                            // must be one O(n) pass
    CHECK_EQ(r, N / 2);
    checkStructure(l, "200,000-node list");
    CHECK_EQ(l.length(), N / 2);
}

// ---------------- Task 5 : deep copy ----------------
template <class T>
void checkNoSharedNodes(const linkedListType<T>& a, const linkedListType<T>& b, const char* what) {
    vector<const void*> na = addrs(a), nb = addrs(b);
    for (const void* x : nb)
        if (find(na.begin(), na.end(), x) != na.end())
            FAIL(string(what) + " shares nodes with the original - a deep copy needs NEW nodes");
}
static void t_copy_ctor() {
    linkedListType<int> a;
    fill(a, {1, 2, 3});
    linkedListType<int> b(a);                          // copy constructor -> copyList
    checkStructure(b, "copy constructor");
    CHECK_EQ(vals(b), V({1, 2, 3}));
    checkNoSharedNodes(a, b, "the copy");
    append(b, 4);
    checkStructure(a, "original after changing the copy");
    CHECK_EQ(vals(a), V({1, 2, 3}));
    linkedListType<int> e;
    linkedListType<int> ce(e);                         // copy of an empty list
    checkStructure(ce, "copy of an empty list");
    CHECK(ce.isEmptyList());
}
static void t_assign_basic() {
    linkedListType<int> a, b;
    fill(a, {1, 2, 3});
    b = a;
    checkStructure(b, "after b = a");
    CHECK_EQ(vals(b), V({1, 2, 3}));
    checkNoSharedNodes(a, b, "b = a");
    append(b, 4);
    b.deleteNode(1);
    checkStructure(a, "a after changing b");
    CHECK_EQ(vals(a), V({1, 2, 3}));                    // a must not change
    CHECK_EQ(vals(b), V({2, 3, 4}));
}
static void t_assign_replace() {
    Tracked::live = 0;
    {
        linkedListType<Tracked> a, b;
        for (int x : {1, 2}) append(a, Tracked(x));
        for (int x : {7, 8, 9, 10}) append(b, Tracked(x));
        b = a;                                         // b's 4 old nodes must be deleted
        checkStructure(b, "after b = a");
        CHECK_EQ(ints(b), V({1, 2}));
        if (Tracked::live != 4)
            FAIL("after b = a there should be 4 nodes in total (2 in a, 2 in b) but there are " +
                 to_string(Tracked::live) + " - delete b's old nodes first (memory leak)");
    }
}
static void t_assign_self() {
    linkedListType<int> a;
    fill(a, {1, 2, 3});
    linkedListType<int>& ref = a;
    a = ref;                                           // self-assignment
    checkStructure(a, "after a = a");
    CHECK_EQ(vals(a), V({1, 2, 3}));
}
static void t_assign_chain() {
    linkedListType<int> a, b, c;
    fill(a, {5, 6});
    const linkedListType<int>* ret = &(b = a);
    if (ret != &b) FAIL("operator= must return *this");
    c = b = a;
    checkStructure(c, "after c = b = a");
    CHECK_EQ(vals(c), V({5, 6}));
    linkedListType<int> empty;
    c = empty;                                         // assigning an empty list
    checkStructure(c, "after assigning an empty list");
    CHECK(c.isEmptyList());
}

// ---------------- Task 6 : reverse ----------------
static void t_reverse_basic() {
    linkedListType<int> l;
    fill(l, {1, 2, 3, 4, 5});
    l.reverse();
    checkStructure(l, "after reverse()");
    CHECK_EQ(vals(l), V({5, 4, 3, 2, 1}));
    CHECK_EQ(l.front(), 5);
    CHECK_EQ(l.back(), 1);
}
static void t_reverse_small() {
    linkedListType<int> e;
    e.reverse();
    checkStructure(e, "reverse() of an empty list");
    linkedListType<int> one;
    append(one, 7);
    one.reverse();
    checkStructure(one, "reverse() of one node");
    CHECK_EQ(vals(one), V({7}));
    linkedListType<int> two;
    fill(two, {1, 2});
    two.reverse();
    checkStructure(two, "reverse() of two nodes");
    CHECK_EQ(vals(two), V({2, 1}));
}
static void t_reverse_nodes() {
    Tracked::live = 0;
    {
        linkedListType<Tracked> l;
        for (int i = 1; i <= 6; i++) append(l, Tracked(i));
        vector<const void*> before = addrs(l);
        long liveBefore = Tracked::live;
        l.reverse();
        checkStructure(l, "after reverse()");
        vector<const void*> after = addrs(l);
        std::reverse(before.begin(), before.end());
        if (after != before || Tracked::live != liveBefore)
            FAIL("reverse() must re-use the SAME nodes and only change the links "
                 "(no new / delete, no copying values)");
    }
}
static void t_reverse_twice() {
    linkedListType<int> l;
    fill(l, {1, 2, 3});
    l.reverse();
    l.reverse();
    checkStructure(l, "after reverse() twice");
    CHECK_EQ(vals(l), V({1, 2, 3}));
    l.reverse();
    append(l, 0);                                   // uses `last`
    prepend(l, 4);
    checkStructure(l, "adding nodes at both ends after reverse()");
    CHECK_EQ(vals(l), V({4, 3, 2, 1, 0}));
}
static void t_reverse_speed() {
    linkedListType<int> l;
    const int N = 1000000;
    for (int i = 0; i < N; i++) append(l, i);
    l.reverse();                                       // recursion would overflow the stack
    checkStructure(l, "1,000,000-node list");
    CHECK_EQ(l.front(), N - 1);
    CHECK_EQ(l.back(), 0);
}

// ==========================================================
// TEST TABLE  (id, task title, description, points, function)
// ==========================================================
struct Test {
    const char* id;
    const char* task;
    const char* desc;
    int points;
    void (*fn)();
};

static const Test TESTS[] = {
    {"insertFirst.basic", "Task 1 - insertFirst() / insertLast()", "insertFirst: empty list, then in front",  4, t_insertFirst_basic},
    {"insertLast.basic",  "Task 1 - insertFirst() / insertLast()", "insertLast: empty list, then at the end",  4, t_insertLast_basic},
    {"insert.mixed",      "Task 1 - insertFirst() / insertLast()", "mixing both keeps first/last right",       3, t_insert_mixed},
    {"insertLast.speed",  "Task 1 - insertFirst() / insertLast()", "200,000 insertLast calls (O(1) each)",     4, t_insertLast_speed},

    {"insertAt.middle",   "Task 2 - insertAt()",  "insert in the middle",                          5, t_insertAt_middle},
    {"insertAt.front",    "Task 2 - insertAt()",  "insert at index 0 / into an empty list",        4, t_insertAt_front},
    {"insertAt.end",      "Task 2 - insertAt()",  "insert at index count (last is updated)",       3, t_insertAt_end},
    {"insertAt.invalid",  "Task 2 - insertAt()",  "invalid index leaves the list unchanged",       3, t_insertAt_invalid},

    {"removeAt.middle",   "Task 3 - removeAt()",  "remove from the middle",                        5, t_removeAt_middle},
    {"removeAt.first",    "Task 3 - removeAt()",  "remove the first / the only node",              4, t_removeAt_first},
    {"removeAt.last",     "Task 3 - removeAt()",  "remove the last node (last is updated)",        5, t_removeAt_last},
    {"removeAt.invalid",  "Task 3 - removeAt()",  "invalid index leaves the list unchanged",       3, t_removeAt_invalid},
    {"removeAt.memory",   "Task 3 - removeAt()",  "removed nodes are deleted (no leak)",           3, t_removeAt_memory},

    {"removeAll.basic",   "Task 4 - removeAll()", "removes every occurrence, keeps order",         4, t_removeAll_basic},
    {"removeAll.front",   "Task 4 - removeAll()", "item repeated at the front",                    3, t_removeAll_front},
    {"removeAll.back",    "Task 4 - removeAll()", "item repeated at the end (last is updated)",    4, t_removeAll_back},
    {"removeAll.allnone", "Task 4 - removeAll()", "all nodes match / none match / empty list",     3, t_removeAll_allnone},
    {"removeAll.memory",  "Task 4 - removeAll()", "removed nodes are deleted (no leak)",           2, t_removeAll_memory},
    {"removeAll.speed",   "Task 4 - removeAll()", "200,000 nodes in one O(n) pass",                4, t_removeAll_speed},

    {"copy.ctor",         "Task 5 - deep copy",   "copy constructor (copyList): new nodes",        3, t_copy_ctor},
    {"assign.basic",      "Task 5 - deep copy",   "b = a: new nodes, a unchanged",                 4, t_assign_basic},
    {"assign.replace",    "Task 5 - deep copy",   "b = a deletes b's old nodes (no leak)",         3, t_assign_replace},
    {"assign.self",       "Task 5 - deep copy",   "a = a leaves the list unchanged",               3, t_assign_self},
    {"assign.chain",      "Task 5 - deep copy",   "returns *this (c = b = a); empty list",         2, t_assign_chain},

    {"reverse.basic",     "Task 6 - reverse()",   "reverses 5 nodes, first/last swapped",          4, t_reverse_basic},
    {"reverse.small",     "Task 6 - reverse()",   "empty list, one node, two nodes",               3, t_reverse_small},
    {"reverse.nodes",     "Task 6 - reverse()",   "re-uses the same nodes (links only)",           3, t_reverse_nodes},
    {"reverse.twice",     "Task 6 - reverse()",   "reverse twice; adding nodes works afterwards",  2, t_reverse_twice},
    {"reverse.speed",     "Task 6 - reverse()",   "1,000,000 nodes (no recursion)",                3, t_reverse_speed},
};
static const int NUM_TESTS = (int)(sizeof(TESTS) / sizeof(TESTS[0]));

// ==========================================================
// RUNNER
// ==========================================================
// Runs one test, protected against exceptions, crashes and infinite loops.
// Returns true on pass; otherwise `gMsg` explains why it failed.
static bool runTest(const Test& t) {
    gSig = 0;
    gMsg.clear();
    gPassed = 0;

#ifdef _WIN32
    signal(SIGSEGV, onSignal);
    signal(SIGABRT, onSignal);
    signal(SIGFPE, onSignal);
#else
    // Handlers run on their own stack, so even a stack overflow (deep
    // recursion) is caught and reported instead of killing the grader.
    static char altStack[1 << 16];
    stack_t ss;
    ss.ss_sp = altStack;
    ss.ss_size = sizeof(altStack);
    ss.ss_flags = 0;
    sigaltstack(&ss, nullptr);
    struct sigaction sa;
    sa.sa_handler = onSignal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_ONSTACK | SA_NODEFER;
    for (int s : {SIGSEGV, SIGABRT, SIGFPE, SIGBUS, SIGALRM})
        sigaction(s, &sa, nullptr);
    alarm(3);                                     // 3 second limit per test
#endif

    // hide anything the student's code prints while a test runs
    ostringstream sink;
    streambuf* oldOut = cout.rdbuf(sink.rdbuf());
    streambuf* oldErr = cerr.rdbuf(sink.rdbuf());
#ifndef _WIN32
    // also silence messages written straight to stderr (e.g. by assert())
    int savedErrFd = dup(2);
    int devNull = open("/dev/null", O_WRONLY);
    if (devNull >= 0) { dup2(devNull, 2); close(devNull); }
#endif

    if (GR_SETJMP(gJmp) == 0) {
        try {
            t.fn();
            gPassed = 1;
        } catch (const Failure& f) {
            gMsg = f.msg;
        } catch (const exception& e) {
            gMsg = string("exception thrown: ") + e.what();
        } catch (...) {
            gMsg = "unknown exception thrown";
        }
    } else {
        // we got here through a signal handler
        if (gSig == SIGABRT)
            gMsg = "program aborted (failed assert(), double delete or corrupted memory)";
        else if (gSig == SIGSEGV)
            gMsg = "crashed (segmentation fault) - a nullptr or deleted node was used, "
                   "or recursion was too deep";
#ifndef _WIN32
        else if (gSig == SIGBUS)
            gMsg = "crashed (bus error) - a bad pointer was used";
#endif
        else if (gSig == SIGFPE)
            gMsg = "crashed (arithmetic error)";
        else
            gMsg = "timed out after 3 s - infinite loop, a cycle in the links, or a too slow (not O(n)) solution";
    }

#ifndef _WIN32
    alarm(0);
#endif
    cout.rdbuf(oldOut);
    cerr.rdbuf(oldErr);
#ifndef _WIN32
    if (savedErrFd >= 0) { dup2(savedErrFd, 2); close(savedErrFd); }
#endif
    return gPassed == 1;
}

} // namespace grader

int main(int argc, char** argv) {
    using namespace grader;

    // ./grader --list           -> "id<TAB>points<TAB>description" per test
    if (argc >= 2 && string(argv[1]) == "--list") {
        for (int i = 0; i < NUM_TESTS; i++)
            cout << TESTS[i].id << "\t" << TESTS[i].points << "\t" << TESTS[i].desc << "\n";
        return 0;
    }

    // ./grader --test <id>      -> used by the autograder: exit code 0 = pass
    if (argc >= 3 && string(argv[1]) == "--test") {
        for (int i = 0; i < NUM_TESTS; i++) {
            if (string(argv[2]) == TESTS[i].id) {
                bool ok = runTest(TESTS[i]);
                if (ok) {
                    cout << "PASS " << TESTS[i].id << " (" << TESTS[i].points << " pts): " << TESTS[i].desc << endl;
                    return 0;
                }
                cout << "FAIL " << TESTS[i].id << " (0/" << TESTS[i].points << " pts): " << TESTS[i].desc
                     << "\n      " << gMsg << endl;
                return 1;
            }
        }
        cout << "unknown test id: " << argv[2] << endl;
        return 2;
    }

    // ./grader                  -> full grade report for the student
    int earned = 0, total = 0;
    string lastTask;
    cout << "\n==================== LAB 5 - Linked List : Grade Report ====================\n";
    for (int i = 0; i < NUM_TESTS; i++) {
        const Test& t = TESTS[i];
        if (lastTask != t.task) {
            int groupPts = 0;
            for (int j = 0; j < NUM_TESTS; j++)
                if (string(TESTS[j].task) == t.task) groupPts += TESTS[j].points;
            cout << "\n" << t.task << "   (" << groupPts << " pts)\n";
            lastTask = t.task;
        }
        bool ok = runTest(t);
        total += t.points;
        if (ok) earned += t.points;
        cout << "  [" << (ok ? "PASS" : "FAIL") << "] "
             << setw(2) << (ok ? t.points : 0) << "/" << setw(2) << left << t.points << right
             << "  " << t.desc << "\n";
        if (!ok) cout << "         -> " << gMsg << "\n";
    }
    cout << "\n----------------------------------------------------------------------------\n";
    cout << "  TOTAL: " << earned << " / " << total << "\n";
    cout << "============================================================================\n";
    cout << "(This is the same test set the official autograder uses.)\n";
    return 0;
}
