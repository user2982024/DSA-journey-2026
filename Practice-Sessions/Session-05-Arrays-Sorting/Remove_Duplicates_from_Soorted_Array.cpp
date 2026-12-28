
/*
===============================================================================
                  LEETCODE #26 — REMOVE DUPLICATES FROM SORTED ARRAY
===============================================================================

TOPIC:
    Arrays

DSA PATTERN:
    Two Pointers
    In-place Array Modification
    Slow and Fast Pointer Technique

DIFFICULTY:
    Easy

APPROACH:
    Single-pass traversal using two pointers.

TIME COMPLEXITY:
    O(n)

AUXILIARY SPACE COMPLEXITY:
    O(1)

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

You are given an integer array nums sorted in non-decreasing order.

Your task is to remove the duplicates in-place so that each unique element
appears only once.

The relative order of the unique elements must remain the same.

Return the number of unique elements in nums.

IMPORTANT REQUIREMENTS:

1. Modify the original array.
2. Do not create another array to store unique elements.
3. The first k positions of nums must contain the unique elements.
4. Return k, the number of unique elements.
5. Anything beyond the first k positions does not matter.

Example 1:

Input:
    nums = [1, 1, 2]

Output:
    2

Modified array:
    [1, 2, _]

Explanation:
    There are two unique elements: 1 and 2.

Example 2:

Input:
    nums = [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]

Output:
    5

Modified array:
    [0, 1, 2, 3, 4, _, _, _, _, _]

Explanation:
    The five unique elements are:
    0, 1, 2, 3, 4.

===============================================================================
2. CORE CONCEPT — TWO POINTERS
===============================================================================

The key observation is that the array is already SORTED.

Because the array is sorted:

    All duplicate occurrences of a particular number are adjacent.

For example:

    [1, 1, 2, 2, 2, 3, 3, 4]

We do not need an unordered_set or another data structure to identify
duplicates.

We only need to compare the current element with the last unique element.

We use two pointers:

    i = Fast pointer
        Traverses the entire array.

    j = Slow pointer
        Tracks the index of the last unique element.

INITIALIZATION:

    int j = 0;

Why?

The first element is always unique when the input array is non-empty.

Therefore:

    nums[0] is our first unique element.

Initially:

    j = 0

    i = 0

===============================================================================
3. YOUR ACCEPTED SOLUTION
===============================================================================

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int n = nums.size();
        int j = 0;

        for (int i = 0; i < n; i ++) {
            if (nums[i] != nums[j]) {
                j ++;
                nums[j] = nums[i];
            }
        }

        return j + 1;
    }
};

This is your original accepted implementation.

Let's understand every important operation.

-------------------------------------------------------------------------------
4. STEP-BY-STEP ALGORITHM
-------------------------------------------------------------------------------

STEP 1:

    int n = nums.size();

Store the size of the input array.

STEP 2:

    int j = 0;

Initialize the slow pointer.

It represents the index of the last unique element.

STEP 3:

    for (int i = 0; i < n; i ++)

Use i to traverse the array from left to right.

STEP 4:

    if (nums[i] != nums[j])

Compare the current element with the last unique element.

There are two possibilities.

CASE A — CURRENT ELEMENT IS A DUPLICATE:

    nums[i] == nums[j]

This means the current value is already represented in our unique prefix.

We do nothing.

The fast pointer continues moving.

CASE B — CURRENT ELEMENT IS NEW:

    nums[i] != nums[j]

We have found a new unique value.

First:

    j ++;

Move the slow pointer one position forward.

Then:

    nums[j] = nums[i];

Place the newly discovered unique element at the next available position.

STEP 5:

    return j + 1;

Remember:

j stores an INDEX, not a COUNT.

Since array indices start from zero:

    Number of unique elements = Last unique index + 1

Therefore:

    return j + 1;

===============================================================================
5. DETAILED DRY RUN — EXAMPLE 1
===============================================================================

INPUT:

    nums = [1, 1, 2]

Initially:

    n = 3
    j = 0

ARRAY:

    Index:     0   1   2
    Value:     1   1   2
                ^
                j

ITERATION 1:

    i = 0

    nums[i] = nums[0] = 1
    nums[j] = nums[0] = 1

Comparison:

    1 != 1  -> FALSE

The current element is already represented.

No modification.

    j = 0

ARRAY:

    [1, 1, 2]

ITERATION 2:

    i = 1

    nums[i] = nums[1] = 1
    nums[j] = nums[0] = 1

Comparison:

    1 != 1  -> FALSE

Again, this is a duplicate.

No modification.

    j = 0

ARRAY:

    [1, 1, 2]

ITERATION 3:

    i = 2

    nums[i] = nums[2] = 2
    nums[j] = nums[0] = 1

Comparison:

    2 != 1  -> TRUE

We found a new unique element.

First:

    j ++;

    j = 1

Then:

    nums[j] = nums[i];

    nums[1] = nums[2];

The array becomes:

    [1, 2, 2]

Now:

    j = 1

LOOP ENDS.

RETURN:

    j + 1

    1 + 1 = 2

FINAL RESULT:

    k = 2

    nums = [1, 2, ...]

The first two positions contain the unique elements:

    [1, 2]

===============================================================================
6. DETAILED DRY RUN — EXAMPLE 2
===============================================================================

INPUT:

    nums = [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]

Initially:

    j = 0

Let's track every iteration.

-------------------------------------------------------------------------------
ITERATION 1
-------------------------------------------------------------------------------

i = 0

nums[i] = 0
nums[j] = 0

Comparison:

    0 != 0 -> FALSE

Duplicate.

j = 0

Array:

    [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]

-------------------------------------------------------------------------------
ITERATION 2
-------------------------------------------------------------------------------

i = 1

nums[i] = 0
nums[j] = 0

Comparison:

    0 != 0 -> FALSE

Duplicate.

j = 0

-------------------------------------------------------------------------------
ITERATION 3
-------------------------------------------------------------------------------

i = 2

nums[i] = 1
nums[j] = 0

Comparison:

    1 != 0 -> TRUE

New unique element found.

    j = 1

    nums[1] = nums[2]

Array:

    [0, 1, 1, 1, 1, 2, 2, 3, 3, 4]

-------------------------------------------------------------------------------
ITERATION 4
-------------------------------------------------------------------------------

i = 3

nums[i] = 1
nums[j] = 1

Comparison:

    1 != 1 -> FALSE

Duplicate.

j = 1

-------------------------------------------------------------------------------
ITERATION 5
-------------------------------------------------------------------------------

i = 4

nums[i] = 1
nums[j] = 1

Comparison:

    1 != 1 -> FALSE

Duplicate.

j = 1

-------------------------------------------------------------------------------
ITERATION 6
-------------------------------------------------------------------------------

i = 5

nums[i] = 2
nums[j] = 1

Comparison:

    2 != 1 -> TRUE

New unique element found.

    j = 2

    nums[2] = nums[5]

Array:

    [0, 1, 2, 1, 1, 2, 2, 3, 3, 4]

-------------------------------------------------------------------------------
ITERATION 7
-------------------------------------------------------------------------------

i = 6

nums[i] = 2
nums[j] = 2

Comparison:

    2 != 2 -> FALSE

Duplicate.

j = 2

-------------------------------------------------------------------------------
ITERATION 8
-------------------------------------------------------------------------------

i = 7

nums[i] = 3
nums[j] = 2

Comparison:

    3 != 2 -> TRUE

New unique element found.

    j = 3

    nums[3] = nums[7]

Array:

    [0, 1, 2, 3, 1, 2, 2, 3, 3, 4]

-------------------------------------------------------------------------------
ITERATION 9
-------------------------------------------------------------------------------

i = 8

nums[i] = 3
nums[j] = 3

Comparison:

    3 != 3 -> FALSE

Duplicate.

j = 3

-------------------------------------------------------------------------------
ITERATION 10
-------------------------------------------------------------------------------

i = 9

nums[i] = 4
nums[j] = 3

Comparison:

    4 != 3 -> TRUE

New unique element found.

    j = 4

    nums[4] = nums[9]

Array:

    [0, 1, 2, 3, 4, 2, 2, 3, 3, 4]

LOOP ENDS.

RETURN:

    j + 1 = 4 + 1 = 5

FINAL RESULT:

    k = 5

    First five elements:

    [0, 1, 2, 3, 4]

Everything after index 4 is irrelevant.

===============================================================================
7. COMPLETE ITERATION TABLE
===============================================================================

Input:

    [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]

+-------+-------+---------+------------------+---------------------+
|   i   |   j   | nums[i] | nums[i] != nums[j]|       Action        |
+-------+-------+---------+------------------+---------------------+
|   0   |   0   |    0    |      FALSE       | Duplicate           |
|   1   |   0   |    0    |      FALSE       | Duplicate           |
|   2   |   0   |    1    |      TRUE        | j++, write 1        |
|   3   |   1   |    1    |      FALSE       | Duplicate           |
|   4   |   1   |    1    |      FALSE       | Duplicate           |
|   5   |   1   |    2    |      TRUE        | j++, write 2        |
|   6   |   2   |    2    |      FALSE       | Duplicate           |
|   7   |   2   |    3    |      TRUE        | j++, write 3        |
|   8   |   3   |    3    |      FALSE       | Duplicate           |
|   9   |   3   |    4    |      TRUE        | j++, write 4        |
+-------+-------+---------+------------------+---------------------+

Final:

    j = 4

    k = j + 1 = 5

===============================================================================
8. WHY DOES THIS ALGORITHM WORK?
===============================================================================

There are two important observations.

OBSERVATION 1:

The input array is sorted.

Therefore, all occurrences of the same value are adjacent.

For example:

    [1, 1, 1, 2, 2, 3, 3, 4]

Once we have stored the first occurrence of 1, every following 1 will
be equal to the last unique element until we encounter 2.

OBSERVATION 2:

We only need to preserve the unique elements at the beginning of the array.

We do not need to physically erase elements or resize the vector.

We simply overwrite positions that are no longer needed.

For example:

BEFORE:

    [1, 1, 2, 2, 3]

AFTER:

    [1, 2, 3, 2, 3]

Return:

    3

Only the first three positions matter.

===============================================================================
9. UNDERSTANDING THE TWO POINTERS
===============================================================================

FAST POINTER — i:

    Moves through every element.

    Its job is to discover new unique values.

SLOW POINTER — j:

    Marks the last position occupied by a unique element.

    Its job is to maintain the unique prefix.

Think of the array as two logical regions:

    [ UNIQUE ELEMENTS | UNPROCESSED ELEMENTS ]

The slow pointer marks the end of the unique region.

The fast pointer explores the remaining elements.

After processing each element:

    nums[0 ... j]

contains all unique values encountered so far, in their original order.

This is the most important invariant of the solution.

===============================================================================
10. IMPORTANT INVARIANTS
===============================================================================

INVARIANT 1:

    nums[0 ... j] always contains the unique elements discovered so far.

INVARIANT 2:

    j always points to the index of the last unique element.

INVARIANT 3:

    The unique elements preserve their original relative order.

INVARIANT 4:

    j never moves backward.

INVARIANT 5:

    j never exceeds i.

These invariants explain why the algorithm is correct and why overwriting
the array is safe.

===============================================================================
11. WHY IS OVERWRITING SAFE?
===============================================================================

A common question:

    If we overwrite nums[j], could we destroy an element that we still
    need to examine?

No.

The fast pointer i is always at or ahead of the slow pointer j.

When a new unique element is found:

    j < i

except for the initial comparison where no write occurs.

We write the current value into an earlier position.

We never overwrite an unprocessed element ahead of i.

Therefore, the remaining input elements stay available for examination.

===============================================================================
12. TIME AND SPACE COMPLEXITY
===============================================================================

TIME COMPLEXITY:

    O(n)

Why?

The for loop visits each array element exactly once.

Each iteration performs a constant number of operations:

    - One comparison.
    - Possibly one increment.
    - Possibly one assignment.

Therefore:

    O(n)

AUXILIARY SPACE COMPLEXITY:

    O(1)

Why?

We only use:

    int n
    int j
    int i

No additional array, set, map, or other data structure is created.

The original vector is modified directly.

Therefore:

    O(1) auxiliary space.

This is optimal for the problem because we must inspect the input elements
and preserve the unique values.

===============================================================================
13. EDGE CASES
===============================================================================

CASE 1 — ONE ELEMENT

Input:

    [5]

Execution:

    j = 0

    nums[0] != nums[0] -> FALSE

Return:

    1

Correct.

-------------------------------------------------------------------------------

CASE 2 — ALL ELEMENTS ARE IDENTICAL

Input:

    [2, 2, 2, 2]

No new unique element is found.

j remains 0.

Return:

    0 + 1 = 1

Valid prefix:

    [2]

-------------------------------------------------------------------------------

CASE 3 — ALL ELEMENTS ARE UNIQUE

Input:

    [1, 2, 3, 4, 5]

Every new element differs from the last unique element.

j moves forward each time.

Final:

    j = 4

Return:

    5

The original array remains unchanged.

-------------------------------------------------------------------------------

CASE 4 — NEGATIVE NUMBERS

Input:

    [-3, -3, -1, 0, 0, 2]

Unique elements:

    [-3, -1, 0, 2]

Return:

    4

Negative values do not change the algorithm.

-------------------------------------------------------------------------------

CASE 5 — EMPTY ARRAY

The standard LeetCode #26 constraints guarantee that nums contains at least
one element.

If we wanted to make this implementation safe for an empty vector too,
we could add:

    if (nums.empty()) return 0;

This is an optional defensive improvement, not necessary under the original
problem constraints.

===============================================================================
14. COMMON MISTAKES TO AVOID
===============================================================================

MISTAKE 1 — RETURNING j INSTEAD OF j + 1

Incorrect:

    return j;

Why?

j is an index.

The number of unique elements is one greater than the final index.

Correct:

    return j + 1;

-------------------------------------------------------------------------------

MISTAKE 2 — COMPARING WITH THE PREVIOUS ARRAY ELEMENT

A beginner might write:

    if (nums[i] != nums[i - 1])

This requires special handling for i = 0.

It is also less direct than comparing with the last unique position.

Your approach:

    if (nums[i] != nums[j])

is clear and avoids accessing nums[-1].

-------------------------------------------------------------------------------

MISTAKE 3 — INCREMENTING j FOR EVERY ELEMENT

Incorrect logic:

    j++;

This would make j track the current traversal position rather than the
unique prefix.

Only increment j when a new unique value is discovered.

-------------------------------------------------------------------------------

MISTAKE 4 — CREATING AN EXTRA VECTOR

For example:

    vector<int> unique;

    for (int x : nums) {
        if (unique.empty() || unique.back() != x) {
            unique.push_back(x);
        }
    }

This can identify unique elements, but it does not satisfy the intended
O(1) auxiliary-space requirement.

Your solution modifies nums directly.

-------------------------------------------------------------------------------

MISTAKE 5 — THINKING THAT THE VECTOR MUST SHRINK

The problem does not require calling:

    nums.resize(k);

It only requires that the first k positions contain the unique elements
and that you return k.

The elements beyond k do not matter.

===============================================================================
15. CORRECTNESS PROOF — INTERVIEW LEVEL
===============================================================================

We can explain correctness using a loop invariant.

INITIALIZATION:

Initially, j = 0.

The first element is the first unique element.

Therefore, nums[0 ... j] contains exactly the unique elements discovered
so far.

MAINTENANCE:

Assume nums[0 ... j] contains the unique elements discovered before the
current iteration.

For the current element nums[i]:

1. If nums[i] == nums[j], it is equal to the last unique element.

   Since the input is sorted, it is a duplicate.

   We skip it.

2. If nums[i] != nums[j], it is a new unique element.

   We increment j and store nums[i] at nums[j].

   The unique prefix now contains the newly discovered value.

Thus, the invariant remains true.

TERMINATION:

After the loop, every element has been examined.

Therefore, nums[0 ... j] contains all unique elements in their original
relative order.

Since the valid prefix begins at index 0 and ends at index j, its length is:

    j + 1

The algorithm returns exactly the number of unique elements.

Hence, the algorithm is correct.

===============================================================================
16. INTERVIEW EXPLANATION
===============================================================================

If an interviewer asks:

    Explain your approach.

You can say:

"The input array is sorted, so duplicate values are adjacent.

I use two pointers. The fast pointer traverses the array, while the slow
pointer tracks the position of the last unique element.

For every element, I compare it with the element at the slow pointer.

If both are equal, I skip the current element because it is a duplicate.

If they are different, I increment the slow pointer and overwrite the next
position with the current element.

This maintains all unique elements at the beginning of the original array.

Finally, I return slow pointer + 1 because the slow pointer stores an index,
not a count.

The solution takes O(n) time and O(1) auxiliary space."

This is a strong and concise interview explanation.

===============================================================================
17. POSSIBLE INTERVIEW FOLLOW-UP QUESTIONS
===============================================================================

Q1. Why does sorting matter?

ANSWER:

Because duplicates are adjacent in a sorted array. We can identify them by
comparing the current value with the last unique value.

Q2. Why do you need two pointers?

ANSWER:

One pointer explores the array, while the other tracks where the next
unique element should be written.

Q3. Why return j + 1?

ANSWER:

Because j is a zero-based index of the last unique element. The count is
therefore j + 1.

Q4. Can you solve it without modifying the original array?

ANSWER:

Yes, but that would use additional space and would not meet the in-place
requirement.

Q5. What if the array is not sorted?

ANSWER:

Adjacent comparison is no longer sufficient. We would need another
strategy, such as a hash set, while considering the required order.

Q6. Can you make the algorithm faster than O(n)?

ANSWER:

In the general case, no. We must inspect the elements to determine which
values are unique. O(n) is optimal.

Q7. What is the difference between i and j?

ANSWER:

i is the read pointer, and j is the write pointer / index of the last
unique element.

===============================================================================
18. CONNECTION TO OTHER TWO-POINTER PROBLEMS
===============================================================================

This problem teaches an important variation of the two-pointer pattern.

You will see similar logic in:

1. LeetCode #27 — Remove Element

   Keep elements that do not equal a given target value.

2. LeetCode #283 — Move Zeroes

   Move non-zero elements toward the beginning of the array.

3. LeetCode #905 — Sort Array By Parity

   Partition an array into even and odd elements.

4. LeetCode #977 — Squares of a Sorted Array

   Use pointers at both ends to construct a sorted result.

IMPORTANT DIFFERENCE:

#26 — Remove Duplicates:

    Compare with the last unique element.

#27 — Remove Element:

    Check whether the current element should be kept.

#283 — Move Zeroes:

    Write non-zero elements into the next available position.

These problems share the idea of separating reading from writing.

===============================================================================
19. YOUR LEARNING TAKEAWAYS
===============================================================================

The most important lessons from this problem:

1. Always examine the input constraints before choosing a data structure.

2. A sorted array gives us useful information:
   duplicate values are adjacent.

3. Two pointers can perform in-place modifications efficiently.

4. The read pointer and write pointer have different responsibilities.

5. An array does not need to be physically resized when a problem asks for
   a valid prefix and a returned length.

6. Always distinguish between an index and a count.

7. A simple O(n), O(1) solution is better than introducing unnecessary
   data structures.

===============================================================================
20. REVISION CHECKLIST
===============================================================================

Before considering this problem fully revised, make sure you can answer:

[ ] Why does sorting make duplicate detection easier?

[ ] What is the responsibility of pointer i?

[ ] What is the responsibility of pointer j?

[ ] Why do we compare nums[i] with nums[j]?

[ ] When exactly do we increment j?

[ ] Why is nums[j] = nums[i] safe?

[ ] Why do we return j + 1 instead of j?

[ ] Why is the time complexity O(n)?

[ ] Why is the auxiliary space complexity O(1)?

[ ] Why do we not need to resize the vector?

[ ] Can you explain the algorithm without looking at the code?

===============================================================================
21. FINAL SUMMARY
===============================================================================

PROBLEM:
    LeetCode #26 — Remove Duplicates from Sorted Array

PATTERN:
    Two Pointers — Read and Write

KEY OBSERVATION:
    Duplicate values are adjacent because the array is sorted.

POINTERS:

    i = Reads every element.
    j = Tracks the last unique element.

CONDITION:

    if (nums[i] != nums[j])

ACTION:

    j++;
    nums[j] = nums[i];

RETURN:

    j + 1

COMPLEXITY:

    Time:  O(n)
    Space: O(1)

FINAL ACCEPTED SOLUTION:

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int n = nums.size();
        int j = 0;

        for (int i = 0; i < n; i ++) {
            if (nums[i] != nums[j]) {
                j ++;
                nums[j] = nums[i];
            }
        }

        return j + 1;
    }
};

===============================================================================
                         END OF REVISION NOTES
===============================================================================

*/
