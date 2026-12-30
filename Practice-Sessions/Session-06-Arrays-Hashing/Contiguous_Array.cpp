
/*
===============================================================================
PROBLEM: 525. CONTIGUOUS ARRAY
PLATFORM: LEETCODE
TOPIC: PREFIX SUM + HASHING
APPROACH: TRANSFORMED PREFIX SUM + EARLIEST INDEX TRACKING
DIFFICULTY: MEDIUM
LANGUAGE: C++
===============================================================================


1. PROBLEM UNDERSTANDING
-------------------------------------------------------------------------------

We are given a binary array containing only 0s and 1s.

Our task is to find the maximum length of a contiguous subarray that
contains an equal number of 0s and 1s.

A contiguous subarray means that all elements must be consecutive.

We cannot skip elements or select arbitrary positions.

EXAMPLE 1:

    nums = [0, 1]

The entire array contains:

    Number of zeroes = 1
    Number of ones   = 1

Therefore:

    Answer = 2


EXAMPLE 2:

    nums = [0, 1, 0]

Possible balanced subarrays include:

    [0, 1]       -> 1 zero, 1 one
    [1, 0]       -> 1 zero, 1 one

Both have length 2.

Therefore:

    Answer = 2


EXAMPLE 3:

    nums = [0, 1, 0, 0, 1, 1, 0]

We need to identify the longest contiguous portion containing
an equal number of zeroes and ones.

We will derive a solution that finds this in linear time.


2. INITIAL THINKING: HOW DO WE IDENTIFY EQUAL COUNTS?
-------------------------------------------------------------------------------

The most direct way to think about this problem is to count zeroes
and ones in every possible contiguous subarray.

For example:

    [0, 1, 0, 0, 1, 1, 0]

For each possible starting position, we could expand the subarray,
maintain the number of zeroes and ones, and check whether they are equal.

However, this approach can take O(n^2) time.

We want to find a more efficient solution.

The important observation is:

    A subarray has an equal number of zeroes and ones if:

        count(0) == count(1)

We need to transform this condition into something that can be
efficiently tracked using prefix sums.


3. THE KEY OBSERVATION: TRANSFORM 0 INTO -1
-------------------------------------------------------------------------------

This is the most important mathematical observation in the problem.

Instead of treating:

    0 as 0
    1 as 1

We transform the array conceptually as follows:

    Original 0 -> -1
    Original 1 -> +1

Why does this help?

Because now an equal number of zeroes and ones produces a sum of zero.

Consider:

    Original array:

        [0, 1, 0, 1]

    Transformed array:

        [-1, 1, -1, 1]

Calculate the sum:

    -1 + 1 - 1 + 1 = 0

There are two zeroes and two ones.

Now consider:

    Original array:

        [0, 0, 1, 1]

    Transformed array:

        [-1, -1, 1, 1]

Calculate the sum:

    -1 - 1 + 1 + 1 = 0

Again, the number of zeroes and ones is equal.

Therefore:

    Equal number of zeroes and ones
                  |
                  V
    Sum of transformed elements = 0

THIS IS THE FOUNDATION OF OUR SOLUTION.


4. UNDERSTANDING PREFIX SUM
-------------------------------------------------------------------------------

A prefix sum represents the cumulative sum of elements from the beginning
of an array up to a particular index.

For a transformed array:

    [-1, 1, -1, 1]

The running prefix sums are:

    Index:       0    1    2    3

    Value:      -1    1   -1    1

    Prefix:     -1    0   -1    0

We can calculate them as:

    runningSum += currentElement;

Now comes the most important observation:

IF THE SAME PREFIX SUM OCCURS AT TWO DIFFERENT INDICES,
THE SUM OF THE ELEMENTS BETWEEN THOSE INDICES IS ZERO.

Let's understand why.

Suppose:

    prefixSum[i] = prefixSum[j]

where i < j.

The sum of the elements between i + 1 and j is:

    prefixSum[j] - prefixSum[i]

Since both prefix sums are equal:

    prefixSum[j] - prefixSum[i] = 0

Therefore:

    Sum of subarray = 0

And because we transformed zeroes into -1 and ones into +1:

    Sum of subarray = 0
             |
             V
    Equal number of zeroes and ones

This gives us a powerful technique:

    If a prefix sum appears again, we have found a balanced subarray.


5. WHY WE USE AN UNORDERED_MAP
-------------------------------------------------------------------------------

We need to remember the indices at which different prefix sums first appear.

For this purpose, we use:

    unordered_map<int, int> mp;

The mapping represents:

    Prefix Sum -> Earliest Index

For example:

    mp[-1] = 0
    mp[0]  = 1
    mp[2]  = 4

This means:

    Prefix sum -1 first appeared at index 0.
    Prefix sum  0 first appeared at index 1.
    Prefix sum  2 first appeared at index 4.

Why do we store the earliest index?

Because our objective is to maximize the length of a balanced subarray.

Suppose a prefix sum first appears at index 2 and appears again at index 8.

The subarray length is:

    8 - 2 = 6

If we instead stored a later occurrence at index 5:

    8 - 5 = 3

We would obtain a shorter subarray.

Therefore:

    For the longest subarray problem, always preserve the earliest
    occurrence of each prefix sum.

This is one of the most important lessons from this problem.


6. WHY DO WE INITIALIZE mp[0] = -1?
-------------------------------------------------------------------------------

Our implementation contains:

    mp[0] = -1;

This line is extremely important.

It represents an imaginary prefix sum of zero before the beginning
of the array.

Why do we need it?

Consider:

    nums = [0, 1]

After transformation:

    [-1, 1]

The running sums are:

    Index 0 -> -1
    Index 1 ->  0

At index 1, the running sum becomes zero.

If we already had prefix sum zero at index -1, then:

    Current index - Previous index

    1 - (-1) = 2

This correctly gives us the length of the entire array.

Without:

    mp[0] = -1;

we would fail to correctly identify balanced subarrays beginning
at index zero.

GENERAL RULE:

    When using prefix sums to find a subarray beginning at index zero,
    initializing the appropriate prefix sum at index -1 is often necessary.

For this problem:

    mp[0] = -1;


7. COMPLETE APPROACH
-------------------------------------------------------------------------------

We maintain four important variables:

    unordered_map<int, int> mp;
    int n = nums.size();
    int runningSum = 0;
    int maxlength = 0;

PURPOSE OF EACH VARIABLE:

A. mp

    Stores the earliest index at which each prefix sum occurs.

    Mapping:

        Prefix Sum -> Earliest Index

B. n

    Stores the size of the input array.

C. runningSum

    Maintains the cumulative sum of our transformed array.

    We do not actually need to create a separate transformed array.

    We can directly update runningSum while traversing nums.

D. maxlength

    Stores the maximum length of any balanced subarray found so far.


STEP 1: INITIALIZE THE HASH MAP

    mp[0] = -1;

This handles subarrays beginning at index zero.

STEP 2: TRAVERSE THE ARRAY

    for (int i = 0; i < n; i++)

We process every element from left to right.

STEP 3: TRANSFORM THE CURRENT ELEMENT CONCEPTUALLY

    if (nums[i] == 0) {
        runningSum -= 1;
    }
    else {
        runningSum += 1;
    }

If the current element is zero, subtract one.

If the current element is one, add one.

This maintains the transformed prefix sum.

STEP 4: CHECK WHETHER THE PREFIX SUM HAS BEEN SEEN BEFORE

    if (mp.find(runningSum) != mp.end())

This checks whether the current prefix sum already exists in the map.

If it exists, we have encountered the same prefix sum at an earlier index.

Therefore, the elements between the previous occurrence and the
current index have a sum of zero.

That means the corresponding subarray contains an equal number
of zeroes and ones.

STEP 5: CALCULATE THE SUBARRAY LENGTH

    maxlength = max(maxlength, i - mp[runningSum]);

We calculate:

    Current Index - Earliest Previous Index

Then we update maxlength if the newly discovered subarray is longer.

STEP 6: STORE A NEW PREFIX SUM

    else {
        mp[runningSum] = i;
    }

If the prefix sum has never appeared before, we store its index.

IMPORTANT:

We only store the prefix sum when it is encountered for the first time.

We DO NOT overwrite an existing index.

Why?

Because keeping the earliest occurrence gives us the maximum possible
subarray length when the same prefix sum appears again.

STEP 7: RETURN THE ANSWER

    return maxlength;

After traversing the complete array, maxlength contains the length
of the longest balanced subarray.


8. COMPLETE DRY RUN
-------------------------------------------------------------------------------

INPUT:

    nums = [0, 1, 0, 0, 1, 1, 0]

INITIALIZATION:

    runningSum = 0
    maxlength = 0

    mp[0] = -1

We now process every element.


-------------------------------------------
ITERATION 1
-------------------------------------------

    i = 0
    nums[i] = 0

Since the element is zero:

    runningSum -= 1

    runningSum = -1

Check:

    Is -1 already present in mp?

    No.

Therefore, store:

    mp[-1] = 0

Current state:

    runningSum = -1
    maxlength = 0


-------------------------------------------
ITERATION 2
-------------------------------------------

    i = 1
    nums[i] = 1

Since the element is one:

    runningSum += 1

    runningSum = 0

Check:

    Is 0 already present in mp?

    Yes.

We initially stored:

    mp[0] = -1

Calculate the subarray length:

    i - mp[0]

    1 - (-1) = 2

Update:

    maxlength = max(0, 2)

    maxlength = 2

Current state:

    runningSum = 0
    maxlength = 2


-------------------------------------------
ITERATION 3
-------------------------------------------

    i = 2
    nums[i] = 0

Update:

    runningSum -= 1

    runningSum = -1

Check:

    Is -1 already present?

    Yes.

We stored:

    mp[-1] = 0

Calculate:

    2 - 0 = 2

Update:

    maxlength = max(2, 2)

    maxlength = 2

We do not overwrite mp[-1].

This is important because index 0 is its earliest occurrence.


-------------------------------------------
ITERATION 4
-------------------------------------------

    i = 3
    nums[i] = 0

Update:

    runningSum -= 1

    runningSum = -2

Check:

    Is -2 already present?

    No.

Store:

    mp[-2] = 3

Current state:

    runningSum = -2
    maxlength = 2


-------------------------------------------
ITERATION 5
-------------------------------------------

    i = 4
    nums[i] = 1

Update:

    runningSum += 1

    runningSum = -1

Check:

    Is -1 already present?

    Yes.

Earliest occurrence:

    mp[-1] = 0

Calculate:

    4 - 0 = 4

Update:

    maxlength = max(2, 4)

    maxlength = 4

The balanced subarray is:

    nums[1 ... 4] = [1, 0, 0, 1]

It contains:

    Zeroes = 2
    Ones   = 2

Therefore, its length is 4.


-------------------------------------------
ITERATION 6
-------------------------------------------

    i = 5
    nums[i] = 1

Update:

    runningSum += 1

    runningSum = 0

Check:

    Is 0 already present?

    Yes.

Earliest occurrence:

    mp[0] = -1

Calculate:

    5 - (-1) = 6

Update:

    maxlength = max(4, 6)

    maxlength = 6

The balanced subarray is:

    nums[0 ... 5] = [0, 1, 0, 0, 1, 1]

It contains:

    Zeroes = 3
    Ones   = 3

Therefore, its length is 6.


-------------------------------------------
ITERATION 7
-------------------------------------------

    i = 6
    nums[i] = 0

Update:

    runningSum -= 1

    runningSum = -1

Check:

    Is -1 already present?

    Yes.

Earliest occurrence:

    mp[-1] = 0

Calculate:

    6 - 0 = 6

Update:

    maxlength = max(6, 6)

    maxlength = 6


FINAL ANSWER:

    6

The longest balanced subarray is:

    [0, 1, 0, 0, 1, 1]


9. DRY RUN SUMMARY TABLE
-------------------------------------------------------------------------------

Input:

    nums = [0, 1, 0, 0, 1, 1, 0]

Initial map:

    {0 : -1}

The following table summarizes each iteration.

    Index | Element | Running Sum | Previous Index | Length | Maximum
    ------------------------------------------------------------------
      0   |    0    |     -1      |       New       |   -    |   0
      1   |    1    |      0      |       -1        |   2    |   2
      2   |    0    |     -1      |        0        |   2    |   2
      3   |    0    |     -2      |       New       |   -    |   2
      4   |    1    |     -1      |        0        |   4    |   4
      5   |    1    |      0      |       -1        |   6    |   6
      6   |    0    |     -1      |        0        |   6    |   6

Final answer:

    6


10. WHY WE DO NOT OVERWRITE THE HASH MAP
-------------------------------------------------------------------------------

Consider this:

    nums = [0, 1, 0, 0, 1, 1]

The transformed prefix sums are:

    Index:       0    1    2    3    4    5

    Prefix:     -1    0   -1   -2   -1    0

Suppose we encounter prefix sum -1 at:

    Index 0
    Index 2
    Index 4

For the longest subarray, we want to preserve:

    mp[-1] = 0

At index 4:

    4 - 0 = 4

If we overwrite the map:

    mp[-1] = 2

Then:

    4 - 2 = 2

We would lose the longer valid subarray.

Therefore:

    NEVER OVERWRITE THE FIRST OCCURRENCE OF A PREFIX SUM
    WHEN FINDING THE LONGEST SUBARRAY USING THIS PATTERN.

This is a reusable DSA pattern.


11. IMPORTANT DISTINCTION: LONGEST VS SHORTEST SUBARRAY
-------------------------------------------------------------------------------

This problem asks for the LONGEST balanced subarray.

Therefore, we preserve the EARLIEST index of each prefix sum.

Why?

    Current Index - Earliest Index = Maximum Distance

If a problem asks for the SHORTEST subarray with a particular prefix-sum
relationship, we may need to use the latest useful occurrence instead,
depending on the exact problem constraints and whether the condition
permits such a lookup.

Remember:

    LONGEST SUBARRAY -> EARLIEST INDEX
    SHORTEST SUBARRAY -> OFTEN LATEST USEFUL INDEX

This is an important distinction for prefix-sum interview questions.


12. WHY WE DO NOT NEED A SEPARATE PREFIX SUM ARRAY
-------------------------------------------------------------------------------

We could create an additional array:

    vector<int> prefix(n);

Then calculate every prefix sum and process it afterward.

However, that is unnecessary.

We only need the current running sum.

Therefore, we maintain:

    int runningSum = 0;

During the same traversal, we:

    1. Update the running sum.
    2. Check whether it exists in the map.
    3. Update the maximum length or store its first index.

This makes the implementation cleaner and avoids allocating
an additional prefix-sum array.

The hash map itself stores the information we need.


13. IMPORTANT EDGE CASES
-------------------------------------------------------------------------------

CASE 1: EMPTY ARRAY

    nums = []

Expected output:

    0

The loop does not execute, and maxlength remains zero.

CASE 2: ONLY ZEROES

    nums = [0, 0, 0, 0]

No subarray can contain an equal number of zeroes and ones.

Expected output:

    0

CASE 3: ONLY ONES

    nums = [1, 1, 1, 1]

No balanced subarray exists.

Expected output:

    0

CASE 4: EQUAL NUMBER OF ZEROES AND ONES IN THE ENTIRE ARRAY

    nums = [0, 1, 0, 1]

The entire array is balanced.

Expected output:

    4

The initial map entry mp[0] = -1 allows us to detect it.

CASE 5: BALANCED SUBARRAY IN THE MIDDLE

    nums = [1, 1, 0, 0, 1]

The subarray:

    [1, 1, 0, 0]

is balanced.

Expected output:

    4

CASE 6: NO BALANCED SUBARRAY

    nums = [0, 0, 0]

Expected output:

    0


14. TIME COMPLEXITY ANALYSIS
-------------------------------------------------------------------------------

Let:

    n = number of elements in nums

We traverse the array exactly once:

    for (int i = 0; i < n; i++)

For every element, we perform:

    1. One running-sum update.
    2. One hash-map lookup.
    3. One constant-time maximum calculation or map insertion.

Average unordered_map lookup and insertion take O(1) time.

Therefore:

    O(n) * O(1) = O(n)

FINAL TIME COMPLEXITY:

    O(n) average time.

IMPORTANT C++ DETAIL:

unordered_map does not guarantee O(1) worst-case operations.

In pathological collision scenarios, an individual operation can take O(n).

Therefore, the theoretical worst-case time of this implementation
can be O(n^2), although its expected/average complexity is O(n).


15. SPACE COMPLEXITY ANALYSIS
-------------------------------------------------------------------------------

We use:

    unordered_map<int, int> mp;

In the worst case, every prefix sum can be different.

Therefore, the map can contain up to n + 1 entries, including
the initial prefix sum of zero.

The remaining variables:

    n
    runningSum
    maxlength
    i

require constant space.

Therefore:

    FINAL AUXILIARY SPACE COMPLEXITY = O(n)


16. WHY THIS SOLUTION IS OPTIMAL
-------------------------------------------------------------------------------

A brute-force approach can examine all possible contiguous subarrays
and take O(n^2) time.

Our solution uses:

    1. Mathematical transformation.
    2. Running prefix sum.
    3. Hash-map lookup.
    4. Earliest index tracking.

This reduces the expected running time to O(n).

We only traverse the array once, and we do not need to construct
any additional transformed array.

This is an efficient and interview-ready solution.


17. REUSABLE PREFIX SUM PATTERN
-------------------------------------------------------------------------------

This problem teaches a general technique.

Whenever a problem asks for a longest subarray satisfying some
prefix-sum relationship, consider:

    1. Transforming the input if necessary.
    2. Maintaining a running prefix sum.
    3. Using a hash map to store the earliest occurrence.
    4. Looking for a repeated prefix sum or another required prefix sum.
    5. Calculating the distance between indices.

For this particular problem:

    0 -> -1
    1 -> +1

    Equal zeroes and ones
           |
           V
    Subarray sum = 0
           |
           V
    Repeated prefix sum
           |
           V
    Current Index - Earliest Index
           |
           V
    Maximum Balanced Subarray Length


18. INTERVIEW QUESTIONS AND ANSWERS
-------------------------------------------------------------------------------

Q1. Why do we convert zeroes into -1?

ANSWER:

Because an equal number of zeroes and ones then produces a sum of zero.
This converts a frequency-equality problem into a prefix-sum problem.

Q2. Why do we initialize mp[0] = -1?

ANSWER:

To handle balanced subarrays that begin at index zero.

Q3. Why do we store the earliest index?

ANSWER:

Because the distance between the current index and the earliest
occurrence of the same prefix sum gives the longest possible
balanced subarray ending at the current index.

Q4. Why don't we overwrite an existing prefix sum?

ANSWER:

Overwriting it could replace an earlier index with a later one,
reducing the length of future subarrays.

Q5. Why use unordered_map?

ANSWER:

It allows us to associate each prefix sum with its earliest index
and retrieve that index in average O(1) time.

Q6. What is the time complexity?

ANSWER:

O(n) average time.

Q7. What is the space complexity?

ANSWER:

O(n), because the map can store up to n + 1 distinct prefix sums.


19. FINAL COMPLEXITY SUMMARY
-------------------------------------------------------------------------------

PROBLEM:

    LeetCode 525 - Contiguous Array

APPROACH:

    Prefix Sum + Hashing + Earliest Index Tracking

TRANSFORMATION:

    0 -> -1
    1 -> +1

DATA STRUCTURE:

    unordered_map<int, int>

MAP REPRESENTATION:

    Prefix Sum -> Earliest Index

INITIALIZATION:

    mp[0] = -1

TIME COMPLEXITY:

    O(n) average

SPACE COMPLEXITY:

    O(n)

KEY CONCEPT:

    Same prefix sum at two indices means the subarray between them
    has a transformed sum of zero.

    A transformed sum of zero means equal numbers of zeroes and ones.

STATUS:

    CORRECT AND OPTIMAL AVERAGE-TIME IMPLEMENTATION


20. FINAL C++ IMPLEMENTATION
-------------------------------------------------------------------------------
*/

class Solution {
public:
    int findMaxLength(vector<int>& nums) {
        unordered_map<int, int> mp;
        int n = nums.size();
        int runningSum = 0;
        int maxlength = 0;

        // Handle balanced subarrays starting from index zero.
        mp[0] = -1;

        for (int i = 0; i < n; i++) {

            // Transform zero into -1 and one into +1.
            if (nums[i] == 0) {
                runningSum -= 1;
            }
            else {
                runningSum += 1;
            }

            // If this prefix sum has appeared before,
            // the subarray between the two indices is balanced.
            if (mp.find(runningSum) != mp.end()) {

                // Calculate the length using the earliest occurrence.
                maxlength = max(maxlength, i - mp[runningSum]);
            }

            else {

                // Store only the first occurrence of each prefix sum.
                mp[runningSum] = i;
            }
        }

        return maxlength;
    }
};


/*
===============================================================================
FINAL PERSONAL REVISION CHECKLIST
===============================================================================

Before solving this problem again without looking at the solution,
make sure you can explain these points independently:

[ ] Why do we transform 0 into -1?
[ ] Why does a zero transformed sum indicate equal zeroes and ones?
[ ] Why does a repeated prefix sum identify a balanced subarray?
[ ] Why do we initialize mp[0] = -1?
[ ] Why do we store the earliest index?
[ ] Why do we avoid overwriting an existing prefix sum?
[ ] Why is the time complexity O(n) on average?
[ ] Why is the auxiliary space complexity O(n)?

MOST IMPORTANT TAKEAWAY:

    For longest-subarray prefix-sum problems, remember the relationship
    between repeated prefix sums and the distance between their indices.

    The earliest occurrence is what allows us to maximize that distance.

===============================================================================
END OF REVISION DOCUMENT
===============================================================================
*/
