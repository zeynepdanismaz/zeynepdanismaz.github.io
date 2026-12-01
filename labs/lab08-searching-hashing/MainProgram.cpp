/************************************************************
CMP2003 - Data Structures
LAB 8 - Searching and Hashing
------------------------------------------------------------
THIS IS THE ONLY FILE YOU EDIT AND SUBMIT.
Build & run (no other files needed):
    make run
or  g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main
The program compiles and runs from the start: unfinished
functions just print a "not implemented" message in main().
Push to GitHub to get your score (see 'Releases').
YOUR TASKS  (about 60 minutes in total - do them in order)
  PART A - SEARCHING                                 (25 min)
    Q1 - seqSearch            (any array)       5 min  10 pts
    Q2 - binarySearch         (sorted array)   10 min  15 pts
    Q3 - interpolationSearch  (sorted array)   10 min  15 pts
  PART B - HASHING                                   (35 min)
    Q4 - hashTable::insert    (linear probing) 12 min  20 pts
    Q5 - hashTable::search    (linear probing)  8 min  15 pts
    Q6 - chainHashTable::insert  (chaining)     8 min  15 pts
    Q7 - chainHashTable::search  (chaining)     7 min  10 pts
RULES (the tests check them)
  - every search returns the INDEX of the item, or -1 if the
    item is not in the list
  - comparisons: add 1 EVERY TIME you look at an element of
    the list (list[i], list[mid], list[pos]) to compare it
    with item. Start from 0.
  - insert of a key that is already in the table, or into a
    FULL table: print a message to cerr and change nothing
  - no std::vector, std::map, std::unordered_map, std::find,
    std::binary_search or other STL helpers in your solution
************************************************************/
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;
// ##########################################################
//  PART A - SEARCHING
// ##########################################################
// ----------------------------------------------------------
// Q1 - Sequential (linear) search  (10 pts)          O(n)
// Look at list[0], list[1], ... until you find item.
// The list does NOT have to be sorted.
//
//   list: [7][3][9][4]    item = 9  ->  returns 2, comparisons = 3
//   list: [7][3][9][4]    item = 5  ->  returns -1, comparisons = 4
// ----------------------------------------------------------
int seqSearch(const int list[], int length, int item, int& comparisons) {
   comparisons = 0;
   // TODO
for(int i=0;i<length;i++){
     comparisons++;  
      if(list[i]==item)
        return i;
}
   return -1;
}
// ----------------------------------------------------------
// Q2 - Binary search  (15 pts)                     O(log n)
// The list IS sorted (smallest first).
//   first = 0, last = length - 1
//   while first <= last:
//       mid = (first + last) / 2
//       list[mid] == item -> found, return mid
//       list[mid] >  item -> continue in the LEFT half  (last  = mid - 1)
//       list[mid] <  item -> continue in the RIGHT half (first = mid + 1)
// Add 1 to comparisons each time you look at list[mid].
//
//   list: [2][5][8][12][16][23][38]   item = 23
//   mid = 3 (12 < 23) -> mid = 5 (23 found)   returns 5, comparisons = 2
// ----------------------------------------------------------
int binarySearch(const int list[], int length, int item, int& comparisons) {
   comparisons = 0;
   // TODO
   int first=0,last=length-1;
   while(first<=last){
       int mid=(first+last)/2;
       comparisons++;
       if(list[mid]==item)
           return mid;
       else if(list[mid]>item)
           last=mid-1;
       else
           first=mid+1;
}
   return -1;
}
// ----------------------------------------------------------
// Q3 - Interpolation search  (15 pts)
// The list IS sorted. Like binary search, but instead of always
// looking in the middle, GUESS where item should be from its value
// (like opening a dictionary near the end for a word with 'w'):
//
//   pos = low + (item - list[low]) * (high - low) / (list[high] - list[low])
//
//   low = 0, high = length - 1
//   while low <= high  AND  list[low] <= item <= list[high]:
//       if list[low] == list[high]: pos = low      (do NOT divide by 0!)
//       else                        pos = formula above
//       list[pos] == item -> found, return pos
//       list[pos] <  item -> low  = pos + 1
//       list[pos] >  item -> high = pos - 1
// Add 1 to comparisons each time you look at list[pos].
//
//   list: [10][20][30][40][50][60][70]   item = 60
//   pos = 0 + (60 - 10) * 6 / (70 - 10) = 5   found at once!
//   returns 5, comparisons = 1   (binary search needs 3)
// On evenly spread values it is about O(log log n).
// ----------------------------------------------------------
int interpolationSearch(const int list[], int length, int item, int& comparisons) {
   comparisons = 0;
   // TODO
  int low=0,high=length-1;
   while(low<=high&&item>=list[low]&&item<=list[high]){
       int pos;
       if(list[low]==list[high])
           pos=low;
       else
           pos=low+(item-list[low])*(high-low)/(list[high]-list[low]);
       comparisons++;
       if(list[pos]==item)
           return pos;
       else if(list[pos]<item)
           low=pos+1;
       else
           high=pos-1;
   }
   return -1;
}

// ##########################################################
//  PART B - HASHING
// ##########################################################
//
//  A hash table stores each key at index  hashFunction(key):
//      hashFunction(key) = key % HTSize
//  so searching is (almost) O(1): we jump straight to the slot.
//  Two keys with the same index -> COLLISION. Two ways to fix it:
//
//  1) LINEAR PROBING (Q4, Q5): if the slot is taken, try the next one
//     (index + 1) % HTSize, then the next ... until a free slot.
//     Keys are >= 0;  -1 means the slot is EMPTY.
//
//     HTSize = 13, insert 18, 44, 31:   18 % 13 = 5, 44 % 13 = 5, 31 % 13 = 5
//       index:  0   1   2   3   4   5   6   7  ...
//       table: -1  -1  -1  -1  -1  18  44  31  ...
//
//  2) CHAINING (Q6, Q7): every slot holds a LINKED LIST of the keys
//     with that index. A new key goes to the FRONT of its list.
//
//     HTSize = 7, insert 50, 85, 92:   all have index 1
//       [1]: 92 -> 85 -> 50 -> nullptr
//
const int EMPTY = -1;
// ==========================================================
//  hashTable - linear probing
// ==========================================================
class hashTable {
public:
   hashTable(int size = 13);
   ~hashTable();
   hashTable(const hashTable&) = delete;              // copying is not part of this lab
   hashTable& operator=(const hashTable&) = delete;
   int  hashFunction(int key) const { return key % HTSize; }   // given
   int  size() const { return length; }                         // given
   bool isFull() const { return length == HTSize; }             // given
   void print() const;                                          // given
   void insert(int key);           // Q4
   int  search(int key) const;     // Q5  (index of key, or -1)
protected:
   int  HTSize;     // number of slots
   int  length;     // number of keys stored
   int* table;      // table[i] == EMPTY (-1) means slot i is free
};
// ---------- given ----------
hashTable::hashTable(int size) {
   HTSize = (size > 0) ? size : 13;
   length = 0;
   table = new int[HTSize];
   for (int i = 0; i < HTSize; i++)
       table[i] = EMPTY;
}
hashTable::~hashTable() { delete[] table; }
void hashTable::print() const {
   for (int i = 0; i < HTSize; i++) {
       cout << "[" << i << "] ";
       if (table[i] == EMPTY) cout << "-";
       else cout << table[i];
       cout << "   ";
   }
   cout << endl;
}
// ----------------------------------------------------------
// Q4 - insert with linear probing  (20 pts)
//   - table FULL               -> print an error to cerr, change nothing
//   - start at index = hashFunction(key)
//   - while table[index] is not EMPTY:
//         if table[index] == key -> duplicate: print an error to cerr,
//                                   change nothing
//         index = (index + 1) % HTSize        (wraps around to 0!)
//   - store the key in table[index], length++
// ----------------------------------------------------------
void hashTable::insert(int key) {
   // TODO
   if(length==HTSize){
       cerr<<"hash table is full!"<<endl;
       return;
   }
   int index=hashFunction(key);
   while(table[index]!=EMPTY){
   if(table[index]==key){
       cerr<<"Key is already in table"<<endl;
       return;
}
           index=(index+1)%HTSize;
}
   table[index]=key;
   length++;
}
// ----------------------------------------------------------
// Q5 - search with linear probing  (15 pts)
// Return the INDEX where key is stored, or -1.
//   - start at index = hashFunction(key), follow the same probe
//     sequence as insert: (index + 1) % HTSize
//   - an EMPTY slot means the key is not in the table: stop, return -1
//   - if the table is FULL you never meet an EMPTY slot: stop after
//     looking at HTSize slots (otherwise you loop forever!)
// ----------------------------------------------------------
int hashTable::search(int key) const {
   // TODO
  int index=hashFunction(key);
   for(int probes=0;probes<HTSize&&table[index]!=EMPTY;probes++){
       if(table[index]==key)
           return index;
       index=(index+1)%HTSize;
}
   return -1;
}
// ==========================================================
//  chainHashTable - chaining
// ==========================================================
struct nodeType {
   int info;
   nodeType* link;
};
class chainHashTable {
public:
   chainHashTable(int size = 7);
   ~chainHashTable();
   chainHashTable(const chainHashTable&) = delete;
   chainHashTable& operator=(const chainHashTable&) = delete;
   int  hashFunction(int key) const { return key % HTSize; }   // given
   int  size() const { return length; }                         // given
   void print() const;                                          // given
   void insert(int key);           // Q6
   bool search(int key) const;     // Q7
protected:
   int        HTSize;   // number of lists
   int        length;   // number of keys stored
   nodeType** table;    // table[i] = first node of list i (nullptr: empty list)
};
// ---------- given ----------
chainHashTable::chainHashTable(int size) {
   HTSize = (size > 0) ? size : 7;
   length = 0;
   table = new nodeType*[HTSize];
   for (int i = 0; i < HTSize; i++)
       table[i] = nullptr;
}
chainHashTable::~chainHashTable() {
   for (int i = 0; i < HTSize; i++) {
       nodeType* current = table[i];
       while (current != nullptr) {
           nodeType* temp = current;
           current = current->link;
           delete temp;
       }
   }
   delete[] table;
}
void chainHashTable::print() const {
   for (int i = 0; i < HTSize; i++) {
       cout << "[" << i << "]: ";
       for (nodeType* p = table[i]; p != nullptr; p = p->link)
           cout << p->info << " -> ";
       cout << "nullptr" << endl;
   }
}
// ----------------------------------------------------------
// Q6 - insert with chaining  (15 pts)
//   - index = hashFunction(key)
//   - walk the list table[index]: if key is already there, print an
//     error to cerr and change nothing
//   - otherwise put a NEW node at the FRONT of table[index], length++
//       (the table never gets full - lists just grow)
// ----------------------------------------------------------
void chainHashTable::insert(int key) {
   int index = hashFunction(key);
   for (nodeType* p = table[index]; p != nullptr; p = p->link) {
       if (p->info == key) {
           cerr << "KEY is already in the table" << endl;
           return;
       }
   }
   nodeType* newNode = new nodeType;
   newNode->info = key;
   newNode->link = table[index];
   table[index] = newNode;
   length++;
}
// ------------------------------------------------------------
// Q7 - search with chaining (10 pts)
// Return true if key is in the table. Only walk ONE list:
// the list at index hashFunction(key).
// ------------------------------------------------------------
bool chainHashTable::search(int key) const {
   for (nodeType* p = table[hashFunction(key)]; p != nullptr; p = p->link) {
       if (p->info == key) {
           return true;
       }
   }
   return false;
}

// ==========================================================
// EXAMPLE MAIN - try your functions here, add your own tests!
// (the tests compile this file without this main)
// ==========================================================
#ifndef AUTOGRADING
int main() {
   cout << "=== Q1-Q3: searching a sorted list of 1000 numbers ===" << endl;
   const int N = 1000;
   int list[N];
   for (int i = 0; i < N; i++)
       list[i] = 3 * i;                       // 0, 3, 6, ..., 2997
   int targets[] = { 2997, 1500, 1501 };      // last item, middle item, missing
   for (int item : targets) {
       cout << "search " << item << ":" << endl;
       int c = 0;
       try {
           int idx = seqSearch(list, N, item, c);
           cout << "  sequential    -> index " << idx << ", " << c << " comparisons" << endl;
       } catch (const exception& e) { cout << "  " << e.what() << endl; }
       try {
           int idx = binarySearch(list, N, item, c);
           cout << "  binary        -> index " << idx << ", " << c << " comparisons" << endl;
       } catch (const exception& e) { cout << "  " << e.what() << endl; }
       try {
           int idx = interpolationSearch(list, N, item, c);
           cout << "  interpolation -> index " << idx << ", " << c << " comparisons" << endl;
       } catch (const exception& e) { cout << "  " << e.what() << endl; }
   }
   cout << "\n=== Q4-Q5: linear probing (HTSize = 13) ===" << endl;
   try {
       hashTable ht(13);
       int keys[] = { 18, 41, 22, 44, 59, 32, 31, 73 };
       for (int k : keys) {
           ht.insert(k);
           cout << "insert " << k << " (hash " << ht.hashFunction(k) << ")" << endl;
       }
       ht.print();
       cout << "search 31 -> index " << ht.search(31) << endl;     // 10
       cout << "search 99 -> index " << ht.search(99) << endl;     // -1
   } catch (const exception& e) {
       cout << e.what() << endl;
   }
   cout << "\n=== Q6-Q7: chaining (HTSize = 7) ===" << endl;
   try {
       chainHashTable ch(7);
       int keys[] = { 50, 700, 76, 85, 92, 73, 101 };
       for (int k : keys)
           ch.insert(k);
       ch.print();
       cout << "search 85 -> " << (ch.search(85) ? "true" : "false") << endl;
       cout << "search 99 -> " << (ch.search(99) ? "true" : "false") << endl;
   } catch (const exception& e) {
       cout << e.what() << endl;
   }
   cout << "\n=== DONE ===  (push to GitHub to see your score)" << endl;
   return 0;
}
#endif
