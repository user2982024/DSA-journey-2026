/*
================================================================================
                  LEETCODE 974 - SUBARRAY SUMS DIVISIBLE BY K
================================================================================

TOPIC:
    Arrays
    Prefix Sum
    Hashing
    Unordered Map
    Modular Arithmetic
    Remainder Frequency Counting

DIFFICULTY:
    Medium

PROBLEM LINK:
    https://leetcode.com/problems/subarray-sums-divisible-by-k/

LANGUAGE:
    C++

APPROACH:
    Prefix Sum + Remainder + Frequency Hash Map

TIME COMPLEXITY:
    O(n) Average

SPACE COMPLEXITY:
    O(min(n, k)) distinct remainders for positive k.
    O(n) is also a valid general upper bound.

================================================================================
1. PROBLEM STATEMENT
================================================================================

Given an integer array nums and an integer k, return the number of
non-empty subarrays whose sum is divisible by k.

A subarray is a contiguous, non-empty sequence of elements within an array.

A number is divisible by k if its remainder after division by k is zero.

MATHEMATICAL CONDITION:

    sum % k == 0


EXAMPLE 1:

    Input:
        nums = [4, 5, 0, -2, -3, 1]
        k = 5

    Output:
        7

    Explanation:

        There are seven non-empty subarrays whose sums are divisible by 5.


EXAMPLE 2:

    Input:
        nums = [5]
        k = 9

    Output:
        0


EXAMPLE 3:

    Input:
        nums = [-1, 2, 9]
        k = 2

    Output:
        2


================================================================================
2. UNDERSTANDING THE PROBLEM
================================================================================

Our objective is to count all contiguous subarrays whose sum is divisible
by k.

For example:

    nums = [2, 3, 1]
    k = 5

Possible subarrays include:

    [2]          Sum = 2
    [3]          Sum = 3
    [1]          Sum = 1
    [2, 3]       Sum = 5
    [3, 1]       Sum = 4
    [2, 3, 1]    Sum = 6

Only one subarray has a sum divisible by 5:

    [2, 3]

Therefore:

    Output = 1


IMPORTANT OBSERVATIONS:

    1. We need to count valid subarrays.
    2. Subarrays must be contiguous.
    3. Subarrays must be non-empty.
    4. Negative numbers are allowed.
    5. The sum must be divisible by k.
    6. We are not required to return the actual subarrays.


================================================================================
3. INITIAL THINKING: BRUTE FORCE APPROACH
================================================================================

The simplest approach is to generate every possible subarray and calculate
its sum.

We can use two nested loops.

PSEUDOCODE:

    count = 0

    for i from 0 to n-1:

        currentSum = 0

        for j from i to n-1:

            currentSum += nums[j]

            if currentSum % k == 0:

                count++

    return count


C++ IMPLEMENTATION:

    int subarraysDivByK(vector<int>& nums, int k) {

        int n = nums.size();
        int count = 0;

        for (int i = 0; i < n; i++) {

            int currentSum = 0;

            for (int j = i; j < n; j++) {

                currentSum += nums[j];

                if (currentSum % k == 0) {
                    count++;
                }
            }
        }

        return count;
    }


WHY DOES THIS WORK?

    1. The outer loop selects every possible starting index.
    2. The inner loop explores every possible ending index.
    3. currentSum maintains the sum of the current subarray.
    4. If currentSum % k == 0, the subarray is valid.

TIME COMPLEXITY:

    O(n^2)

SPACE COMPLEXITY:

    O(1)


WHY DO WE NEED OPTIMIZATION?

For a large array, generating every possible subarray becomes expensive.

We need a way to determine whether a subarray sum is divisible by k
without repeatedly calculating every possible subarray.

This leads us to PREFIX SUM + MODULAR ARITHMETIC.


================================================================================
4. UNDERSTANDING PREFIX SUM
================================================================================

A prefix sum represents the cumulative sum of array elements from the
beginning of the array up to a particular index.

Consider:

    nums = [4, 5, 0, -2, -3, 1]

The prefix sums are:

    Index:          0    1    2    3    4    5

    nums:           4    5    0   -2   -3    1

    Prefix Sum:     4    9    9    7    4    5


HOW ARE THEY CALCULATED?

    prefixSum = 0

    prefixSum += 4   -> 4
    prefixSum += 5   -> 9
    prefixSum += 0   -> 9
    prefixSum += -2  -> 7
    prefixSum += -3  -> 4
    prefixSum += 1   -> 5


THE FUNDAMENTAL SUBARRAY FORMULA:

Suppose we have two prefix sums:

    P1 = Previous Prefix Sum
    P2 = Current Prefix Sum

Then:

    Subarray Sum = P2 - P1


OUR CONDITION:

We want the subarray sum to be divisible by k.

Therefore:

    (P2 - P1) % k == 0


================================================================================
5. THE MOST IMPORTANT MATHEMATICAL OBSERVATION
================================================================================

We know:

    (P2 - P1) % k == 0


This means that the difference between the two prefix sums must be
divisible by k.

Rearranging the mathematical condition:

    P2 - P1 = multiple of k

Therefore:

    P2 and P1 must have the SAME REMAINDER when divided by k.


MATHEMATICAL PROPERTY:

    If:

        P1 % k == P2 % k

    Then:

        (P2 - P1) % k == 0


EXAMPLE:

    k = 5

    P1 = 4
    P2 = 9

    4 % 5 = 4
    9 % 5 = 4

    Both prefix sums have the same remainder.

    Difference:

        9 - 4 = 5

        5 % 5 = 0

    Therefore, the subarray between these prefix sums is divisible by 5.


ANOTHER EXAMPLE:

    k = 5

    P1 = 7
    P2 = 12

    7 % 5 = 2
    12 % 5 = 2

    Difference:

        12 - 7 = 5

        5 % 5 = 0

    Again, the subarray sum is divisible by 5.


THE KEY INSIGHT:

    Instead of storing every prefix sum, we only need to store the
    REMAINDER of each prefix sum.


================================================================================
6. WHY DO WE USE AN UNORDERED_MAP?
================================================================================

We need to remember how many times each remainder has appeared.

Therefore, we use:

    unordered_map<int, int> mp;


WHAT DOES THIS MAP STORE?

    KEY:
        A remainder obtained from a prefix sum.

    VALUE:
        The frequency of that remainder.


EXAMPLE:

    mp[2] = 3;

This means that remainder 2 has appeared three times among the previously
processed prefix sums.


WHY DO WE STORE FREQUENCIES?

Because the same remainder may occur multiple times.

Every previous occurrence can form a different valid subarray ending at
the current index.

Therefore, we must add the frequency of the current remainder to count.

We cannot simply increment count by one.


================================================================================
7. WHY DO WE INITIALIZE mp[0] = 1?
================================================================================

This is one of the most important parts of this problem.

We initialize:

    mp[0] = 1;


WHAT DOES IT MEAN?

Before processing any array elements, the prefix sum is zero.

Its remainder is also zero.

We treat this as an empty prefix before the beginning of the array.

This allows us to count valid subarrays that start at index zero.


EXAMPLE:

    nums = [5, 2]
    k = 5


Initially:

    prefixSum = 0

    mp[0] = 1


Process the first element:

    prefixSum = 5

    remainder = 5 % 5

    remainder = 0


Now:

    mp[0] = 1

The remainder has already appeared once.

Therefore:

    count += mp[0]

    count = 1


The valid subarray is:

    [5]


WITHOUT mp[0] = 1:

We would miss subarrays that begin at index zero.

This initialization is essential.


================================================================================
8. UNDERSTANDING THE REMAINDER CALCULATION
================================================================================

Inside the loop, we calculate:

    remainder = prefixSum % k;


This gives us the remainder of the current prefix sum.

For example:

    prefixSum = 14
    k = 5

    remainder = 14 % 5

    remainder = 4


However, there is an important issue when negative numbers are involved.


================================================================================
9. HANDLING NEGATIVE REMAINDERS
================================================================================

In C++, the % operator returns a remainder whose sign can be negative
when the dividend is negative.

For example:

    -2 % 5 = -2


MATHEMATICAL MODULO:

    The normalized remainder should be between 0 and k-1 when k is positive.

Therefore, for positive k, we normalize the remainder using:

    remainder = (remainder + k) % k;


WHY DOES THIS WORK?

Suppose:

    prefixSum = -2
    k = 5

First:

    remainder = -2 % 5

    remainder = -2


Now normalize:

    remainder = (-2 + 5) % 5

    remainder = 3 % 5

    remainder = 3


The normalized remainder is 3.


ANOTHER EXAMPLE:

    prefixSum = -7
    k = 5

First:

    remainder = -7 % 5

    remainder = -2


Normalize:

    remainder = (-2 + 5) % 5

    remainder = 3


FINAL NORMALIZED REMAINDER:

    3


IMPORTANT:

    remainder = (remainder + k) % k;

This normalization assumes k is positive, which is guaranteed by the
constraints of LeetCode 974.


WHY IS NORMALIZATION IMPORTANT?

Suppose one prefix sum produces remainder:

    -2

Another prefix sum produces:

    3

Mathematically, these are equivalent modulo 5.

Both represent the same remainder class.

But if we store -2 and 3 as separate map keys, our hashmap will fail to
recognize that they are equivalent.

Normalization ensures that equivalent remainders use the same key.


================================================================================
10. COMPLETE ALGORITHM
================================================================================

We maintain:

    1. prefixSum
       Maintains the cumulative sum.

    2. remainder
       Stores the normalized remainder of the current prefix sum.

    3. count
       Stores the total number of valid subarrays.

    4. mp
       Stores the frequency of previously encountered remainders.


STEP 1:

    Create an unordered_map.

        unordered_map<int, int> mp;


STEP 2:

    Initialize variables.

        int prefixSum = 0;
        int count = 0;
        int remainder = 0;


STEP 3:

    Initialize the empty prefix.

        mp[0] = 1;


STEP 4:

    Traverse the array.

        for (int i = 0; i < n; i++) {


STEP 5:

    Update the current prefix sum.

        prefixSum += nums[i];


STEP 6:

    Calculate the current remainder.

        remainder = prefixSum % k;


STEP 7:

    Normalize the remainder.

        remainder = (remainder + k) % k;


STEP 8:

    Check whether this remainder has appeared previously.

        if (mp.find(remainder) != mp.end()) {

            count += mp[remainder];

        }


STEP 9:

    Record the current remainder.

        mp[remainder]++;


STEP 10:

    Return the answer.

        return count;


================================================================================
11. COMPLETE DRY RUN
================================================================================

INPUT:

    nums = [4, 5, 0, -2, -3, 1]

    k = 5


INITIALIZATION:

    prefixSum = 0

    count = 0

    remainder = 0

    mp = {
        0 : 1
    }


ITERATION 1:

    i = 0

    nums[i] = 4

    prefixSum = 0 + 4

    prefixSum = 4


    remainder = 4 % 5

    remainder = 4


    Normalize:

        remainder = (4 + 5) % 5

        remainder = 4


    Is remainder 4 present?

        NO.


    count = 0


    Insert remainder:

        mp[4]++


MAP:

    0 : 1
    4 : 1


ITERATION 2:

    i = 1

    nums[i] = 5

    prefixSum = 4 + 5

    prefixSum = 9


    remainder = 9 % 5

    remainder = 4


    Normalize:

        remainder = (4 + 5) % 5

        remainder = 4


    Is remainder 4 present?

        YES.


    mp[4] = 1


    count += 1

    count = 1


    Insert remainder:

        mp[4]++


MAP:

    0 : 1
    4 : 2


VALID SUBARRAY:

    [5]

    Its sum is 5, which is divisible by 5.


ITERATION 3:

    i = 2

    nums[i] = 0

    prefixSum = 9 + 0

    prefixSum = 9


    remainder = 9 % 5

    remainder = 4


    Is remainder 4 present?

        YES.


    mp[4] = 2


    count += 2

    count = 3


    Insert remainder:

        mp[4]++


MAP:

    0 : 1
    4 : 3


VALID SUBARRAYS ENDING HERE:

    [0]
    [5, 0]


ITERATION 4:

    i = 3

    nums[i] = -2

    prefixSum = 9 - 2

    prefixSum = 7


    remainder = 7 % 5

    remainder = 2


    Normalize:

        remainder = (2 + 5) % 5

        remainder = 2


    Is remainder 2 present?

        NO.


    count = 3


    Insert remainder:

        mp[2]++


MAP:

    0 : 1
    2 : 1
    4 : 3


ITERATION 5:

    i = 4

    nums[i] = -3

    prefixSum = 7 - 3

    prefixSum = 4


    remainder = 4 % 5

    remainder = 4


    Is remainder 4 present?

        YES.


    mp[4] = 3


    count += 3

    count = 6


    Insert remainder:

        mp[4]++


MAP:

    0 : 1
    2 : 1
    4 : 4


VALID SUBARRAYS ENDING HERE:

    [-2, -3]
    [0, -2, -3]
    [5, 0, -2, -3]


ITERATION 6:

    i = 5

    nums[i] = 1

    prefixSum = 4 + 1

    prefixSum = 5


    remainder = 5 % 5

    remainder = 0


    Is remainder 0 present?

        YES.


    mp[0] = 1


    count += 1

    count = 7


    Insert remainder:

        mp[0]++


FINAL MAP:

    0 : 2
    2 : 1
    4 : 4


FINAL ANSWER:

    7


================================================================================
12. WHY DO WE LOOK UP THE SAME REMAINDER?
================================================================================

This is the most important distinction between LeetCode 560 and LeetCode 974.


LEETCODE 560:

    Subarray Sum Equals K

    Mathematical relationship:

        Current Prefix - Previous Prefix = k

    Rearranging:

        Previous Prefix = Current Prefix - k

    Therefore, we search:

        mp.find(prefixSum - k)


LEETCODE 974:

    Subarray Sums Divisible by K

    Mathematical relationship:

        (Current Prefix - Previous Prefix) % k == 0

    This means:

        Current Prefix % k == Previous Prefix % k

    Therefore, we search:

        mp.find(remainder)


THE DIFFERENCE:

    LC 560:

        Search for prefixSum - k.

    LC 974:

        Search for the same remainder.


WHY DON'T WE SEARCH FOR remainder - k?

Because we do not need the previous prefix sum to equal a particular
numerical value.

We only need its remainder to match the current remainder.

For example:

    k = 5

    Current Prefix = 9

    Current Remainder = 4

    Previous Prefix = 4

    Previous Remainder = 4


The difference:

    9 - 4 = 5

    5 % 5 = 0


Both remainders are equal, so the subarray is valid.

Searching for remainder - k would not represent the mathematical
condition we derived.


================================================================================
13. IMPORTANT MISTAKES AND MISCONCEPTIONS
================================================================================

MISTAKE 1: SEARCHING FOR remainder - k

INCORRECT:

    if (mp.find(remainder - k) != mp.end()) {
        count += mp[remainder - k];
    }


WHY IS THIS WRONG?

The mathematical condition requires two prefix sums to have the same
remainder.

We are not searching for remainder minus k.

CORRECT:

    if (mp.find(remainder) != mp.end()) {
        count += mp[remainder];
    }


MISTAKE 2: FORGETTING mp[0] = 1

Without this initialization, subarrays beginning at index zero may not
be counted.

CORRECT:

    mp[0] = 1;


MISTAKE 3: IGNORING NEGATIVE REMAINDERS

INCORRECT FOR GENERAL NEGATIVE PREFIX SUMS:

    remainder = prefixSum % k;


This can produce a negative remainder in C++.

CORRECT FOR POSITIVE k:

    remainder = prefixSum % k;

    remainder = (remainder + k) % k;


MISTAKE 4: USING count++ INSTEAD OF ADDING FREQUENCY

INCORRECT:

    count++;


CORRECT:

    count += mp[remainder];


WHY?

If the same remainder has occurred three times previously, there are
three valid subarrays ending at the current index.

We must add all three.


MISTAKE 5: THINKING THE MAP STORES ARRAY ELEMENTS

The map does not store the original elements of nums.

It stores:

    KEY   = normalized prefix remainder

    VALUE = frequency of that remainder


================================================================================
14. WHY UNORDERED_MAP?
================================================================================

We use:

    unordered_map<int, int> mp;


Because we need fast average-case insertion and lookup.

COMPARISON:

    vector:
        Searching for a particular remainder may require O(n).

    map:
        Lookup and insertion take O(log n).

    unordered_map:
        Lookup and insertion take O(1) average time.


ANOTHER POSSIBLE APPROACH:

Because k is positive, the possible normalized remainders are:

    0, 1, 2, ..., k-1

We could use a frequency vector of size k.

For example:

    vector<int> freq(k, 0);

    freq[0] = 1;

    freq[remainder]++;


This would also work for this problem.

However, unordered_map is a perfectly valid solution and follows the
hashing pattern we are practicing.


================================================================================
15. FINAL OPTIMIZED C++ SOLUTION
================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    int subarraysDivByK(vector<int>& nums, int k) {

        unordered_map<int, int> mp;

        int n = nums.size();

        int prefixSum = 0;
        int count = 0;
        int remainder = 0;

        // Empty prefix: allows subarrays starting at index 0.
        mp[0] = 1;

        for (int i = 0; i < n; i++) {

            // Calculate the current cumulative prefix sum.
            prefixSum += nums[i];

            // Calculate the remainder of the current prefix sum.
            remainder = prefixSum % k;

            // Normalize negative remainders.
            remainder = (remainder + k) % k;

            // If this remainder has appeared before,
            // each previous occurrence forms a valid subarray.
            if (mp.find(remainder) != mp.end()) {

                count += mp[remainder];

            }

            // Record the frequency of the current remainder.
            mp[remainder]++;

        }

        return count;
    }
};


/*
================================================================================
16. COMPLEXITY ANALYSIS
================================================================================

LET:

    n = number of elements in nums.

    k = positive divisor.


TIME COMPLEXITY:

    O(n) AVERAGE


WHY?

    1. We traverse the array exactly once.
    2. Every iteration performs constant-time arithmetic operations.
    3. Hashmap lookup takes O(1) average time.
    4. Hashmap insertion/update takes O(1) average time.

Therefore:

    O(n)


SPACE COMPLEXITY:

    O(min(n, k)) distinct remainder keys.

WHY?

    1. We can process at most n + 1 prefix sums.
    2. For positive k, normalized remainders can only be between
       0 and k - 1.
    3. Therefore, the map cannot contain more than k distinct keys
       or n + 1 distinct keys.

The general upper bound is:

    O(n)


IMPORTANT:

unordered_map operations have average O(1) complexity, not guaranteed
O(1) in the worst case.


================================================================================
17. INTERVIEW EXPLANATION
================================================================================

If an interviewer asks:

"Explain your approach."

A strong explanation would be:

"I would initially consider a brute-force approach using two nested loops
to generate every possible subarray and check whether its sum is divisible
by k. That approach would take O(n^2) time.

To optimize it, I use prefix sums and modular arithmetic.

The key observation is that the sum of a subarray is the difference between
two prefix sums.

For a subarray sum to be divisible by k, the difference between those
prefix sums must be divisible by k.

This means both prefix sums must have the same remainder when divided by k.

I maintain an unordered_map where the key represents a normalized
remainder and the value represents how many times that remainder has
appeared previously.

For each element, I update the prefix sum, calculate its remainder,
normalize it to handle negative numbers, and check how many times that
remainder has appeared before.

Each previous occurrence represents a valid subarray ending at the
current index, so I add its frequency to the answer.

I initialize the map with mp[0] = 1 to account for subarrays starting
at index zero.

Finally, I record the current remainder's frequency.

This gives an average time complexity of O(n), with O(min(n, k))
auxiliary space for positive k."


================================================================================
18. IMPORTANT PATTERN: PREFIX SUM + REMAINDER FREQUENCY
================================================================================

WHENEVER A PROBLEM ASKS:

    Count the number of contiguous subarrays whose sum is divisible by k.

THINK ABOUT:

    Prefix Sum + Modular Arithmetic + Hashing


GENERAL TEMPLATE:

    unordered_map<int, int> mp;

    mp[0] = 1;

    int prefixSum = 0;
    int count = 0;

    for (int num : nums) {

        prefixSum += num;

        int remainder = prefixSum % k;

        remainder = (remainder + k) % k;

        if (mp.find(remainder) != mp.end()) {

            count += mp[remainder];

        }

        mp[remainder]++;
    }


IMPORTANT DISTINCTION:

    LC 560:
        Store prefix sum frequencies.
        Search for prefixSum - k.

    LC 974:
        Store normalized remainder frequencies.
        Search for the same remainder.


================================================================================
19. RELATED PROBLEMS TO PRACTICE
================================================================================

These problems will help strengthen this pattern.

    1. LeetCode 560 - Subarray Sum Equals K
       Prefix sum + frequency hashmap.

    2. LeetCode 525 - Contiguous Array
       Prefix sum transformation + first occurrence hashmap.

    3. LeetCode 523 - Continuous Subarray Sum
       Prefix sum + remainder tracking.

    4. LeetCode 930 - Binary Subarrays With Sum
       Prefix sum + frequency hashmap.

    5. LeetCode 1248 - Count Number of Nice Subarrays
       Prefix sum + frequency counting.


================================================================================
20. FINAL REVISION CHECKLIST
================================================================================

Before an interview, make sure you can explain all these concepts:

    [ ] What is a subarray?

    [ ] What is a prefix sum?

    [ ] How do we calculate the sum of a subarray using two prefix sums?

    [ ] Why does equal remainder imply a divisible difference?

    [ ] Why do we store remainders instead of complete prefix sums?

    [ ] Why do we use unordered_map?

    [ ] What does the map key represent?

    [ ] What does the map value represent?

    [ ] Why do we initialize mp[0] = 1?

    [ ] Why do we search for the same remainder?

    [ ] Why don't we search for remainder - k?

    [ ] Why do we normalize negative remainders?

    [ ] Why do we add the frequency instead of incrementing count once?

    [ ] What are the time and space complexities?

    [ ] Can we explain the mathematical relationship independently?


================================================================================
21. FINAL TAKEAWAYS
================================================================================

THE MOST IMPORTANT MATHEMATICAL PROPERTY:

    (P2 - P1) % k == 0

    WHEN:

    P2 % k == P1 % k


THE MOST IMPORTANT INITIALIZATION:

    mp[0] = 1;


THE MOST IMPORTANT REMAINDER NORMALIZATION:

    remainder = (remainder + k) % k;


THE MOST IMPORTANT LOOKUP:

    count += mp[remainder];


THE MOST IMPORTANT UPDATE:

    mp[remainder]++;


THE MOST IMPORTANT CONCEPT:

    Two prefix sums with the same remainder modulo k have a difference
    divisible by k.

    Therefore, every previous occurrence of the current remainder
    represents a valid subarray ending at the current index.


================================================================================
22. COMPARISON: LEETCODE 560 VS LEETCODE 974
================================================================================

                         LEETCODE 560
                    SUBARRAY SUM EQUALS K

    Goal:
        Count subarrays whose sum equals k.

    Mathematical condition:

        Current Prefix - Previous Prefix = k

    Map key:

        Prefix Sum

    Lookup:

        prefixSum - k

    Map value:

        Frequency of the prefix sum.


                         LEETCODE 974
                 SUBARRAY SUMS DIVISIBLE BY K

    Goal:
        Count subarrays whose sum is divisible by k.

    Mathematical condition:

        (Current Prefix - Previous Prefix) % k == 0

    Map key:

        Normalized Prefix Remainder

    Lookup:

        remainder

    Map value:

        Frequency of the remainder.


COMMON CONCEPTS:

    1. Both use prefix sums.
    2. Both use unordered_map.
    3. Both initialize mp[0] = 1.
    4. Both add the frequency of previous occurrences.
    5. Both update the map after checking.
    6. Both count non-empty contiguous subarrays.

KEY DIFFERENCE:

    LC 560 searches for a particular previous prefix sum.

    LC 974 searches for a matching previous remainder.


================================================================================
                    END OF LEETCODE 974 REVISION NOTES
================================================================================

PERSONAL LEARNING NOTE:

    The objective is not simply to memorize this implementation.

    Understand how the brute-force approach leads to prefix sums.

    Understand how the prefix sum formula leads to modular arithmetic.

    Understand why equal remainders produce a divisible subarray sum.

    Understand why we need frequency counting.

    Once these connections become clear, the solution becomes a natural
    consequence of the mathematics rather than something we memorize.

    Keep building your fundamentals, one pattern at a time.

================================================================================
*/