/*
================================================================================
                    LEETCODE #1207 — UNIQUE NUMBER OF OCCURRENCES
================================================================================

Topic:
    Hashing
    Frequency Counting
    Hash Map
    Hash Set

Difficulty:
    Easy

Language:
    C++

Core Pattern:
    Frequency Map + Set of Frequencies

Problem Link:
    https://leetcode.com/problems/unique-number-of-occurrences/


================================================================================
1. PROBLEM STATEMENT — UNDERSTANDING THE REQUIREMENT
================================================================================

We are given an integer array named arr.

Our task is to determine whether the number of occurrences (frequency) of
every distinct value in the array is unique.

In simpler words:

    1. Count how many times each distinct number appears.
    2. Collect the frequencies of all distinct numbers.
    3. Check whether any frequency appears more than once.
    4. If every frequency is different, return true.
    5. Otherwise, return false.

IMPORTANT:

We are NOT checking whether the original array elements are unique.

We are checking whether their FREQUENCIES are unique.


EXAMPLE 1:

Input:
    arr = [1, 2, 2, 1, 1, 3]

Frequency calculation:

    Number 1 appears 3 times.
    Number 2 appears 2 times.
    Number 3 appears 1 time.

Frequency map:

    1 -> 3
    2 -> 2
    3 -> 1

The resulting frequencies are:

    [3, 2, 1]

All frequencies are unique.

Output:
    true


EXAMPLE 2:

Input:
    arr = [1, 2]

Frequency calculation:

    1 -> 1
    2 -> 1

Both distinct numbers have the same frequency: 1.

Therefore, the frequencies are not unique.

Output:
    false


EXAMPLE 3:

Input:
    arr = [1, 1, 2, 2, 2, 3]

Frequency calculation:

    1 -> 2
    2 -> 3
    3 -> 1

Frequencies:

    [2, 3, 1]

All frequencies are different.

Output:
    true


================================================================================
2. INITIAL OBSERVATIONS — HOW WE APPROACHED THE PROBLEM
================================================================================

Before writing code, we needed to understand what information the problem
required us to maintain.

There were two separate operations:

    A. Calculate the frequency of every distinct element.
    B. Determine whether any two frequencies are equal.

Instead of trying to perform both operations using complicated nested loops,
we identified two suitable data structures.

DATA STRUCTURE 1: unordered_map<int, int>

Purpose:
    To count the occurrences of every distinct number.

Declaration:

    unordered_map<int, int> freqMap;

Structure:

    Key   = Original array element.
    Value = Frequency of that element.

For example:

    arr = [4, 4, 5, 5, 5, 7]

The map will logically contain:

    4 -> 2
    5 -> 3
    7 -> 1

Why unordered_map?

    - It stores key-value pairs.
    - Every key is unique.
    - It allows us to maintain a count for each distinct number.
    - Average insertion and lookup time is O(1).

DATA STRUCTURE 2: unordered_set<int>

Purpose:
    To detect whether a frequency has already appeared.

Declaration:

    unordered_set<int> s;

The set stores frequencies, NOT original array elements.

For example:

    If the map contains:

        4 -> 2
        5 -> 3
        7 -> 1

    The set will contain:

        {2, 3, 1}

Before inserting a frequency, we check whether it already exists.

If it already exists, two distinct numbers have the same frequency.

Therefore, we return false.


THE CENTRAL IDEA:

    unordered_map:
        Counts occurrences of original elements.

    unordered_set:
        Detects duplicate occurrence counts.

This separation makes the solution simple, efficient, and easy to understand.


================================================================================
3. WHY DID WE CHOOSE THIS APPROACH?
================================================================================

Let's consider a few possible approaches.

APPROACH A — Nested Loops

We could count occurrences manually and compare every frequency against
every other frequency.

However, this would require repeated traversals and could lead to O(n^2)
or worse, depending on implementation.

APPROACH B — Sorting

We could calculate frequencies, store them in a vector, sort that vector,
and check adjacent elements.

This would work, but sorting introduces O(k log k) time.

APPROACH C — Hash Map + Hash Set

We use:

    unordered_map<int, int>
    unordered_set<int>

The map calculates frequencies.

The set checks whether those frequencies are unique.

Both structures provide average O(1) insertion and lookup.

Therefore, this approach gives us average O(n) time complexity.

WE CHOSE APPROACH C.

Reason:

    - Simple implementation.
    - No unnecessary nested loops.
    - Efficient frequency calculation.
    - Efficient duplicate detection.
    - Average linear time complexity.


================================================================================
4. STEP-BY-STEP ALGORITHM
================================================================================

STEP 1:

Create an empty unordered_map.

    unordered_map<int, int> freqMap;

This map will store each distinct number and its frequency.

STEP 2:

Create an empty unordered_set.

    unordered_set<int> s;

This set will store frequencies that we have already encountered.

STEP 3:

Calculate the frequency of every array element.

    for (int i = 0; i < n; i ++) {
        freqMap[arr[i]] ++;
    }

What happens here?

    freqMap[arr[i]]++

The expression accesses the map entry corresponding to arr[i].

If the key does not exist:

    - operator[] creates the key.
    - Its integer value is initially zero.
    - The increment operator increases it to one.

If the key already exists:

    - Its existing frequency is incremented.

After this loop, the map contains the correct frequency of every distinct
array element.

STEP 4:

Traverse the frequency map.

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++)

Here:

    it is an iterator pointing to a key-value pair.

We can access:

    it->first

This represents the original array element.

And:

    it->second

This represents the frequency of that element.

STEP 5:

Check whether the current frequency already exists in the set.

    if (s.find(it->second) != s.end())

Understanding this condition:

    s.find(value)

Searches for the given value inside the unordered_set.

If the value exists:

    find() returns an iterator pointing to that element.

If the value does not exist:

    find() returns s.end().

Therefore:

    s.find(it->second) != s.end()

Means:

    The current frequency has already been encountered.

If this condition is true:

    return false;

Because we have found two distinct elements with the same frequency.

STEP 6:

If the frequency does not already exist, insert it.

    else {
        s.insert(it->second);
    }

This records the frequency so that future iterations can detect it.

STEP 7:

If the entire frequency map is processed without finding a duplicate,
return true.

    return true;


================================================================================
5. COMPLETE DRY RUN — EXAMPLE 1
================================================================================

INPUT:

    arr = [1, 2, 2, 1, 1, 3]

Initially:

    freqMap = {}
    s = {}

----------------------------------------
PHASE A — BUILDING THE FREQUENCY MAP
----------------------------------------

Iteration 1:

    i = 0
    arr[i] = 1

    freqMap[1]++

Map:

    1 -> 1


Iteration 2:

    i = 1
    arr[i] = 2

    freqMap[2]++

Map:

    1 -> 1
    2 -> 1


Iteration 3:

    i = 2
    arr[i] = 2

    freqMap[2]++

Map:

    1 -> 1
    2 -> 2


Iteration 4:

    i = 3
    arr[i] = 1

    freqMap[1]++

Map:

    1 -> 2
    2 -> 2


Iteration 5:

    i = 4
    arr[i] = 1

    freqMap[1]++

Map:

    1 -> 3
    2 -> 2


Iteration 6:

    i = 5
    arr[i] = 3

    freqMap[3]++

Map:

    1 -> 3
    2 -> 2
    3 -> 1


FINAL FREQUENCY MAP:

    1 -> 3
    2 -> 2
    3 -> 1


----------------------------------------
PHASE B — CHECKING FREQUENCY UNIQUENESS
----------------------------------------

Initially:

    s = {}


Suppose the unordered_map visits:

    1 -> 3

Current frequency:

    it->second = 3

Check:

    s.find(3) != s.end()

Result:

    false

Frequency 3 is not present.

Insert:

    s.insert(3)

Set:

    s = {3}


Next entry:

    2 -> 2

Current frequency:

    it->second = 2

Check:

    s.find(2) != s.end()

Result:

    false

Frequency 2 is not present.

Insert:

    s.insert(2)

Set:

    s = {3, 2}


Next entry:

    3 -> 1

Current frequency:

    it->second = 1

Check:

    s.find(1) != s.end()

Result:

    false

Frequency 1 is not present.

Insert:

    s.insert(1)

Set:

    s = {3, 2, 1}


The map has been completely traversed.

No duplicate frequency was found.

FINAL OUTPUT:

    true


IMPORTANT:

The actual iteration order of an unordered_map is not guaranteed.

The map could visit the entries in another order.

That does not affect the result because we only care whether any frequency
appears more than once.


================================================================================
6. COMPLETE DRY RUN — EXAMPLE 2
================================================================================

INPUT:

    arr = [1, 2, 3, 3]

PHASE A — FREQUENCY MAP:

    1 -> 1
    2 -> 1
    3 -> 2

PHASE B — SET CHECKING:

Initially:

    s = {}


First frequency:

    1

It is not present.

Insert:

    s = {1}


Second frequency:

    1

Check:

    s.find(1) != s.end()

This time the condition is TRUE.

Why?

Because frequency 1 was already inserted while processing the first element.

Therefore, two distinct numbers have the same frequency.

Immediately execute:

    return false;


The third entry does not need to be processed.

FINAL OUTPUT:

    false


================================================================================
7. IMPORTANT C++ CONCEPTS USED IN THIS SOLUTION
================================================================================

A. unordered_map<int, int>
--------------------------

Declaration:

    unordered_map<int, int> freqMap;

An unordered_map stores key-value pairs.

For our problem:

    Key   = Number from the array.
    Value = Number of occurrences.

Example:

    freqMap[10] = 4;

Means:

    The number 10 appears four times.

Average complexity:

    Insertion: O(1)
    Lookup:    O(1)
    Deletion:  O(1)

These are average-case complexities. Worst-case behavior can be slower.


B. unordered_set<int>
---------------------

Declaration:

    unordered_set<int> s;

An unordered_set stores unique values.

Example:

    s.insert(3);
    s.insert(5);
    s.insert(3);

The set logically contains:

    {3, 5}

The second insertion of 3 does not create another copy.

In our problem, this property helps us identify duplicate frequencies.


C. operator[] in unordered_map
-------------------------------

Expression:

    freqMap[arr[i]]++;

This is one of the most useful frequency-counting expressions in C++.

If the key does not exist, operator[] creates it with a default-initialized
integer value of zero.

Then ++ increments it.

For example:

    freqMap[7]++;

First execution:

    freqMap[7] = 1

Second execution:

    freqMap[7] = 2

Third execution:

    freqMap[7] = 3


D. auto
-------

In:

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++)

The auto keyword allows the compiler to determine the iterator's type.

It avoids writing the longer iterator type explicitly.

For this problem, auto makes the code cleaner.


E. Iterators and the arrow operator
-----------------------------------

An iterator points to an element inside a container.

For an unordered_map, each element is a key-value pair.

We access its members using:

    it->first
    it->second

Meaning:

    it->first  = key
    it->second = mapped value

In our solution:

    it->first  = original array number
    it->second = frequency of that number


F. find() and end()
-------------------

Expression:

    s.find(it->second) != s.end()

This checks whether a frequency is already present.

If find() returns end(), the element was not found.

If find() returns something other than end(), the element was found.

This is a common C++ pattern for searching inside associative containers.


G. Early Return
---------------

When we find a repeated frequency:

    return false;

We immediately terminate the function.

There is no reason to continue because the condition has already been
violated.

This is called early termination or early return.


================================================================================
8. ISSUES, COMMON MISTAKES, AND IMPORTANT REASONING
================================================================================

In this problem, our final solution was correct and accepted.

There was no major implementation bug in the submitted code.

However, there are several details that are important to understand deeply.


ISSUE 1 — WHAT SHOULD THE SET STORE?
------------------------------------

We have two values available from each map entry:

    it->first
    it->second

A common mistake would be to insert:

    s.insert(it->first);

But that would store the original array elements.

That is not what the problem asks us to compare.

We need to compare frequencies.

Therefore, the correct expression is:

    s.insert(it->second);


ISSUE 2 — WHY NOT USE A SECOND MAP?
-----------------------------------

We could use another unordered_map to count how many times each frequency
appears.

But that would be unnecessary.

We only need to know whether a frequency has appeared before.

We do not need to know how many times it appeared.

Therefore, an unordered_set is the better fit.


ISSUE 3 — WHY RETURN FALSE IMMEDIATELY?
---------------------------------------

Suppose we have:

    s = {2, 3, 1}

And the next frequency is:

    2

We already know that the uniqueness condition is violated.

Continuing the loop cannot change that fact.

Therefore:

    return false;

is both correct and efficient.


ISSUE 4 — DOES UNORDERED_MAP MAINTAIN INSERTION ORDER?
------------------------------------------------------

No.

An unordered_map does not guarantee insertion order or sorted order.

For example, these are all possible logical iteration orders:

    1 -> 3
    2 -> 2
    3 -> 1

Or:

    3 -> 1
    1 -> 3
    2 -> 2

The algorithm works correctly regardless of the order.


ISSUE 5 — CAN TWO DIFFERENT NUMBERS HAVE THE SAME FREQUENCY?
------------------------------------------------------------

Yes.

For example:

    arr = [5, 5, 8, 8]

Frequencies:

    5 -> 2
    8 -> 2

The answer is false.

This is exactly the situation our set detects.


ISSUE 6 — WHAT IF THE ARRAY IS EMPTY?
-------------------------------------

If arr is empty:

    freqMap remains empty.
    The second loop never executes.
    The function reaches return true.

This is consistent with the uniqueness condition: there are no frequencies
that violate it.


ISSUE 7 — WHAT IF THERE IS ONLY ONE DISTINCT ELEMENT?
-----------------------------------------------------

Example:

    arr = [9, 9, 9, 9]

Frequency map:

    9 -> 4

Only one frequency exists.

There cannot be a duplicate frequency among distinct values.

Therefore, the answer is true.


================================================================================
9. CORRECTNESS PROOF
================================================================================

We can establish correctness in two parts.


PART A — THE FREQUENCY MAP IS CORRECT
-------------------------------------

The first loop visits every array element exactly once.

For each element arr[i], the statement:

    freqMap[arr[i]]++;

increments the count associated with that element.

Therefore, after the loop completes:

    freqMap[x] = number of occurrences of x in arr.

The map contains the correct frequency for every distinct array value.


PART B — THE SET CORRECTLY DETECTS DUPLICATE FREQUENCIES
--------------------------------------------------------

During the second loop, every distinct array value contributes its frequency
to the set.

For each frequency:

    Case 1:
        The frequency is already in the set.

        This means an earlier distinct array value had the same frequency.

        Therefore, the condition is violated.

        Returning false is correct.


    Case 2:
        The frequency is not in the set.

        This means no previously processed distinct value had this frequency.

        We insert it into the set and continue.


If the entire map is processed without finding a repeated frequency,
every distinct array value has a different frequency.

Therefore, returning true is correct.


CONCLUSION:

The algorithm returns false if and only if two distinct array values share
the same frequency.

Otherwise, it returns true.

Hence, the algorithm is correct.


================================================================================
10. TIME COMPLEXITY ANALYSIS — DETAILED
================================================================================

Let:

    n = Total number of elements in the input array.
    k = Number of distinct elements in the array.

Obviously:

    k <= n


FIRST LOOP — BUILDING THE FREQUENCY MAP
---------------------------------------

Code:

    for (int i = 0; i < n; i ++) {
        freqMap[arr[i]] ++;
    }

The loop executes exactly n times.

Each unordered_map access and update takes O(1) average time.

Therefore:

    Average time complexity = O(n)


SECOND LOOP — CHECKING FREQUENCY UNIQUENESS
--------------------------------------------

Code:

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {
        if (s.find(it->second) != s.end()) {
            return false;
        }
        else {
            s.insert(it->second);
        }
    }

The map contains k distinct keys.

Therefore, this loop executes at most k times.

For every iteration:

    - unordered_set::find() takes O(1) average time.
    - unordered_set::insert() takes O(1) average time.

Therefore:

    Average time complexity = O(k)


TOTAL AVERAGE TIME COMPLEXITY
-----------------------------

    O(n) + O(k)

Since:

    k <= n

We can simplify:

    O(n + k) = O(n)


FINAL TIME COMPLEXITY:

    Average Case: O(n)


WORST-CASE CONSIDERATION:

unordered_map and unordered_set are hash-based containers.

In pathological cases involving many hash collisions, individual operations
may take O(n) time.

Consequently, the theoretical worst-case time can reach O(n^2).

For normal expected hash-table behavior, the solution runs in average O(n).


================================================================================
11. SPACE COMPLEXITY ANALYSIS — DETAILED
================================================================================

We use two additional data structures.


A. FREQUENCY MAP
----------------

    unordered_map<int, int> freqMap;

It stores one entry for every distinct array element.

If there are k distinct values:

    Space = O(k)


B. FREQUENCY SET
----------------

    unordered_set<int> s;

It stores the distinct frequencies encountered during map traversal.

There can be at most k different frequencies because the map has k entries.

Therefore:

    Space = O(k)


TOTAL AUXILIARY SPACE
---------------------

    O(k) + O(k) = O(k)

Since:

    k <= n

The space is also bounded by O(n).


FINAL SPACE COMPLEXITY:

    O(k) auxiliary space.
    O(n) in terms of the maximum input size.


IMPORTANT:

The input array is not counted as auxiliary space.

The map and set are additional memory used by our algorithm.


================================================================================
12. ALTERNATIVE APPROACHES
================================================================================

ALTERNATIVE 1 — FREQUENCY MAP + SORTING
---------------------------------------

We can:

    1. Build the frequency map.
    2. Store all frequencies in a vector.
    3. Sort the vector.
    4. Check adjacent values.
    5. If two adjacent values are equal, return false.

Example:

    Frequencies = [3, 1, 2]

After sorting:

    [1, 2, 3]

No adjacent duplicates exist.

Return true.

Complexity:

    Frequency counting: O(n)
    Sorting: O(k log k)
    Checking: O(k)

Total:

    O(n + k log k)

This works, but our unordered_set approach gives expected O(n) time.


ALTERNATIVE 2 — NESTED LOOPS
----------------------------

We could compare every frequency against every other frequency.

However, this requires approximately:

    O(k^2)

comparisons in the worst case.

It is less efficient than using a hash set.


ALTERNATIVE 3 — FREQUENCY MAP + UNORDERED SET
---------------------------------------------

This is OUR chosen approach.

    1. Build frequency map.
    2. Traverse its entries.
    3. Search the set for each frequency.
    4. Return false if already present.
    5. Otherwise insert the frequency.

Average complexity:

    Time:  O(n)
    Space: O(k)

This is the approach used in our accepted solution.


================================================================================
13. FINAL CODE WALKTHROUGH
================================================================================

Let's understand the complete code one final time.


DECLARATIONS:

    unordered_map<int, int> freqMap;
    unordered_set<int> s;
    int n = arr.size();

We create:

    - A map to count occurrences.
    - A set to track previously seen frequencies.
    - An integer to store the array size.


FIRST LOOP:

    for (int i = 0; i < n; i ++) {
        freqMap[arr[i]] ++;
    }

This calculates the frequency of every distinct number.


SECOND LOOP:

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {

We traverse the map using an iterator.


CONDITION:

    if (s.find(it->second) != s.end()) {
        return false;
    }

We check whether the current frequency already exists.

If yes, the frequency is repeated, so return false.


ELSE:

    else {
        s.insert(it->second);
    }

If the frequency is new, record it in the set.


FINAL RETURN:

    return true;

If execution reaches this statement, all frequencies were unique.


================================================================================
14. WHAT WE LEARNED FROM THIS PROBLEM
================================================================================

1. How to use unordered_map for frequency counting.

2. How operator[] automatically creates a default-initialized map entry.

3. How to increment frequencies using:

       freqMap[arr[i]]++;

4. How to use unordered_set to detect duplicate values.

5. How to search using find() and end().

6. How to traverse an unordered_map using iterators.

7. How to access map entries using:

       it->first
       it->second

8. Why unordered_map iteration order does not affect correctness.

9. How early return can prevent unnecessary processing.

10. How to combine two hash-based data structures to solve a problem
    efficiently.

MOST IMPORTANT PATTERN:

    unordered_map + unordered_set

    First:
        Calculate frequencies.

    Then:
        Check whether the frequencies themselves are unique.


================================================================================
15. INTERVIEW EXPLANATION — HOW TO PRESENT THIS SOLUTION
================================================================================

If an interviewer asks:

"How would you solve Unique Number of Occurrences?"

A strong explanation would be:

"I would use an unordered_map to calculate the frequency of each distinct
element in the array.

After building the frequency map, I would traverse its entries and maintain
an unordered_set of frequencies that I have already encountered.

For each map entry, I would check whether its frequency already exists in
the set.

If it does, that means two distinct elements have the same frequency, so
I would immediately return false.

Otherwise, I would insert that frequency into the set.

If the traversal finishes without finding a duplicate frequency, I would
return true.

The expected time complexity is O(n), and the auxiliary space complexity
is O(k), where k is the number of distinct elements."


================================================================================
16. PERSONAL PRACTICE RECORD
================================================================================

Problem:
    LeetCode #1207 — Unique Number of Occurrences

Topic:
    Hashing and Frequency Counting

Difficulty:
    Easy

Approach:
    unordered_map + unordered_set

Implementation:
    Independently implemented by the learner.

Result:
    Accepted on LeetCode.

Key Learning:
    Using a set of frequencies to detect whether occurrence counts repeat.

Reflection:
    This problem strengthens the foundation of hash-based frequency counting.
    The same map-and-set pattern can be useful in many other DSA problems.


================================================================================
17. ORIGINAL ACCEPTED SOLUTION — PRESERVED
================================================================================

The following is the original solution submitted by the learner.
The implementation is preserved without changing its logic.

================================================================================
*/

#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

class Solution {
public:
    bool uniqueOccurrences(vector<int>& arr) {
        unordered_map<int, int> freqMap;
        unordered_set<int> s;
        int n = arr.size();

        for (int i = 0; i < n; i ++) {
            freqMap[arr[i]] ++;
        }

        for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {
            if (s.find(it->second) != s.end()) {
                return false;
            }

            else {
                s.insert(it->second);
            }
        }

        return true;
    }
};

/*
================================================================================
                         END OF LEETCODE #1207 NOTES
================================================================================
*/