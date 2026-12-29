/*
================================================================================
                    LEETCODE 560 - SUBARRAY SUM EQUALS K
================================================================================

TOPIC:
    Arrays
    Prefix Sum
    Hashing
    Unordered Map
    Subarray Problems

DIFFICULTY:
    Medium

PROBLEM LINK:
    https://leetcode.com/problems/subarray-sum-equals-k/

LANGUAGE:
    C++

APPROACH:
    Prefix Sum + Hash Map (Frequency Counting)

TIME COMPLEXITY:
    O(n) Average

SPACE COMPLEXITY:
    O(n)

================================================================================
1. PROBLEM STATEMENT
================================================================================

Given an array of integers nums and an integer k, return the total number
of subarrays whose sum is equal to k.

A subarray is a contiguous non-empty sequence of elements within an array.

IMPORTANT:
    1. We need to count the number of valid subarrays.
    2. We are not required to return the subarrays themselves.
    3. A subarray must be contiguous.
    4. Negative numbers and zero are allowed.
    5. The subarray must be non-empty.

EXAMPLE 1:

    Input:
        nums = [1, 1, 1]
        k = 2

    Valid subarrays:
        [1, 1]  -> Starting at index 0
        [1, 1]  -> Starting at index 1

    Output:
        2


EXAMPLE 2:

    Input:
        nums = [1, 2, 3]
        k = 3

    Valid subarrays:
        [1, 2]
        [3]

    Output:
        2


EXAMPLE 3:

    Input:
        nums = [1, 2, 3, -2, 2]
        k = 3

    Valid subarrays:
        [1, 2]
        [3]
        [3, -2, 2]

    Output:
        3


================================================================================
2. UNDERSTANDING THE PROBLEM
================================================================================

The first thing we need to understand is the meaning of a subarray.

A subarray is a contiguous portion of an array.

For example:

    nums = [1, 2, 3, 4]

Possible subarrays include:

    [1]
    [2]
    [3]
    [4]
    [1, 2]
    [2, 3]
    [3, 4]
    [1, 2, 3]
    [2, 3, 4]
    [1, 2, 3, 4]

However:

    [1, 3]

is NOT a subarray because the elements are not contiguous.

OUR OBJECTIVE:

    Find every possible non-empty contiguous subarray whose sum equals k
    and return the total count.

The word COUNT is very important.

We are not looking for:
    - The maximum subarray.
    - The minimum subarray.
    - The longest subarray.
    - A single subarray with sum k.

We need the total number of such subarrays.


================================================================================
3. INITIAL THINKING: BRUTE FORCE APPROACH
================================================================================

Initially, we can think of generating every possible subarray and calculating
its sum.

The most straightforward approach is to use two nested loops.

The outer loop chooses the starting index.

The inner loop chooses the ending index and keeps adding elements.

PSEUDOCODE:

    count = 0

    for i from 0 to n-1:

        currentSum = 0

        for j from i to n-1:

            currentSum += nums[j]

            if currentSum == k:
                count++

    return count


C++ IMPLEMENTATION:

    int subarraySum(vector<int>& nums, int k) {

        int n = nums.size();
        int count = 0;

        for (int i = 0; i < n; i++) {

            int currentSum = 0;

            for (int j = i; j < n; j++) {

                currentSum += nums[j];

                if (currentSum == k) {
                    count++;
                }
            }
        }

        return count;
    }


WHY DOES THIS WORK?

    1. The outer loop selects every possible starting position.
    2. The inner loop explores every possible ending position.
    3. currentSum maintains the sum of the current subarray.
    4. Whenever currentSum equals k, we increment the answer.

TIME COMPLEXITY:

    O(n^2)

SPACE COMPLEXITY:

    O(1)


WHY IS THIS NOT THE BEST APPROACH?

The nested loops examine all possible starting and ending positions.

For a large array, this can become expensive.

We need a better approach.

This leads us to PREFIX SUM.


================================================================================
4. UNDERSTANDING PREFIX SUM
================================================================================

Prefix sum is the cumulative sum of array elements from the beginning of
the array up to a particular index.

Consider:

    nums = [1, 2, 3, 4]

The prefix sums are:

    Index:       0    1    2    3

    nums:        1    2    3    4

    Prefix:      1    3    6    10


HOW ARE PREFIX SUMS CALCULATED?

    prefixSum = 0

    prefixSum += 1  -> 1
    prefixSum += 2  -> 3
    prefixSum += 3  -> 6
    prefixSum += 4  -> 10


THE IMPORTANT MATHEMATICAL RELATIONSHIP:

Suppose:

    prefixSum[i] = sum of elements from index 0 through i.

The sum of a subarray from index j+1 through index i is:

    prefixSum[i] - prefixSum[j]

Therefore:

    Subarray Sum = Current Prefix Sum - Previous Prefix Sum


OUR TARGET:

We want:

    Subarray Sum = k

Substituting the prefix sum relationship:

    Current Prefix Sum - Previous Prefix Sum = k


Rearranging:

    Previous Prefix Sum = Current Prefix Sum - k


THIS IS THE MOST IMPORTANT FORMULA IN THIS PROBLEM:

    previousPrefixSum = currentPrefixSum - k


WHY IS THIS IMPORTANT?

Instead of checking every possible subarray, we can calculate the current
prefix sum and search whether the required previous prefix sum has already
appeared.

If it has appeared, we have found one or more valid subarrays.


================================================================================
5. WHY HASHING?
================================================================================

Now we know that for every current prefix sum, we need to check whether:

    currentPrefixSum - k

has appeared previously.

We could use a vector to store previous prefix sums, but searching through
a vector would take O(n) time in the worst case for each element.

That could bring us back to O(n^2).

A better solution is to use an unordered_map.

C++:

    unordered_map<int, int> mp;


WHAT DOES THIS MAP STORE?

    KEY:
        A previously encountered prefix sum.

    VALUE:
        The frequency of that prefix sum.

For example:

    mp[3] = 2;

This means that the prefix sum 3 has appeared twice.

WHY DO WE STORE FREQUENCIES?

Because the same prefix sum can occur multiple times.

Every previous occurrence can represent a different starting position for
a valid subarray.

Therefore, we cannot simply increment count by one.

We must add the frequency of the required previous prefix sum.


================================================================================
6. THE COMPLETE LOGIC
================================================================================

We maintain three important variables:

    1. prefixSum
       Maintains the cumulative sum of the array.

    2. count
       Stores the total number of valid subarrays.

    3. mp
       Stores previously encountered prefix sums and their frequencies.


STEP 1: INITIALIZE THE MAP

    unordered_map<int, int> mp;

STEP 2: INITIALIZE VARIABLES

    int prefixSum = 0;
    int count = 0;

STEP 3: INITIALIZE THE EMPTY PREFIX

    mp[0] = 1;


WHY DO WE WRITE mp[0] = 1?

This is one of the most important concepts in this problem.

Imagine:

    nums = [3, 1, 2]
    k = 3

At the first index:

    prefixSum = 3

We calculate:

    prefixSum - k

    3 - 3 = 0

We need to find whether prefix sum 0 has appeared previously.

But before processing any element, our prefix sum is naturally zero.

Therefore, we initialize:

    mp[0] = 1;


WHAT DOES THIS REPRESENT?

It represents the empty prefix before the beginning of the array.

It allows us to count subarrays that start at index 0.

For example:

    nums = [3]
    k = 3

    prefixSum = 3

    prefixSum - k = 0

    mp[0] = 1

Therefore:

    count += mp[0]

    count = 1


Without mp[0] = 1, we would miss subarrays that begin at index zero.


STEP 4: TRAVERSE THE ARRAY

    for (int i = 0; i < n; i++) {

        prefixSum += nums[i];

    }


STEP 5: SEARCH FOR THE REQUIRED PREFIX SUM

    if (mp.find(prefixSum - k) != mp.end()) {

        count += mp[prefixSum - k];

    }


WHY DO WE USE mp.find()?

    mp.find(key)

searches for a particular key in the unordered_map.

If the key exists, it returns an iterator pointing to that key.

If the key does not exist, it returns mp.end().

Therefore:

    mp.find(prefixSum - k) != mp.end()

means that the required previous prefix sum exists.

WHY DO WE ADD THE FREQUENCY?

    count += mp[prefixSum - k];

Because the same prefix sum may have appeared multiple times.

Every occurrence represents a different possible starting position.

For example:

    mp[3] = 2

If the required prefix sum is 3, there are two previous occurrences.

Therefore, we must add 2 to our answer.


STEP 6: RECORD THE CURRENT PREFIX SUM

    mp[prefixSum]++;

This increments the frequency of the current prefix sum.

We need to store it because it may be useful when processing future elements.


IMPORTANT ORDER:

    1. Update prefixSum.
    2. Search for prefixSum - k.
    3. Add the corresponding frequency to count.
    4. Increment the frequency of the current prefixSum.

We must search before inserting the current prefix sum.

This ensures that we do not accidentally count an empty subarray when k = 0.


================================================================================
7. COMPLETE DRY RUN
================================================================================

Consider:

    nums = [1, 2, 3, -2, 2]
    k = 3

INITIALIZATION:

    prefixSum = 0
    count = 0

    mp = {
        0 : 1
    }


ITERATION 1:

    i = 0
    nums[i] = 1

    prefixSum = 0 + 1 = 1

    requiredPrefix = prefixSum - k

    requiredPrefix = 1 - 3 = -2

    Is -2 present in mp?

    NO.

    count = 0

    Insert current prefix sum:

    mp[1]++


MAP:

    0 : 1
    1 : 1


ITERATION 2:

    i = 1
    nums[i] = 2

    prefixSum = 1 + 2 = 3

    requiredPrefix = 3 - 3 = 0

    Is 0 present?

    YES.

    mp[0] = 1

    count += 1

    count = 1

    Insert current prefix sum:

    mp[3]++


MAP:

    0 : 1
    1 : 1
    3 : 1


VALID SUBARRAY:

    [1, 2]


ITERATION 3:

    i = 2
    nums[i] = 3

    prefixSum = 3 + 3 = 6

    requiredPrefix = 6 - 3 = 3

    Is 3 present?

    YES.

    mp[3] = 1

    count += 1

    count = 2

    Insert current prefix sum:

    mp[6]++


MAP:

    0 : 1
    1 : 1
    3 : 1
    6 : 1


VALID SUBARRAY:

    [3]


ITERATION 4:

    i = 3
    nums[i] = -2

    prefixSum = 6 - 2 = 4

    requiredPrefix = 4 - 3 = 1

    Is 1 present?

    YES.

    mp[1] = 1

    count += 1

    count = 3

    Insert current prefix sum:

    mp[4]++


MAP:

    0 : 1
    1 : 1
    3 : 1
    4 : 1
    6 : 1


VALID SUBARRAY:

    [2, 3, -2]


ITERATION 5:

    i = 4
    nums[i] = 2

    prefixSum = 4 + 2 = 6

    requiredPrefix = 6 - 3 = 3

    Is 3 present?

    YES.

    mp[3] = 1

    count += 1

    count = 4

    Insert current prefix sum:

    mp[6]++


FINAL MAP:

    0 : 1
    1 : 1
    3 : 1
    4 : 1
    6 : 2


FINAL ANSWER:

    4


VALID SUBARRAYS:

    [1, 2]
    [3]
    [2, 3, -2]
    [3, -2, 2]


IMPORTANT:

The same prefix sum 6 occurred twice.

That is why:

    mp[6] = 2

This is exactly why we use frequency counting rather than simply storing
whether a prefix sum has appeared.


================================================================================
8. ANOTHER IMPORTANT EXAMPLE: REPEATED PREFIX SUMS
================================================================================

Consider:

    nums = [1, -1, 0]
    k = 0

Initially:

    mp[0] = 1
    prefixSum = 0
    count = 0


INDEX 0:

    prefixSum = 1

    requiredPrefix = 1 - 0 = 1

    Not found.

    mp[1]++


INDEX 1:

    prefixSum = 0

    requiredPrefix = 0

    mp[0] = 1

    count = 1

    mp[0]++


INDEX 2:

    prefixSum = 0

    requiredPrefix = 0

    mp[0] = 2

    count += 2

    count = 3


FINAL ANSWER:

    3


VALID SUBARRAYS:

    [1, -1]
    [0]
    [1, -1, 0]


THIS EXAMPLE DEMONSTRATES TWO IMPORTANT THINGS:

    1. Negative numbers and zero are handled correctly.

    2. We must add the frequency of the required prefix sum, not just
       increment count by one.


================================================================================
9. IMPORTANT MISTAKES AND MISCONCEPTIONS
================================================================================

MISTAKE 1: USING ONLY count++

INCORRECT:

    if (mp.find(prefixSum - k) != mp.end()) {
        count++;
    }

WHY IS THIS WRONG?

A required prefix sum may have appeared multiple times.

For example:

    mp[0] = 3

If the required prefix sum is zero, three valid subarrays end at the
current index.

Incrementing count only once would miss two valid subarrays.

CORRECT:

    count += mp[prefixSum - k];


MISTAKE 2: FORGETTING mp[0] = 1

If we forget this initialization, we miss subarrays starting at index zero.

CORRECT:

    mp[0] = 1;


MISTAKE 3: INSERTING THE CURRENT PREFIX SUM BEFORE LOOKUP

The correct order is:

    1. Calculate current prefix sum.
    2. Search for prefixSum - k.
    3. Update count.
    4. Insert current prefix sum.

This is particularly important when k = 0.

If we insert first, the current prefix sum could match itself and incorrectly
represent an empty subarray.


MISTAKE 4: THINKING PREFIX SUMS MUST ALWAYS INCREASE

Prefix sums do not necessarily increase.

Consider:

    nums = [5, -10, 3]

Prefix sums:

    5
    -5
    -2

Negative values can decrease the cumulative sum.

This algorithm handles negative numbers because it relies on the mathematical
relationship between prefix sums, not on their order or monotonicity.


MISTAKE 5: CONFUSING ARRAY ELEMENTS WITH MAP KEYS

The unordered_map does NOT store individual array elements.

It stores:

    KEY   = cumulative prefix sum
    VALUE = frequency of that prefix sum

For example:

    mp[6] = 2

means that the cumulative prefix sum 6 has appeared twice.

It does not mean that the number 6 appears twice in nums.


================================================================================
10. WHY UNORDERED_MAP?
================================================================================

We use:

    unordered_map<int, int> mp;

Because we need fast average-case insertion and lookup.

COMPARISON:

    vector:
        Searching for a value may take O(n).

    map:
        Lookup and insertion take O(log n).

    unordered_map:
        Lookup and insertion take O(1) average time.


WHY NOT AN ORDINARY ARRAY?

Prefix sums can be negative or large.

For example:

    -100000
    500000
    1000000

Using an ordinary frequency array would require handling a potentially
large range and negative indexes.

An unordered_map is more suitable because it stores only the prefix sums
that actually occur.


================================================================================
11. FINAL OPTIMIZED C++ SOLUTION
================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    int subarraySum(vector<int>& nums, int k) {

        unordered_map<int, int> mp;

        int n = nums.size();

        int prefixSum = 0;
        int count = 0;

        // Empty prefix: allows subarrays starting at index 0.
        mp[0] = 1;

        for (int i = 0; i < n; i++) {

            // Calculate the current cumulative prefix sum.
            prefixSum += nums[i];

            // Find how many previous prefix sums can form
            // a subarray whose sum equals k.
            if (mp.find(prefixSum - k) != mp.end()) {

                count += mp[prefixSum - k];

            }

            // Record the current prefix sum for future elements.
            mp[prefixSum]++;

        }

        return count;
    }
};


/*
================================================================================
12. COMPLEXITY ANALYSIS
================================================================================

LET:

    n = number of elements in nums.


TIME COMPLEXITY:

    O(n) AVERAGE

WHY?

    1. We traverse the array exactly once.
    2. Each iteration performs a constant number of operations.
    3. unordered_map lookup takes O(1) average time.
    4. unordered_map insertion/update takes O(1) average time.

Therefore:

    O(n)


IMPORTANT:

unordered_map operations are average O(1), not guaranteed O(1) in every
possible case. Hash collisions can cause worse performance.


SPACE COMPLEXITY:

    O(n)

WHY?

In the worst case, every prefix sum may be different.

Therefore, the unordered_map may store up to n + 1 distinct prefix sums,
including the initial empty prefix.

Hence:

    O(n)


================================================================================
13. INTERVIEW EXPLANATION
================================================================================

If an interviewer asks:

"Explain your approach."

A strong explanation would be:

"I would initially consider a brute-force approach using two nested loops
to generate every possible subarray and calculate its sum. However, that
would take O(n^2) time.

To optimize the solution, I use prefix sums.

The key observation is that the sum of a subarray ending at the current
index can be calculated by subtracting an earlier prefix sum from the
current prefix sum.

If the current prefix sum is P and the required subarray sum is k, then
we need a previous prefix sum equal to P - k.

I maintain an unordered_map where the key represents a previously
encountered prefix sum and the value represents its frequency.

For every element, I update the current prefix sum, look for prefixSum - k,
and add its frequency to the answer.

Finally, I insert the current prefix sum into the map.

I initialize the map with mp[0] = 1 to account for subarrays that start
at index zero.

This gives an average time complexity of O(n) and an auxiliary space
complexity of O(n)."


================================================================================
14. IMPORTANT PATTERN: PREFIX SUM + FREQUENCY HASHING
================================================================================

This problem teaches a reusable pattern.

WHENEVER A PROBLEM ASKS:

    Count the number of contiguous subarrays whose sum equals k.

THINK ABOUT:

    Prefix Sum + Hash Map


GENERAL TEMPLATE:

    unordered_map<int, int> mp;

    mp[0] = 1;

    int prefixSum = 0;
    int count = 0;

    for (int num : nums) {

        prefixSum += num;

        int required = prefixSum - k;

        if (mp.find(required) != mp.end()) {
            count += mp[required];
        }

        mp[prefixSum]++;
    }


IMPORTANT DISTINCTION:

    If the problem asks for the NUMBER of valid subarrays:

        Store prefix sum FREQUENCIES.

    If the problem asks for the LONGEST valid subarray:

        We may need to store the FIRST occurrence of each prefix sum.

The map's stored value depends on what the problem asks us to calculate.


================================================================================
15. RELATED PROBLEMS TO PRACTICE
================================================================================

These problems help strengthen the prefix sum and hashing pattern.

    1. LeetCode 560 - Subarray Sum Equals K
       Current problem.

    2. LeetCode 974 - Subarray Sums Divisible by K
       Prefix sum + remainder frequency map.

    3. LeetCode 525 - Contiguous Array
       Prefix sum transformation + first occurrence hashmap.

    4. LeetCode 523 - Continuous Subarray Sum
       Prefix sum + remainder tracking.

    5. LeetCode 930 - Binary Subarrays With Sum
       Prefix sum + frequency map.

    6. LeetCode 1248 - Count Number of Nice Subarrays
       Prefix sum + frequency counting.


================================================================================
16. FINAL REVISION CHECKLIST
================================================================================

Before an interview, make sure you can explain all of these without
looking at the solution:

    [ ] What is a subarray?

    [ ] What is a prefix sum?

    [ ] Why is subarraySum = currentPrefix - previousPrefix?

    [ ] How do we derive previousPrefix = currentPrefix - k?

    [ ] Why do we use unordered_map?

    [ ] What does the map KEY represent?

    [ ] What does the map VALUE represent?

    [ ] Why do we initialize mp[0] = 1?

    [ ] Why do we add mp[prefixSum - k] instead of count++?

    [ ] Why do we search before inserting the current prefix sum?

    [ ] Why does this solution work with negative numbers?

    [ ] What are the time and space complexities?

    [ ] Can we explain the solution without looking at the code?


================================================================================
17. FINAL TAKEAWAYS
================================================================================

THE MOST IMPORTANT FORMULA:

    previousPrefixSum = currentPrefixSum - k


THE MOST IMPORTANT INITIALIZATION:

    mp[0] = 1;


THE MOST IMPORTANT LOOKUP:

    count += mp[prefixSum - k];


THE MOST IMPORTANT UPDATE:

    mp[prefixSum]++;


THE MOST IMPORTANT CONCEPT:

    A frequency map stores how many times a prefix sum has appeared,
    because every previous occurrence may represent a different valid
    starting position for a subarray.


================================================================================
                    END OF LEETCODE 560 REVISION NOTES
================================================================================

PERSONAL LEARNING NOTE:

    The goal is not simply to memorize this implementation.

    The real goal is to understand how the brute-force approach leads
    to prefix sums, how prefix sums lead to a mathematical relationship,
    and how hashing allows us to optimize the search.

    Once this pattern becomes familiar, several other subarray problems
    become easier to recognize and solve.

    Keep practicing. Understand the pattern. Then implement it independently.

================================================================================
*/
