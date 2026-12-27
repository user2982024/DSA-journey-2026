/*
===============================================================================
                 LEETCODE #350 - INTERSECTION OF TWO ARRAYS II
===============================================================================

Difficulty: Easy
Topic: Arrays, Hashing, Frequency Counting
Data Structure: unordered_map
Approach: Frequency Map / Hash Map
Language: C++

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

Given two integer arrays nums1 and nums2, return an array containing their
intersection.

Every element in the result must appear as many times as it appears in BOTH
arrays.

In other words, if an element appears:

    - 3 times in nums1
    - 2 times in nums2

Then it must appear 2 times in the answer.

The order of elements in the returned array does not matter.

Example 1:

    Input:
        nums1 = [1, 2, 2, 1]
        nums2 = [2, 2]

    Output:
        [2, 2]

    Explanation:
        The number 2 appears twice in both arrays.
        Therefore, it appears twice in the intersection.

Example 2:

    Input:
        nums1 = [4, 9, 5]
        nums2 = [9, 4, 9, 8, 4]

    Output:
        [4, 9]

    Explanation:
        4 appears once in nums1 and twice in nums2.
        Therefore, it can appear only once in the answer.

        9 appears once in nums1 and twice in nums2.
        Therefore, it can also appear only once.

        5 and 8 do not have a common occurrence.

Important:
    Unlike the simpler Intersection of Two Arrays problem (#349), this
    problem considers duplicate occurrences.

===============================================================================
2. UNDERSTANDING THE CORE CONCEPT
===============================================================================

The most important thing to understand is that we are not simply checking
whether an element exists in both arrays.

We must also track HOW MANY TIMES that element occurs.

Consider:

    nums1 = [1, 2, 2, 3, 3, 3]

We can represent its frequency using a Hash Map:

    Element       Frequency
       1              1
       2              2
       3              3

The Hash Map stores:

    freqMap[element] = number of occurrences of that element.

In C++, we use:

    unordered_map<int, int> freqMap;

Here:

    - First int  = the element (key).
    - Second int = its frequency (value).

For example:

    freqMap[2] = 2;
    freqMap[3] = 3;

This allows us to efficiently check an element's frequency and update it.

===============================================================================
3. APPROACH: FREQUENCY MAP
===============================================================================

Our solution uses two main traversals.

STEP 1: Count the frequency of every element in nums1.

    for (int i = 0; i < m; i ++) {
        freqMap[nums1[i]] ++;
    }

For every element in nums1, we increment its frequency in the map.

For example:

    nums1 = [1, 2, 2, 1]

After this loop:

    freqMap[1] = 2
    freqMap[2] = 2

We have now stored the available occurrences of every element.

STEP 2: Traverse nums2 and find common occurrences.

    for (int j = 0; j < n; j ++) {

        if (freqMap.find(nums2[j]) != freqMap.end()
            && freqMap[nums2[j]] > 0) {

            ans.push_back(nums2[j]);
            freqMap[nums2[j]] --;
        }
    }

For every element in nums2, we check two conditions.

CONDITION 1:

    freqMap.find(nums2[j]) != freqMap.end()

This checks whether the current element exists as a key in our Hash Map.

Understanding find():

    freqMap.find(value)

It returns an iterator pointing to the element if it exists.

If the element does not exist, it returns:

    freqMap.end()

Therefore:

    freqMap.find(value) != freqMap.end()

means that the element exists in the map.

CONDITION 2:

    freqMap[nums2[j]] > 0

This checks whether at least one unused occurrence of the current element
is still available.

Why do we need this condition?

Because an element can appear multiple times in nums2, but we cannot add
more occurrences than are available in nums1.

For example:

    nums1 = [1, 2, 2]
    nums2 = [2, 2, 2]

The frequency of 2 in nums1 is only 2.

After adding two occurrences of 2 to the answer, its remaining frequency
becomes zero.

The third occurrence must not be added.

STEP 3: Add the matching element and consume its frequency.

    ans.push_back(nums2[j]);
    freqMap[nums2[j]] --;

These two statements are the heart of the solution.

First:

    ans.push_back(nums2[j]);

We add the actual element to our answer.

Second:

    freqMap[nums2[j]] --;

We decrease its frequency because one available occurrence has now been
used.

This ensures that the same occurrence cannot be used more than once.

STEP 4: Return the answer.

    return ans;

After traversing nums2, the answer contains exactly the common occurrences.

===============================================================================
4. COMPLETE DRY RUN - EXAMPLE 1
===============================================================================

Input:

    nums1 = [1, 2, 2, 1]
    nums2 = [2, 2]

Initially:

    freqMap = {}
    ans = []

------------------------- FIRST ARRAY -------------------------

We traverse nums1 and count frequencies.

Iteration 1:

    nums1[0] = 1

    freqMap[1] ++

    Map:
        1 -> 1

Iteration 2:

    nums1[1] = 2

    freqMap[2] ++

    Map:
        1 -> 1
        2 -> 1

Iteration 3:

    nums1[2] = 2

    freqMap[2] ++

    Map:
        1 -> 1
        2 -> 2

Iteration 4:

    nums1[3] = 1

    freqMap[1] ++

    Map:
        1 -> 2
        2 -> 2

Frequency counting is complete.

------------------------- SECOND ARRAY -------------------------

Now we traverse nums2 = [2, 2].

Iteration 1:

    nums2[0] = 2

Check:

    Does 2 exist in freqMap?
        YES

    Is freqMap[2] > 0?
        YES

Therefore:

    ans.push_back(2);
    freqMap[2] --;

Current state:

    ans = [2]

    freqMap:
        1 -> 2
        2 -> 1

Iteration 2:

    nums2[1] = 2

Check:

    Does 2 exist in freqMap?
        YES

    Is freqMap[2] > 0?
        YES

Therefore:

    ans.push_back(2);
    freqMap[2] --;

Current state:

    ans = [2, 2]

    freqMap:
        1 -> 2
        2 -> 0

Both occurrences have been consumed.

Final output:

    [2, 2]

===============================================================================
5. IMPORTANT DRY RUN - HANDLING EXTRA DUPLICATES
===============================================================================

Consider:

    nums1 = [1, 2, 2]
    nums2 = [2, 2, 2, 3]

After processing nums1:

    freqMap:
        1 -> 1
        2 -> 2

Now process nums2.

First element: 2

    Frequency = 2
    Add 2 to answer.
    Decrease frequency to 1.

    ans = [2]

Second element: 2

    Frequency = 1
    Add 2 to answer.
    Decrease frequency to 0.

    ans = [2, 2]

Third element: 2

    Frequency = 0

    The second condition fails.

    Nothing is added.

Fourth element: 3

    3 does not exist in the map.

    Nothing is added.

Final output:

    [2, 2]

This example demonstrates why we need BOTH conditions:

    1. The element must exist in the map.
    2. Its remaining frequency must be greater than zero.

===============================================================================
6. WHY DO WE DECREMENT THE FREQUENCY?
===============================================================================

This is one of the most important ideas in this problem.

Imagine that we have:

    nums1 = [5, 5]
    nums2 = [5, 5, 5, 5]

The frequency map initially contains:

    freqMap[5] = 2

We have only two available occurrences of 5.

Every time we add 5 to the answer, we consume one occurrence.

    Initial frequency: 2

    First match:
        Add 5
        Frequency becomes 1

    Second match:
        Add 5
        Frequency becomes 0

    Third match:
        Frequency is 0
        Do not add 5

    Fourth match:
        Frequency is 0
        Do not add 5

Final answer:

    [5, 5]

Without decrementing the frequency, we could incorrectly add too many
duplicates.

Therefore, decrementing the frequency is essential to correctness.

===============================================================================
7. WHY USE unordered_map?
===============================================================================

We could use nested loops to compare every element of nums1 with every
element of nums2.

However, that approach can take O(m * n) time.

Instead, we use:

    unordered_map<int, int>

It provides average O(1) time complexity for:

    - Inserting a key.
    - Finding a key.
    - Accessing its value.
    - Updating its frequency.

This makes our solution much more efficient.

The map also handles duplicate elements naturally because each key stores
a frequency rather than just a true/false existence value.

===============================================================================
8. CORRECTNESS REASONING
===============================================================================

Why does this algorithm always produce the correct intersection?

There are three important observations.

OBSERVATION 1:

After the first loop, freqMap[x] stores the number of occurrences of x
in nums1.

OBSERVATION 2:

We add an element x to ans only when:

    - x exists in freqMap.
    - Its remaining frequency is greater than zero.

Therefore, we never add an element that does not occur in nums1, and we
never use more occurrences than nums1 provides.

OBSERVATION 3:

Each time an element is added to ans, its frequency decreases by exactly
one.

Consequently, the number of times x is added cannot exceed its original
frequency in nums1.

We also traverse nums2 only once, so the number of times x is added cannot
exceed its frequency in nums2.

Thus, the number of times each element appears in the answer is:

    min(frequency in nums1, frequency in nums2)

That is exactly the definition of the intersection with multiplicity.

Therefore, the algorithm is correct.

===============================================================================
9. TIME COMPLEXITY ANALYSIS
===============================================================================

Let:

    m = nums1.size()
    n = nums2.size()

FIRST LOOP:

    for (int i = 0; i < m; i ++) {
        freqMap[nums1[i]] ++;
    }

We traverse nums1 once.

Average time complexity:

    O(m)

SECOND LOOP:

    for (int j = 0; j < n; j ++) {
        ...
    }

We traverse nums2 once.

Each map lookup and frequency update takes average O(1) time.

Average time complexity:

    O(n)

PUSHING INTO ANSWER:

    ans.push_back(nums2[j]);

Each push_back operation takes amortized O(1) time.

There can be at most min(m, n) successful insertions, so the total cost
is O(min(m, n)), already bounded by the two traversals.

TOTAL AVERAGE TIME COMPLEXITY:

    O(m + n)

Note:

unordered_map operations can take O(n) in the worst case due to hash
collisions, so the overall worst-case time can be O(m * n).

For normal expected hash-map performance, we use:

    O(m + n)

SPACE COMPLEXITY:

The Hash Map can store at most m distinct keys.

    O(m)

The answer vector can contain at most min(m, n) elements.

    O(min(m, n))

Therefore:

    Auxiliary space excluding the returned answer: O(m)

    Including the answer vector: O(m + min(m, n))

===============================================================================
10. EDGE CASES
===============================================================================

CASE 1: Both arrays are empty.

    nums1 = []
    nums2 = []

    Output = []

CASE 2: No common elements.

    nums1 = [1, 2, 3]
    nums2 = [4, 5, 6]

    Output = []

CASE 3: One array contains duplicates.

    nums1 = [1, 1, 1]
    nums2 = [1]

    Output = [1]

CASE 4: Both arrays contain different duplicate counts.

    nums1 = [2, 2, 2, 3]
    nums2 = [2, 2, 3, 3]

    Output = [2, 2, 3]

CASE 5: Arrays contain negative numbers.

    nums1 = [-1, -1, 2]
    nums2 = [-1, 2, 2]

    Output = [-1, 2]

CASE 6: Arrays are identical.

    nums1 = [1, 2, 2]
    nums2 = [1, 2, 2]

    Output = [1, 2, 2]

Our solution handles all these cases.

===============================================================================
11. IMPORTANT C++ CONCEPTS USED
===============================================================================

1. unordered_map<int, int>

   Stores key-value pairs.

   Example:

       unordered_map<int, int> freqMap;

       freqMap[10] = 3;

   This means the element 10 has a frequency of 3.

2. The [] operator

       freqMap[nums1[i]] ++;

   Accesses the value associated with a key.

   If the key does not exist, operator[] inserts it with a default-
   initialized value. For int, that value is zero.

   Therefore, the first increment changes its frequency from 0 to 1.

3. find()

       freqMap.find(nums2[j])

   Searches for the specified key.

4. end()

       freqMap.end()

   Represents the past-the-end iterator.

   Comparing find() with end() tells us whether a key exists.

5. push_back()

       ans.push_back(nums2[j]);

   Adds an element to the end of a vector.

6. Frequency decrement

       freqMap[nums2[j]] --;

   Consumes one available occurrence of the matched element.

===============================================================================
12. COMMON MISTAKES TO AVOID
===============================================================================

MISTAKE 1: Checking only whether an element exists.

    if (freqMap.find(nums2[j]) != freqMap.end())

Why is this insufficient?

Because the element might exist in the map but its remaining frequency
could already be zero.

Always check:

    freqMap[nums2[j]] > 0

MISTAKE 2: Forgetting to decrement frequency.

If we do not decrement, repeated elements in nums2 can be added more
times than they appear in nums1.

MISTAKE 3: Adding the frequency instead of the actual element.

Incorrect:

    ans.push_back(freqMap[nums2[j]]);

Correct:

    ans.push_back(nums2[j]);

Remember:

    freqMap[nums2[j]] = frequency

    nums2[j] = actual array element

We need to return the actual element, not its frequency.

MISTAKE 4: Confusing #349 with #350.

    #349 - Intersection of Two Arrays:
        Each common distinct element appears only once.

    #350 - Intersection of Two Arrays II:
        Common elements appear as many times as they occur in both arrays.

Always identify whether the problem requires unique elements or
duplicate occurrences.

===============================================================================
13. ALTERNATIVE APPROACHES
===============================================================================

APPROACH 1: BRUTE FORCE

Compare every element of nums1 with elements of nums2 while tracking
which elements have already been used.

Time complexity:

    O(m * n)

This is less efficient for large arrays.

APPROACH 2: SORTING + TWO POINTERS

Sort both arrays.

Use two pointers:

    i = 0
    j = 0

Compare:

    If nums1[i] == nums2[j]:
        Add the element to the answer.
        Increment both pointers.

    Else if nums1[i] < nums2[j]:
        Increment i.

    Else:
        Increment j.

Time complexity:

    O(m log m + n log n)

The two-pointer traversal itself takes:

    O(m + n)

This approach is useful when modifying or sorting the input arrays is
acceptable.

APPROACH 3: HASH MAP (OUR SOLUTION)

Count the frequencies in nums1, then traverse nums2 and consume matching
frequencies.

Average time complexity:

    O(m + n)

This is the approach we implemented.

===============================================================================
14. INTERVIEW EXPLANATION
===============================================================================

If an interviewer asks you to explain your solution, you can say:

"I use an unordered_map to store the frequency of every element in the
first array.

Then I traverse the second array. For each element, I check whether it
exists in the frequency map and whether its remaining frequency is
greater than zero.

If both conditions are satisfied, I add the actual element to the answer
and decrement its frequency.

This ensures that every occurrence is used at most once and that the
number of occurrences in the answer never exceeds the frequency in
either input array.

The average time complexity is O(m + n), and the auxiliary space
complexity is O(m)."

===============================================================================
15. KEY TAKEAWAYS
===============================================================================

1. Hash Maps are useful for frequency-counting problems.

2. unordered_map<int, int> stores an element and its frequency.

3. find() checks whether a key exists.

4. end() helps identify when a key is not found.

5. Always check that the remaining frequency is greater than zero when
   matching duplicate elements.

6. Decrementing the frequency prevents reusing an occurrence.

7. The number of times an element appears in the intersection is:

       min(freq1[element], freq2[element])

8. Average O(1) hash-map operations can turn a nested-loop solution
   into an average O(m + n) solution.

9. Understand the difference between set intersection and multiset
   intersection.

10. The same frequency-counting technique can be applied to:
        - Anagram problems.
        - Duplicate detection.
        - Array intersection.
        - Character frequency problems.
        - Counting common elements.
        - Inventory matching problems.

===============================================================================
16. ORIGINAL ACCEPTED SOLUTION
===============================================================================

The following is the original solution developed during practice.

It is preserved without changing its logic.

===============================================================================
*/

#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<int> intersect(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> freqMap;
        vector<int> ans;
        int m = nums1.size();
        int n = nums2.size();

        for (int i = 0; i < m; i ++) {
            freqMap[nums1[i]] ++;
        }

        for (int j = 0; j < n; j ++) {
            if (freqMap.find(nums2[j]) != freqMap.end()
                && freqMap[nums2[j]] > 0) {

                ans.push_back(nums2[j]);
                freqMap[nums2[j]] --;
            }
        }

        return ans;
    }
};

/*
===============================================================================
                         END OF DOCUMENTATION
===============================================================================
*/