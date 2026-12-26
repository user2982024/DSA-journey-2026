
/*
===============================================================================
                    DSA LEARNING RECORD
===============================================================================

Problem Number: 1486
Problem Name: XOR Operation in an Array
Difficulty: Easy
Topic: Arrays, Bit Manipulation, XOR Operator
Language: C++
Platform: LeetCode

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

We are given two integers:

    n     = Number of elements in the array.
    start = Starting value.

We need to construct an array nums of size n where:

    nums[i] = start + 2 * i

After constructing the array, we need to calculate the bitwise XOR
of all its elements and return the final result.

Example:

    Input:
        n = 5
        start = 0

    Constructed array:
        nums = [0, 2, 4, 6, 8]

    Output:
        8

===============================================================================
2. INITIAL APPROACH AND REASONING
===============================================================================

Our first objective was to understand how the array is constructed.

The problem gives us this formula:

    nums[i] = start + 2 * i

Here:

    i starts from 0.
    i increases by 1 for every iteration.
    The array contains exactly n elements.

For example:

    n = 5
    start = 0

    When i = 0:
        nums[0] = 0 + 2 * 0 = 0

    When i = 1:
        nums[1] = 0 + 2 * 1 = 2

    When i = 2:
        nums[2] = 0 + 2 * 2 = 4

    When i = 3:
        nums[3] = 0 + 2 * 3 = 6

    When i = 4:
        nums[4] = 0 + 2 * 4 = 8

    Final array:

        [0, 2, 4, 6, 8]

After constructing the array, our second objective is to calculate
the XOR of all its elements.

===============================================================================
3. UNDERSTANDING THE XOR OPERATOR
===============================================================================

XOR is a bitwise operator represented by:

    ^

Its truth table:

    0 ^ 0 = 0
    0 ^ 1 = 1
    1 ^ 0 = 1
    1 ^ 1 = 0

Important XOR properties:

1. A number XOR itself produces zero.

       a ^ a = 0

2. A number XOR zero produces the same number.

       a ^ 0 = a

3. XOR is commutative.

       a ^ b = b ^ a

4. XOR is associative.

       (a ^ b) ^ c = a ^ (b ^ c)

These properties allow us to calculate the XOR of multiple
numbers using an accumulator variable.

===============================================================================
4. HOW WE APPROACHED THE SOLUTION
===============================================================================

We divided the solution into two main steps.

STEP 1: Construct the array.

We created an empty vector:

    vector<int> nums;

We initialized:

    int i = 0;

Then we used a while loop:

    while (i < n)

Inside the loop:

    nums.push_back(start + 2 * i);

This calculates the next element and inserts it into the vector.

After inserting the element, we increment i:

    i++;

The loop continues until exactly n elements have been inserted.

STEP 2: Calculate the XOR.

We initialized:

    int ans = 0;

Then we iterated through the constructed vector:

    for (int j = 0; j < n; j++)

Inside the loop:

    ans ^= nums[j];

This is equivalent to:

    ans = ans ^ nums[j];

Every iteration updates the accumulated XOR result.

Finally:

    return ans;

===============================================================================
5. COMPLETE DRY RUN
===============================================================================

Example:

    n = 5
    start = 0

INITIAL STATE:

    nums = []
    i = 0

---------------- ARRAY CONSTRUCTION ----------------

ITERATION 1:

    i = 0

    nums[0] = 0 + 2 * 0
            = 0

    nums = [0]

    i becomes 1.

ITERATION 2:

    i = 1

    nums[1] = 0 + 2 * 1
            = 2

    nums = [0, 2]

    i becomes 2.

ITERATION 3:

    i = 2

    nums[2] = 0 + 2 * 2
            = 4

    nums = [0, 2, 4]

    i becomes 3.

ITERATION 4:

    i = 3

    nums[3] = 0 + 2 * 3
            = 6

    nums = [0, 2, 4, 6]

    i becomes 4.

ITERATION 5:

    i = 4

    nums[4] = 0 + 2 * 4
            = 8

    nums = [0, 2, 4, 6, 8]

    i becomes 5.

Now:

    i = n

The while loop terminates.

FINAL CONSTRUCTED ARRAY:

    [0, 2, 4, 6, 8]

---------------- XOR CALCULATION ----------------

Initially:

    ans = 0

ITERATION 1:

    j = 0

    ans = 0 ^ 0
        = 0

ITERATION 2:

    j = 1

    ans = 0 ^ 2
        = 2

ITERATION 3:

    j = 2

    ans = 2 ^ 4
        = 6

ITERATION 4:

    j = 3

    ans = 6 ^ 6
        = 0

ITERATION 5:

    j = 4

    ans = 0 ^ 8
        = 8

FINAL RESULT:

    ans = 8

Therefore:

    Output = 8

===============================================================================
6. VISUAL REPRESENTATION
===============================================================================

ARRAY CONSTRUCTION:

    Index:       0    1    2    3    4

    Element:     0    2    4    6    8

    Formula:

        nums[i] = start + 2 * i


XOR CALCULATION:

    Initial answer:

        ans = 0

    First element:

        0 ^ 0 = 0

    Second element:

        0 ^ 2 = 2

    Third element:

        2 ^ 4 = 6

    Fourth element:

        6 ^ 6 = 0

    Fifth element:

        0 ^ 8 = 8

    Final answer:

        8

===============================================================================
7. FINAL ACCEPTED IMPLEMENTATION
===============================================================================

class Solution {
public:
    int xorOperation(int n, int start) {
        vector<int> nums;
        int i = 0;
        int ans = 0;

        while (i < n) {
            nums.push_back(start + 2 * i);
            i++;
        }

        for (int j = 0; j < n; j++) {
            ans ^= nums[j];
        }

        return ans;
    }
};

===============================================================================
8. TIME COMPLEXITY ANALYSIS
===============================================================================

Let n represent the number of elements.

STEP 1: ARRAY CONSTRUCTION

    We execute the while loop n times.

    Each iteration performs constant-time arithmetic and an
    amortized constant-time vector insertion.

    Time complexity:

        O(n)

STEP 2: XOR CALCULATION

    We execute the second loop n times.

    Each XOR operation takes O(1) time.

    Time complexity:

        O(n)

TOTAL TIME COMPLEXITY:

    O(n) + O(n)

    = O(2n)

    Ignoring constant factors:

        O(n)

===============================================================================
9. SPACE COMPLEXITY ANALYSIS
===============================================================================

We created:

    vector<int> nums;

The vector stores exactly n integers.

Therefore, its space requirement is:

    O(n)

Other variables:

    int i;
    int ans;
    int j;

These require constant space:

    O(1)

TOTAL AUXILIARY SPACE:

    O(n) + O(1)

    = O(n)

The vector is the main contributor to auxiliary space.

===============================================================================
10. POSSIBLE OPTIMIZATION
===============================================================================

We can avoid creating the vector entirely.

Instead of storing every generated element, we can calculate
each element and immediately XOR it into the answer.

Optimized implementation:

class Solution {
public:
    int xorOperation(int n, int start) {
        int ans = 0;

        for (int i = 0; i < n; i++) {
            ans ^= (start + 2 * i);
        }

        return ans;
    }
};

Why does this work?

We don't need to retain the elements after using them.

Each generated element can immediately contribute to the
running XOR result.

Optimized complexity:

    Time Complexity:  O(n)
    Space Complexity: O(1)

IMPORTANT:

The original vector-based solution is correct.

The optimized solution simply avoids unnecessary storage.

===============================================================================
11. ISSUES ENCOUNTERED
===============================================================================

No specific compilation error or logical bug was reported in
the submitted implementation.

The solution correctly:

    1. Constructs the array using the given formula.
    2. Inserts all n elements into the vector.
    3. Calculates the XOR using an accumulator.
    4. Returns the final XOR result.

A useful improvement identified during analysis was removing
the vector and calculating XOR directly.

===============================================================================
12. IMPORTANT EDGE CASES
===============================================================================

CASE 1:

    n = 1
    start = 7

    Array = [7]

    XOR = 7

CASE 2:

    n = 4
    start = 0

    Array = [0, 2, 4, 6]

    XOR = 0 ^ 2 ^ 4 ^ 6
        = 0

CASE 3:

    n = 4
    start = 3

    Array = [3, 5, 7, 9]

    XOR = 3 ^ 5 ^ 7 ^ 9
        = 8

These cases help verify that the construction and XOR
accumulation work correctly.

===============================================================================
13. INTERVIEW TAKEAWAYS
===============================================================================

1. Understand the array construction formula before coding.

2. Use vector::push_back() when adding elements to an initially
   empty vector.

3. Understand how the XOR operator works.

4. Use an accumulator initialized to zero for calculating the
   XOR of multiple elements.

5. XOR operations can be performed immediately without storing
   every element when the intermediate array is not needed.

6. Always consider whether an additional data structure is
   necessary.

7. Understand the difference between time complexity and
   auxiliary space complexity.

===============================================================================
14. KEY LEARNINGS
===============================================================================

CONCEPTS PRACTISED:

    - Vector
    - While loop
    - For loop
    - Array construction
    - Bitwise XOR
    - Accumulator technique
    - Time complexity
    - Space complexity
    - Space optimization

MOST IMPORTANT LESSON:

    We do not always need to store an entire array to process
    its elements.

    Sometimes, we can generate each element, process it
    immediately, and maintain only the required result.

===============================================================================
                    END OF LEARNING RECORD
===============================================================================
*/
