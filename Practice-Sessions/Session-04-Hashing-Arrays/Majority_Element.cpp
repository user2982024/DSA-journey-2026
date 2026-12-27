/*
================================================================================
                     LEETCODE #169 — MAJORITY ELEMENT
================================================================================

Topic:
    Arrays
    Hashing
    Frequency Counting
    Boyer-Moore Voting Algorithm

Difficulty:
    Easy

Language:
    C++

Primary Pattern:
    Boyer-Moore Voting Algorithm

Alternative Pattern:
    Frequency Counting using unordered_map

Problem Link:
    https://leetcode.com/problems/majority-element/


================================================================================
1. PROBLEM STATEMENT — UNDERSTANDING THE REQUIREMENT
================================================================================

We are given an integer array named nums.

We need to find the majority element.

A majority element is an element that appears MORE THAN n / 2 times,
where n represents the total number of elements in the array.

In mathematical terms:

    Frequency of majority element > n / 2

IMPORTANT:

The condition is strictly greater than n / 2.

It is NOT greater than or equal to n / 2.

For example:

    n = 7

    n / 2 = 3

    A majority element must appear at least 4 times.

    An element appearing exactly 3 times is NOT a majority element.


EXAMPLE 1:

Input:

    nums = [3, 2, 3]

Array size:

    n = 3

Frequencies:

    3 -> 2
    2 -> 1

Majority condition:

    2 > 3 / 2
    2 > 1

This is true.

Output:

    3


EXAMPLE 2:

Input:

    nums = [2, 2, 1, 1, 1, 2, 2]

Array size:

    n = 7

Frequencies:

    2 -> 4
    1 -> 3

Majority condition:

    4 > 7 / 2
    4 > 3

This is true.

Output:

    2


EXAMPLE 3:

Input:

    nums = [1, 1, 1, 2, 2, 2, 2]

Frequencies:

    1 -> 3
    2 -> 4

Majority element:

    2

Output:

    2


IMPORTANT LEETCODE GUARANTEE:

The problem guarantees that a majority element exists.

This guarantee is extremely important for understanding why our final
Boyer-Moore implementation can return the candidate without performing
a second verification pass.


================================================================================
2. INITIAL OBSERVATION — WHAT DOES THE PROBLEM REQUIRE?
================================================================================

Before choosing an algorithm, we need to identify what information is
necessary.

We need to know:

    How many times does each distinct number appear?

One straightforward solution is to count frequencies.

For example:

    nums = [2, 2, 1, 1, 1, 2, 2]

We could build:

    2 -> 4
    1 -> 3

Then check which frequency is greater than n / 2.

This immediately suggests:

    unordered_map<int, int>

However, there is another important observation.

The majority element appears MORE THAN HALF the time.

This means:

    The majority element occurs more times than all other elements
    combined.

For example:

    nums = [2, 2, 1, 1, 1, 2, 2]

There are:

    Four occurrences of 2.
    Three occurrences of 1.

If we pair one occurrence of 2 with one occurrence of 1, they can cancel
each other.

After cancellation, one occurrence of 2 remains.

The majority element cannot be completely eliminated by pairing it with
all the other elements because it occurs more frequently than all of them
combined.

This observation leads us to a more optimized algorithm:

    BOYER-MOORE VOTING ALGORITHM


================================================================================
3. APPROACH 1 — FREQUENCY COUNTING USING unordered_map
================================================================================

This was our original approach.

The idea is simple:

    1. Create an unordered_map.
    2. Count the frequency of every number.
    3. Traverse the map.
    4. Find the element whose frequency is greater than n / 2.
    5. Return that element.


DATA STRUCTURE:

    unordered_map<int, int> freqMap;

The map stores:

    Key   = Array element.
    Value = Frequency of that element.


STEP 1 — INITIALIZE THE MAP

    unordered_map<int, int> freqMap;

    int n = nums.size();


STEP 2 — COUNT FREQUENCIES

    for (int i = 0; i < n; i ++) {
        freqMap[nums[i]] ++;
    }

Every occurrence increments the corresponding key's frequency.


STEP 3 — SEARCH FOR THE MAJORITY ELEMENT

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {

        if (it->second > n / 2) {
            return it->first;
        }
    }

Here:

    it->first  = Array element.
    it->second = Frequency of that element.

We return the element whose frequency is greater than n / 2.


STEP 4 — FALLBACK RETURN

    return -1;

Why did we include this?

The compiler expects the function to return an integer.

If no majority element were found, this statement would be reached.

However, LeetCode guarantees that a majority element exists, so this
fallback is not reached for valid problem inputs.


TIME COMPLEXITY:

    Building the map:
        O(n) average time.

    Traversing the map:
        O(k) average time.

    Where k is the number of distinct elements.

    Total:
        O(n + k) = O(n) average time.


SPACE COMPLEXITY:

    The map stores k distinct elements.

    O(k), which is O(n) in the worst case.


WHY DID WE LOOK FOR A BETTER APPROACH?

Although the frequency-map solution is correct and efficient in time,
it requires additional memory.

We can improve the auxiliary space complexity from O(n) to O(1)
using Boyer-Moore Voting Algorithm.

This is why we moved toward the second approach.


================================================================================
4. APPROACH 2 — BOYER-MOORE VOTING ALGORITHM
================================================================================

This is the approach we finally implemented.


THE MAIN IDEA:

Imagine that every occurrence of the majority element votes for itself.

Every occurrence of a different element cancels one vote of the current
candidate.

The majority element appears more than half the time.

Therefore, even if every non-majority element cancels one occurrence of
the majority element, the majority element still cannot be completely
eliminated.

The algorithm maintains only:

    1. candidate
    2. count


VARIABLE 1 — candidate

    int candidate = 0;

This stores our current potential majority element.

IMPORTANT:

The candidate is not necessarily the actual majority element at every
moment of the traversal.

It is simply the current element whose votes are being tracked.


VARIABLE 2 — count

    int count = 0;

This stores the current candidate's vote balance.

Interpretation:

    count increases when we encounter the candidate.

    count decreases when we encounter a different element.

    count becomes zero when the current votes cancel each other completely.


THE THREE MAIN CASES:

CASE 1 — count == 0

    if (count == 0) {
        candidate = nums[i];
        count ++;
    }

What does this mean?

The previous candidate has no remaining vote balance.

Therefore, the current element becomes the new candidate.

We then give it one vote by incrementing count.


CASE 2 — Current element equals candidate

    else if (candidate == nums[i]) {
        count ++;
    }

What does this mean?

The current element supports the existing candidate.

Therefore, its vote balance increases by one.


CASE 3 — Current element is different from candidate

    else {
        count --;
    }

What does this mean?

The current element represents a different value.

It cancels one vote of the current candidate.

Therefore, we decrease count by one.


FINAL STEP:

    return candidate;

Because LeetCode guarantees that a majority element exists, the candidate
remaining after the complete traversal is the majority element.


================================================================================
5. HOW WE DEVELOPED THE BOYER-MOORE SOLUTION
================================================================================

Let's understand the reasoning behind the algorithm.

Suppose:

    nums = [2, 2, 1, 1, 1, 2, 2]

We know:

    2 appears four times.
    1 appears three times.

There are seven elements.

The majority element is 2 because:

    4 > 7 / 2

Now imagine cancelling different elements against one another.

    2 cancels with 1.
    2 cancels with 1.
    2 cancels with 1.

After these three cancellations:

    One occurrence of 2 remains.

This is the fundamental idea of Boyer-Moore Voting.

The majority element has more occurrences than all other elements combined.

Therefore, after cancellation, it must remain as the final candidate.


IMPORTANT UNDERSTANDING:

The algorithm does NOT actually store all the cancelled elements.

It only maintains a candidate and a count.

The count represents the balance of votes after cancellation.

This allows us to solve the problem without a frequency map.


================================================================================
6. THE MISTAKE WE FACED DURING IMPLEMENTATION
================================================================================

This was an important learning moment during our session.

While implementing the Boyer-Moore Voting Algorithm, we encountered
a logical mistake involving the count variable.


THE PROBLEM:

When count becomes zero, we select a new candidate.

The correct implementation is:

    if (count == 0) {
        candidate = nums[i];
        count ++;
    }


WHAT WENT WRONG?

Initially, we made a mistake by incrementing count when selecting the
candidate and then also incrementing it again through another condition.

Conceptually, this could give the newly selected candidate two votes
instead of one.

That breaks the voting balance.


WHY IS THAT WRONG?

When count is zero, there are no remaining votes.

The current element is the first vote for the new candidate.

Therefore:

    count must become exactly 1.

Not 2.


THE CORRECT LOGIC:

    if (count == 0) {
        candidate = nums[i];
        count ++;
    }

    else if (candidate == nums[i]) {
        count ++;
    }

    else {
        count --;
    }


IMPORTANT LESSON:

The three cases must be mutually exclusive.

When count is zero:

    Select a new candidate and assign exactly one vote.

When count is not zero:

    Either increase the vote balance or decrease it.

This is why we use:

    if
    else if
    else

rather than three independent if statements.


================================================================================
7. COMPLETE DRY RUN — EXAMPLE 1
================================================================================

INPUT:

    nums = [2, 2, 1, 1, 1, 2, 2]

Initially:

    candidate = 0
    count = 0


ITERATION 1:

    i = 0
    nums[i] = 2

Current count:

    count = 0

CASE:

    count == 0

Therefore:

    candidate = 2
    count = 1

State:

    candidate = 2
    count = 1


ITERATION 2:

    i = 1
    nums[i] = 2

Current candidate:

    candidate = 2

Current element:

    nums[i] = 2

They are equal.

Execute:

    count ++

State:

    candidate = 2
    count = 2


ITERATION 3:

    i = 2
    nums[i] = 1

Current candidate:

    candidate = 2

Current element:

    nums[i] = 1

They are different.

Execute:

    count --

State:

    candidate = 2
    count = 1


ITERATION 4:

    i = 3
    nums[i] = 1

Current candidate:

    candidate = 2

Current element:

    nums[i] = 1

They are different.

Execute:

    count --

State:

    candidate = 2
    count = 0


ITERATION 5:

    i = 4
    nums[i] = 1

Current count:

    count = 0

We have no remaining vote balance.

Therefore, select a new candidate:

    candidate = 1
    count = 1

State:

    candidate = 1
    count = 1


ITERATION 6:

    i = 5
    nums[i] = 2

Current candidate:

    candidate = 1

Current element:

    nums[i] = 2

They are different.

Execute:

    count --

State:

    candidate = 1
    count = 0


ITERATION 7:

    i = 6
    nums[i] = 2

Current count:

    count = 0

Select a new candidate:

    candidate = 2
    count = 1

Final state:

    candidate = 2
    count = 1


FINAL OUTPUT:

    return candidate;

    2


IMPORTANT OBSERVATION:

Notice that the candidate changed several times.

It was not always the majority element.

However, after processing the complete array, the final candidate
is the majority element.


================================================================================
8. DRY RUN TABLE — QUICK VISUALIZATION
================================================================================

Input:

    nums = [2, 2, 1, 1, 1, 2, 2]


    +-----------+-----------+--------------------+------------------+
    | Iteration | nums[i]   | Operation          | Candidate, Count|
    +-----------+-----------+--------------------+------------------+
    | 1         | 2         | Select candidate   | 2, 1             |
    | 2         | 2         | Increment count    | 2, 2             |
    | 3         | 1         | Decrement count    | 2, 1             |
    | 4         | 1         | Decrement count    | 2, 0             |
    | 5         | 1         | Select candidate   | 1, 1             |
    | 6         | 2         | Decrement count    | 1, 0             |
    | 7         | 2         | Select candidate   | 2, 1             |
    +-----------+-----------+--------------------+------------------+


Final candidate:

    2


================================================================================
9. WHY DOES BOYER-MOORE ACTUALLY WORK?
================================================================================

This is the most important theoretical part of the problem.

Let's understand the mathematical reasoning.


MAJORITY ELEMENT PROPERTY:

Let:

    n = Total number of elements.

    m = Frequency of the majority element.

By definition:

    m > n / 2

This means:

    m > n - m

Because:

    n - m = Number of all non-majority elements combined.


Therefore:

    Frequency of majority element
        >
    Frequency of all other elements combined.


CANCELLATION IDEA:

Imagine pairing one majority-element occurrence with one non-majority
occurrence.

Each pair cancels one occurrence of each value.

Can all majority-element occurrences be cancelled?

No.

Why?

Because the majority element appears more frequently than all other
elements combined.

Therefore, at least one occurrence of the majority element must remain
after all possible pair cancellations.


HOW DOES THE ALGORITHM REPRESENT THIS?

It uses:

    candidate
    count

The candidate represents the value whose remaining votes are being tracked.

The count represents the difference between its supporting votes and
the opposing votes in the current uncancelled group.


IMPORTANT GUARANTEE:

The algorithm's cancellation process leaves the majority element as
the final candidate when a majority element is guaranteed to exist.

Therefore, the final candidate is correct.


================================================================================
10. WHY DO WE NOT NEED A SECOND VERIFICATION LOOP?
================================================================================

This is an important distinction between two versions of the problem.


VERSION A — MAJORITY ELEMENT IS GUARANTEED

This is the actual LeetCode #169 problem.

The problem guarantees that an element appears more than n / 2 times.

Therefore, after running Boyer-Moore:

    return candidate;

is sufficient.


VERSION B — MAJORITY ELEMENT IS NOT GUARANTEED

Suppose the problem did not guarantee that a majority element exists.

Then Boyer-Moore would still produce a candidate.

However, that candidate might not actually be a majority element.

Example:

    nums = [1, 2, 3]

There is no majority element.

Boyer-Moore may finish with a candidate, but we cannot assume it is valid.

In that situation, we need a second traversal to verify the candidate.


VERIFICATION:

    int frequency = 0;

    for (int num : nums) {
        if (num == candidate) {
            frequency ++;
        }
    }

    if (frequency > nums.size() / 2) {
        return candidate;
    }

    return -1;


WHY DOES OUR SOLUTION SKIP THIS?

Because LeetCode #169 guarantees the existence of a majority element.

We should always pay attention to problem constraints and guarantees.

They can eliminate unnecessary work.


================================================================================
11. TIME COMPLEXITY ANALYSIS — DETAILED
================================================================================

Our final solution contains one loop.


CODE:

    for (int i = 0; i < n; i ++) {

        if (count == 0) {
            candidate = nums[i];
            count ++;
        }

        else if (candidate == nums[i]) {
            count ++;
        }

        else {
            count --;
        }
    }


NUMBER OF ITERATIONS:

The loop processes every element exactly once.

If the array contains n elements:

    The loop executes n times.


WORK PER ITERATION:

Each iteration performs only a constant number of operations:

    - Compare count with zero.
    - Possibly assign candidate.
    - Compare candidate with nums[i].
    - Increment or decrement count.

All these operations take O(1) time.


TOTAL TIME:

    n * O(1)

Therefore:

    O(n)


FINAL TIME COMPLEXITY:

    O(n)


IMPORTANT COMPARISON:

Frequency-map approach:

    Average time: O(n)

Boyer-Moore approach:

    Time: O(n)


Both approaches have linear time complexity.

However, Boyer-Moore improves the auxiliary space complexity.


================================================================================
12. SPACE COMPLEXITY ANALYSIS — DETAILED
================================================================================

Our final implementation uses only two additional variables:

    int candidate = 0;
    int count = 0;


It does not create:

    - An unordered_map.
    - An unordered_set.
    - An additional vector.
    - Another array.
    - Any data structure proportional to the input size.


The number of additional variables remains constant regardless of
whether the input contains:

    10 elements.
    1,000 elements.
    1,000,000 elements.


Therefore:

    Auxiliary space = O(1)


FINAL SPACE COMPLEXITY:

    O(1)


COMPARISON:

    Frequency-map approach:

        Time:  O(n) average
        Space: O(k), up to O(n)

    Boyer-Moore approach:

        Time:  O(n)
        Space: O(1)


This is why Boyer-Moore is the more space-efficient solution.


================================================================================
13. EDGE CASE ANALYSIS
================================================================================

EDGE CASE 1 — ONLY ONE ELEMENT

Input:

    nums = [5]

Execution:

    count == 0

    candidate = 5
    count = 1

Return:

    5

Correct.


EDGE CASE 2 — ALL ELEMENTS ARE IDENTICAL

Input:

    nums = [7, 7, 7, 7, 7]

Execution:

    First element selects candidate 7.

    Every remaining element equals the candidate.

    Count keeps increasing.

Final:

    candidate = 7
    count = 5

Return:

    7

Correct.


EDGE CASE 3 — MAJORITY ELEMENT AT THE BEGINNING

Input:

    nums = [4, 4, 4, 2, 3, 4, 4]

The majority element is 4.

The algorithm correctly returns 4.


EDGE CASE 4 — MAJORITY ELEMENT AT THE END

Input:

    nums = [2, 3, 2, 3, 3, 3, 3]

The majority element is 3.

The algorithm can change its candidate during traversal.

It eventually returns 3.


EDGE CASE 5 — NEGATIVE NUMBERS

Input:

    nums = [-1, -1, -1, 2, 3]

The majority element is -1.

Boyer-Moore works with negative numbers because it only performs
equality comparisons.

No special handling is required.


EDGE CASE 6 — LARGE ARRAY

The algorithm processes each element once.

It does not require memory proportional to the array size.

Therefore, it is suitable for large arrays.


================================================================================
14. COMMON MISTAKES TO AVOID
================================================================================

MISTAKE 1 — INCREMENTING COUNT TWICE WHEN SELECTING A CANDIDATE

Incorrect logic:

    if (count == 0) {
        candidate = nums[i];
        count ++;
    }

    if (candidate == nums[i]) {
        count ++;
    }

Why is this dangerous?

The second independent if can execute immediately after selecting
the candidate.

The new candidate could receive two votes instead of one.

Correct:

    if (count == 0) {
        candidate = nums[i];
        count ++;
    }

    else if (candidate == nums[i]) {
        count ++;
    }

    else {
        count --;
    }


MISTAKE 2 — USING >= INSTEAD OF > IN THE MAJORITY DEFINITION

A majority element must appear MORE THAN n / 2 times.

The condition is:

    frequency > n / 2

Not:

    frequency >= n / 2


MISTAKE 3 — ASSUMING CANDIDATE IS ALWAYS CORRECT DURING THE LOOP

The candidate is only a potential majority element during traversal.

It may change multiple times.

Only after the complete traversal, together with the problem's majority
guarantee, can we return it as the answer.


MISTAKE 4 — FORGETTING THE PROBLEM GUARANTEE

Boyer-Moore identifies a candidate.

If the problem does not guarantee that a majority exists, the candidate
must be verified with another traversal.

For LeetCode #169, the guarantee allows us to skip verification.


MISTAKE 5 — CONFUSING COUNT WITH ACTUAL FREQUENCY

The count variable does not necessarily represent the total number of
times the candidate occurs in the original array.

It represents the remaining voting balance after cancellation.

For example, a candidate may occur five times in the array, but its final
count may be much smaller than five.


================================================================================
15. WHY IS THIS BETTER THAN FREQUENCY COUNTING?
================================================================================

Let's compare both approaches directly.


APPROACH 1 — unordered_map

    Store every distinct number and its frequency.

    Time complexity:
        O(n) average

    Space complexity:
        O(k)


APPROACH 2 — Boyer-Moore Voting Algorithm

    Maintain only candidate and count.

    Time complexity:
        O(n)

    Space complexity:
        O(1)


WHAT DID WE OPTIMIZE?

We did not improve the asymptotic time complexity.

Both approaches are linear in time.

We improved the auxiliary space complexity.

From:

    O(n) worst-case auxiliary space

To:

    O(1) auxiliary space


This is an important example of algorithm optimization:

    Sometimes we can keep the same time complexity while significantly
    reducing memory usage.


================================================================================
16. INTERVIEW EXPLANATION — HOW TO PRESENT THIS SOLUTION
================================================================================

If an interviewer asks:

"How would you find the majority element in an array?"

A strong explanation would be:


"Initially, I could solve this problem using an unordered_map by counting
the frequency of every element and finding the one whose frequency is
greater than n / 2.

However, that approach requires O(n) auxiliary space in the worst case.

We can optimize the space complexity using the Boyer-Moore Voting Algorithm.

The main observation is that the majority element appears more than half
the time, which means it appears more frequently than all other elements
combined.

We can conceptually cancel one occurrence of the majority element with
one occurrence of a different element.

Even after all possible cancellations, the majority element must remain.

To implement this, I maintain two variables:

    candidate
    count

When count becomes zero, I select the current element as the new candidate
and set count to one.

If the current element equals the candidate, I increment count.

Otherwise, I decrement count.

After processing the complete array, the remaining candidate is the
majority element because the problem guarantees that one exists.

The time complexity is O(n), and the auxiliary space complexity is O(1)."


================================================================================
17. FINAL LEARNING TAKEAWAYS
================================================================================

1. Frequency counting is a fundamental hashing technique.

2. unordered_map can be used to count occurrences efficiently.

3. Boyer-Moore Voting Algorithm solves the majority-element problem
   using constant auxiliary space.

4. The algorithm maintains only two variables:

       candidate
       count

5. When count becomes zero, the current element becomes the new candidate.

6. Equal elements increase the vote balance.

7. Different elements decrease the vote balance.

8. The majority element cannot be completely cancelled because it occurs
   more than all other elements combined.

9. The final candidate is guaranteed to be correct when a majority element
   is guaranteed to exist.

10. If no majority is guaranteed, we must verify the candidate.

11. The final algorithm runs in O(n) time and O(1) auxiliary space.

MOST IMPORTANT PATTERN:

    Boyer-Moore Voting Algorithm

    count == 0:
        Choose a new candidate.

    current element == candidate:
        count++.

    current element != candidate:
        count--.


================================================================================
18. PERSONAL PRACTICE RECORD
================================================================================

Problem:
    LeetCode #169 — Majority Element

Topic:
    Arrays, Hashing, Frequency Counting, Boyer-Moore Voting

Difficulty:
    Easy

Approaches Learned:

    1. Frequency counting using unordered_map.
    2. Boyer-Moore Voting Algorithm.

Final Approach:
    Boyer-Moore Voting Algorithm.

Implementation:
    Independently implemented by the learner.

Important Debugging Lesson:

    Avoid incrementing count twice when selecting a new candidate.

    The new candidate must receive exactly one vote.

Result:
    Accepted on LeetCode.

Key Achievement:

    Successfully moved from a frequency-map solution to an optimized
    constant-space algorithm.

================================================================================
19. ORIGINAL ACCEPTED SOLUTION — PRESERVED
================================================================================

The following is the original code submitted by the learner.

The original frequency-map approach is preserved as commented-out code,
and the final Boyer-Moore implementation is preserved exactly.

================================================================================
*/

#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        // unordered_map<int, int> freqMap;
        // int n = nums.size();

        // for (int i = 0; i < n; i ++) {
        //     freqMap[nums[i]] ++;
        // }

        // for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {
        //     if (it->second > n / 2) {
        //         return it->first;
        //     }
        // }

        // return -1;

        int n = nums.size();
        int candidate = 0;
        int count = 0;

        for (int i = 0; i < n; i ++) {
            if (count == 0) {
                candidate = nums[i];
                count ++;
            }

            else if (candidate == nums[i]) {
                count ++;
            }

            else {
                count --;
            }
        }

        return candidate;
    }
};

/*
================================================================================
                      END OF LEETCODE #169 DOCUMENTATION
================================================================================
*/