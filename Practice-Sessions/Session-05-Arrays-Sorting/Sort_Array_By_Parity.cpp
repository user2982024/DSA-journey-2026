
/*
===============================================================================
                    LEETCODE #905 — SORT ARRAY BY PARITY
===============================================================================

TOPIC:
    Arrays

DSA PATTERN:
    Two Pointers
    In-place Array Partitioning
    Read and Write Pointer Technique

DIFFICULTY:
    Easy

APPROACH:
    Single-pass traversal using two pointers and swapping.

TIME COMPLEXITY:
    O(n)

AUXILIARY SPACE COMPLEXITY:
    O(1)

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

You are given an integer array nums.

Your task is to return an array where:

    1. All even integers appear before all odd integers.
    2. The relative order of even and odd elements does not matter.

You must rearrange the elements so that every even number comes before
every odd number.

IMPORTANT:

The problem does not require the even numbers or odd numbers to be sorted.

It only requires partitioning:

    [ EVEN NUMBERS | ODD NUMBERS ]

Example 1:

Input:

    nums = [3, 1, 2, 4]

Possible Output:

    [2, 4, 3, 1]

Explanation:

    Even numbers: 2, 4
    Odd numbers:  3, 1

All even numbers appear before all odd numbers.

Example 2:

Input:

    nums = [0]

Output:

    [0]

Explanation:

    There is only one element, and it is even.

Example 3:

Input:

    nums = [1, 3, 5, 7]

Output:

    [1, 3, 5, 7]

Explanation:

    There are no even elements, so the array is already valid.

===============================================================================
2. UNDERSTANDING THE CORE CONCEPT
===============================================================================

The main objective is to separate even and odd numbers.

We can identify whether a number is even or odd using the modulo operator.

EVEN NUMBER:

    nums[i] % 2 == 0

ODD NUMBER:

    nums[i] % 2 != 0

Examples:

    2 % 2 == 0  -> EVEN
    4 % 2 == 0  -> EVEN
    7 % 2 != 0  -> ODD
    9 % 2 != 0  -> ODD

Now the question is:

How can we move all even numbers toward the beginning of the array?

We use TWO POINTERS.

===============================================================================
3. THE TWO-POINTER APPROACH
===============================================================================

Your solution uses two pointers:

    i = Fast pointer / Read pointer

    j = Slow pointer / Write pointer

Let's understand their responsibilities.

POINTER i:

    Traverses the entire array from left to right.

    Its responsibility is to find even numbers.

POINTER j:

    Tracks the next position where an even number should be placed.

    It represents the boundary between the even and unprocessed regions.

INITIALIZATION:

    int j = 0;

Why?

Initially, no even elements have been placed.

Therefore, the first available position for an even number is index 0.

The array can be understood as three logical regions during traversal:

    [ PROCESSED EVEN | PROCESSED ODD | UNPROCESSED ]

More precisely, before processing nums[i]:

    nums[0 ... j-1] contains the even numbers discovered so far.

    nums[j ... i-1] contains the odd numbers discovered so far.

    nums[i ... n-1] has not yet been processed.

This is the key idea behind your solution.

===============================================================================
4. YOUR ACCEPTED SOLUTION
===============================================================================

class Solution {
public:
    vector<int> sortArrayByParity(vector<int>& nums) {
        int n = nums.size();
        int j = 0;

        for (int i = 0; i < n; i ++) {
            if (nums[i] % 2 == 0) {
                swap(nums[i], nums[j]);
                j ++;
            }
        }

        return nums;
    }
};

This is your original accepted implementation.

Let's understand every important line.

-------------------------------------------------------------------------------
LINE 1:
-------------------------------------------------------------------------------

    int n = nums.size();

Stores the number of elements in the array.

-------------------------------------------------------------------------------
LINE 2:
-------------------------------------------------------------------------------

    int j = 0;

Initializes the position where the next even number should be placed.

-------------------------------------------------------------------------------
LINE 3:
-------------------------------------------------------------------------------

    for (int i = 0; i < n; i ++)

The fast pointer traverses every element.

-------------------------------------------------------------------------------
LINE 4:
-------------------------------------------------------------------------------

    if (nums[i] % 2 == 0)

Checks whether the current element is even.

If it is odd, we do nothing.

If it is even, we need to place it in the next available even position.

-------------------------------------------------------------------------------
LINE 5:
-------------------------------------------------------------------------------

    swap(nums[i], nums[j]);

This is the most important operation.

It swaps the current even element with the element at the next available
even position.

Why is this useful?

Because all previously discovered even elements are already positioned
before j.

Therefore, j is exactly where the next even element belongs.

If nums[i] and nums[j] are the same position, swapping has no harmful
effect. It simply leaves the value in place.

-------------------------------------------------------------------------------
LINE 6:
-------------------------------------------------------------------------------

    j ++;

After placing an even number, move the boundary forward.

The next even number must be placed at the next position.

-------------------------------------------------------------------------------
LINE 7:
-------------------------------------------------------------------------------

    return nums;

Returns the rearranged array.

===============================================================================
5. DETAILED DRY RUN — EXAMPLE 1
===============================================================================

INPUT:

    nums = [3, 1, 2, 4]

Initially:

    n = 4
    j = 0

ARRAY:

    Index:      0   1   2   3
    Value:      3   1   2   4
                ^
                j

-------------------------------------------------------------------------------
ITERATION 1
-------------------------------------------------------------------------------

    i = 0

Current element:

    nums[0] = 3

Check:

    3 % 2 == 0 ?

    FALSE

3 is odd.

We do nothing.

Array:

    [3, 1, 2, 4]

Pointers:

    i = 0
    j = 0

-------------------------------------------------------------------------------
ITERATION 2
-------------------------------------------------------------------------------

    i = 1

Current element:

    nums[1] = 1

Check:

    1 % 2 == 0 ?

    FALSE

1 is odd.

We do nothing.

Array:

    [3, 1, 2, 4]

Pointers:

    i = 1
    j = 0

-------------------------------------------------------------------------------
ITERATION 3
-------------------------------------------------------------------------------

    i = 2

Current element:

    nums[2] = 2

Check:

    2 % 2 == 0 ?

    TRUE

We found an even number.

Now:

    swap(nums[i], nums[j]);

Substitute:

    swap(nums[2], nums[0]);

Before swapping:

    [3, 1, 2, 4]
     j       i

After swapping:

    [2, 1, 3, 4]
     j       i

The even number 2 has moved to index 0.

Now increment j:

    j = 1

Array:

    [2, 1, 3, 4]

-------------------------------------------------------------------------------
ITERATION 4
-------------------------------------------------------------------------------

    i = 3

Current element:

    nums[3] = 4

Check:

    4 % 2 == 0 ?

    TRUE

We found another even number.

Now:

    swap(nums[3], nums[1]);

Before swapping:

    [2, 1, 3, 4]
        j       i

After swapping:

    [2, 4, 3, 1]
        j       i

The even number 4 has moved to index 1.

Increment j:

    j = 2

FINAL ARRAY:

    [2, 4, 3, 1]

RESULT:

    All even numbers appear before all odd numbers.

===============================================================================
6. DETAILED ITERATION TABLE
===============================================================================

INPUT:

    [3, 1, 2, 4]

+-------+-------------+------------------+--------------------+-------+
|   i   | nums[i]     | Even or Odd?     | Action             |   j   |
+-------+-------------+------------------+--------------------+-------+
|   0   |      3      | Odd              | No operation       |   0   |
|   1   |      1      | Odd              | No operation       |   0   |
|   2   |      2      | Even             | Swap index 2, 0    |   1   |
|   3   |      4      | Even             | Swap index 3, 1    |   2   |
+-------+-------------+------------------+--------------------+-------+

FINAL ARRAY:

    [2, 4, 3, 1]

FINAL j:

    2

This also tells us that the array contains two even elements.

===============================================================================
7. VISUALIZING THE POINTERS
===============================================================================

Consider:

    nums = [3, 1, 2, 4, 6, 5]

Initially:

    j = 0

After examining 3 and 1:

    [3, 1, 2, 4, 6, 5]
             ^
             i

No even number has been found yet.

j remains 0.

After finding 2:

    [2, 1, 3, 4, 6, 5]
        ^
        j

Now the first position contains an even number.

After finding 4:

    [2, 4, 3, 1, 6, 5]
           ^
           j

The first two positions contain even numbers.

After finding 6:

    [2, 4, 6, 1, 3, 5]
              ^
              j

The first three positions contain even numbers.

Final:

    [2, 4, 6, 1, 3, 5]

The array is partitioned correctly.

===============================================================================
8. WHY DOES THE ALGORITHM WORK?
===============================================================================

The algorithm works because j always points to the next position available
for an even number.

Let's consider two situations.

CASE A — CURRENT ELEMENT IS ODD

    nums[i] % 2 != 0

We do nothing.

The current odd element remains in the portion after the even prefix.

The boundary j does not move.

CASE B — CURRENT ELEMENT IS EVEN

    nums[i] % 2 == 0

We swap nums[i] with nums[j].

The current even number is placed at the end of the even prefix.

The element previously at nums[j] moves to position i.

That displaced element is an odd number, unless i == j, in which case the
even number simply remains in place.

Why is it safe?

Because nums[j] is in the already-processed region when j < i.

That position contains an odd element.

Moving that odd element to i does not destroy any unprocessed element.

Then j moves forward to represent the next available position.

This is why the algorithm correctly partitions the array.

===============================================================================
9. LOOP INVARIANTS
===============================================================================

Loop invariants are conditions that remain true throughout the algorithm.

INVARIANT 1:

    nums[0 ... j-1] contains only even numbers.

INVARIANT 2:

    Every even number encountered so far has been placed in the even prefix.

INVARIANT 3:

    j is the index of the next available position for an even number.

INVARIANT 4:

    All elements before i have already been processed.

These invariants explain the correctness of the algorithm.

===============================================================================
10. WHY IS SWAPPING SAFE?
===============================================================================

This is an important interview question.

Suppose:

    nums = [3, 1, 2, 4]

At i = 2:

    nums[i] = 2
    nums[j] = 3

We swap:

    [3, 1, 2, 4]

    becomes:

    [2, 1, 3, 4]

The 3 is moved to index 2.

Are we losing or skipping an element?

No.

The value 3 was already examined when i was 0.

It was an odd number.

We do not need to examine it again.

Therefore, moving it to the current index does not affect our traversal.

The same reasoning applies whenever j < i.

When j == i, swapping an element with itself is harmless.

===============================================================================
11. TIME AND SPACE COMPLEXITY
===============================================================================

TIME COMPLEXITY:

    O(n)

Why?

The for loop traverses the array exactly once.

For each element, we perform:

    - One modulo operation.
    - One comparison.
    - Possibly one swap.
    - Possibly one increment.

All these operations take constant time.

Therefore:

    O(n)

AUXILIARY SPACE COMPLEXITY:

    O(1)

Why?

We do not create another array.

We modify the input vector directly.

The variables used are:

    int n
    int j
    int i

These require constant extra memory.

Therefore:

    O(1) auxiliary space.

IMPORTANT:

The returned vector is the same input vector, modified in-place.
We are not allocating a second result vector.

===============================================================================
12. EDGE CASES
===============================================================================

CASE 1 — ONLY ONE ELEMENT

Input:

    [0]

0 is even.

It is swapped with itself.

Output:

    [0]

Correct.

-------------------------------------------------------------------------------

CASE 2 — ALL ELEMENTS ARE EVEN

Input:

    [2, 4, 6, 8]

Every element is even.

Each element is swapped with itself because i == j.

Output:

    [2, 4, 6, 8]

Correct.

-------------------------------------------------------------------------------

CASE 3 — ALL ELEMENTS ARE ODD

Input:

    [1, 3, 5, 7]

No element satisfies the even condition.

No swaps occur.

Output:

    [1, 3, 5, 7]

Correct.

-------------------------------------------------------------------------------

CASE 4 — EVEN NUMBERS COME FIRST ALREADY

Input:

    [2, 4, 1, 3]

The first two elements are already even.

The remaining elements are odd.

Output:

    [2, 4, 1, 3]

Correct.

-------------------------------------------------------------------------------

CASE 5 — ODD NUMBERS COME FIRST

Input:

    [1, 3, 2, 4]

The first two elements are odd.

When the algorithm encounters 2, it swaps it with the first position.

When it encounters 4, it swaps it with the second position.

Output:

    [2, 4, 1, 3]

Correct.

-------------------------------------------------------------------------------

CASE 6 — NEGATIVE NUMBERS

Input:

    [-3, -2, -5, -4, 7]

Even numbers:

    -2, -4

Odd numbers:

    -3, -5, 7

The modulo condition also works for negative even numbers:

    -2 % 2 == 0

    -4 % 2 == 0

Output:

    [-2, -4, -5, -3, 7]

One valid possible output.

===============================================================================
13. COMMON MISTAKES TO AVOID
===============================================================================

MISTAKE 1 — INCREMENTING j FOR EVERY ELEMENT

Incorrect idea:

    j++;

This would make j move even when an odd element is encountered.

Remember:

    j only moves when an even number is found and placed.

-------------------------------------------------------------------------------

MISTAKE 2 — SWAPPING EVERY ELEMENT

Only swap when the current element is even.

Correct condition:

    if (nums[i] % 2 == 0)

-------------------------------------------------------------------------------

MISTAKE 3 — USING THE WRONG MODULO CONDITION

Even:

    nums[i] % 2 == 0

Odd:

    nums[i] % 2 != 0

If we reverse this condition, we would partition the array in the opposite
direction.

-------------------------------------------------------------------------------

MISTAKE 4 — ASSUMING THE RESULT MUST BE SORTED

The problem does not ask us to sort the even or odd elements.

For example:

    [6, 2, 8, 1, 5, 3]

is already a valid parity partition.

We do not need:

    [2, 6, 8, 1, 3, 5]

Both satisfy the problem requirements.

-------------------------------------------------------------------------------

MISTAKE 5 — CREATING AN EXTRA VECTOR UNNECESSARILY

We could create two vectors:

    vector<int> even;
    vector<int> odd;

Then combine them.

But that would use O(n) additional space.

Your in-place approach achieves O(1) auxiliary space.

===============================================================================
14. CORRECTNESS PROOF
===============================================================================

We can prove correctness using a loop invariant.

INITIALIZATION:

Initially:

    j = 0

The even prefix is empty.

Therefore, nums[0 ... j-1] contains only even numbers because there are
no elements in that range.

The invariant holds.

MAINTENANCE:

Assume nums[0 ... j-1] contains only even numbers before the current
iteration.

There are two possibilities:

1. nums[i] is odd.

   We do not modify the array or j.

   The even prefix remains unchanged.

2. nums[i] is even.

   We swap nums[i] with nums[j].

   If i > j, nums[j] belongs to the already-processed odd region, so
   moving it to i is safe.

   The even element is now at index j.

   We increment j.

   The even prefix expands by one position and still contains only even
   numbers.

   If i == j, the even element is already at the correct position.

   The invariant also holds.

TERMINATION:

After the loop, every array element has been processed.

All even elements have been placed in the prefix:

    nums[0 ... j-1]

Every remaining element is odd.

Therefore, all even numbers appear before all odd numbers.

The algorithm is correct.

===============================================================================
15. INTERVIEW EXPLANATION
===============================================================================

If the interviewer asks:

    Explain your approach.

You can say:

"I use a two-pointer partitioning technique.

The fast pointer i traverses the entire array, while the slow pointer j
tracks the next available position for an even number.

For every element, I check whether it is even using the modulo operator.

If the element is even, I swap it with the element at index j and then
increment j.

If it is odd, I simply continue.

This ensures that every even number is moved into the prefix of the array,
while odd numbers remain in the remaining region.

The algorithm modifies the original array in-place and takes O(n) time
with O(1) auxiliary space."

This explanation is clear and interview-ready.

===============================================================================
16. POSSIBLE INTERVIEW FOLLOW-UP QUESTIONS
===============================================================================

Q1. Why do you use two pointers?

ANSWER:

One pointer traverses the array, while the other tracks where the next
even element should be placed.

Q2. What does j represent?

ANSWER:

j represents the next available position for an even element.

It also represents the number of even elements processed so far.

Q3. Why do you swap instead of shifting elements?

ANSWER:

Swapping takes constant time and allows us to place each even element
directly into the even prefix.

Shifting could require additional operations.

Q4. Is the relative order preserved?

ANSWER:

No. The problem does not require relative order to be preserved.

Swapping can change the order of even and odd elements.

Q5. Can this be solved using another two-pointer technique?

ANSWER:

Yes. We can use one pointer at the beginning and another at the end,
swapping odd elements on the left with even elements on the right.

That is another in-place partitioning approach.

Q6. Can the time complexity be better than O(n)?

ANSWER:

Not in the general case. We must inspect the elements to determine
whether they are even or odd.

O(n) is optimal.

Q7. What if the array contains negative values?

ANSWER:

The modulo check still correctly identifies even numbers because an
even integer is divisible by 2 with remainder zero.

Q8. Does the solution use another array?

ANSWER:

No. It rearranges the original vector directly.

===============================================================================
17. ALTERNATIVE APPROACH — TWO POINTERS FROM BOTH ENDS
===============================================================================

There is another common way to solve this problem.

Instead of using a fast and slow pointer, we can use:

    i = 0
    j = n - 1

Move i forward while it points to an even number.

Move j backward while it points to an odd number.

When:

    nums[i] is odd
    nums[j] is even

Swap the two elements.

Example:

    [3, 1, 2, 4]

Initially:

    i = 0
    j = 3

nums[i] = 3 -> Odd
nums[j] = 4 -> Even

Swap:

    [4, 1, 2, 3]

Move pointers.

Now:

    i = 1
    j = 2

nums[i] = 1 -> Odd
nums[j] = 2 -> Even

Swap:

    [4, 2, 1, 3]

Now the pointers cross.

Final:

    [4, 2, 1, 3]

Complexities:

    Time:  O(n)
    Space: O(1)

IMPORTANT:

This is an alternative approach, not a replacement for your accepted
solution.

Your original read/write pointer approach is perfectly correct and is
especially useful for learning the partitioning pattern.

===============================================================================
18. CONNECTION TO OTHER TWO-POINTER PROBLEMS
===============================================================================

You have now encountered several important variations of two pointers.

LEETCODE #26 — REMOVE DUPLICATES FROM SORTED ARRAY

    i = Read pointer
    j = Index of last unique element

    Compare the current value with the last unique value.

LEETCODE #27 — REMOVE ELEMENT

    i = Read pointer
    j = Next position for a valid element

    Copy elements that should remain.

LEETCODE #905 — SORT ARRAY BY PARITY

    i = Read pointer
    j = Next position for an even element

    Swap even elements into the prefix.

LEETCODE #283 — MOVE ZEROES

    i = Read pointer
    j = Next position for a non-zero element

    Move non-zero elements toward the beginning.

These problems look different, but they share a powerful idea:

    READ THE ARRAY
          |
          v
    IDENTIFY THE ELEMENT
          |
          v
    DECIDE WHETHER IT BELONGS IN THE PREFIX
          |
          v
    PLACE IT IN THE CORRECT POSITION

===============================================================================
19. WHAT YOU SHOULD LEARN FROM THIS PROBLEM
===============================================================================

1. Understand how the modulo operator identifies even and odd numbers.

2. Learn how to partition an array using two pointers.

3. Understand the difference between a read pointer and a write pointer.

4. Learn how swapping can perform in-place rearrangement.

5. Understand why j moves only when an even element is found.

6. Recognize that sorting is not always necessary when the problem only
   asks for partitioning.

7. Practice identifying the correct invariant for a two-pointer solution.

8. Always check whether the problem requires relative order preservation.

===============================================================================
20. REVISION CHECKLIST
===============================================================================

Before considering this problem fully revised, make sure you can answer:

[ ] What is the purpose of the modulo operator here?

[ ] What does pointer i represent?

[ ] What does pointer j represent?

[ ] Why do we initialize j = 0?

[ ] Why do we swap nums[i] and nums[j]?

[ ] Why do we increment j only when an even number is found?

[ ] What happens when i == j?

[ ] Does this algorithm preserve relative order?

[ ] Why is the time complexity O(n)?

[ ] Why is the auxiliary space complexity O(1)?

[ ] Can you explain the algorithm without looking at the code?

===============================================================================
21. FINAL SUMMARY
===============================================================================

PROBLEM:

    LeetCode #905 — Sort Array By Parity

PATTERN:

    Two Pointers — In-place Partitioning

KEY OBSERVATION:

    We only need to place even numbers before odd numbers.
    We do not need to sort either group.

POINTERS:

    i = Traverses the array.
    j = Next available position for an even number.

CONDITION:

    nums[i] % 2 == 0

ACTION:

    swap(nums[i], nums[j]);
    j++;

RETURN:

    nums

COMPLEXITY:

    Time:  O(n)
    Space: O(1)

FINAL ACCEPTED SOLUTION:

class Solution {
public:
    vector<int> sortArrayByParity(vector<int>& nums) {
        int n = nums.size();
        int j = 0;

        for (int i = 0; i < n; i ++) {
            if (nums[i] % 2 == 0) {
                swap(nums[i], nums[j]);
                j ++;
            }
        }

        return nums;
    }
};

===============================================================================
                         END OF REVISION NOTES
===============================================================================

*/
