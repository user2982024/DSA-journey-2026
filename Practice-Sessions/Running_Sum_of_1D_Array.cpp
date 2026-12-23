/*
============================================================
             LEETCODE 1480 - RUNNING SUM OF 1D ARRAY
============================================================

Topic: Arrays
Technique: Prefix Sum / Cumulative Sum
Difficulty: Easy
Language: C++

------------------------------------------------------------
1. PROBLEM STATEMENT
------------------------------------------------------------

Given an integer array nums, define the running sum of an
array as:

runningSum[i] = nums[0] + nums[1] + ... + nums[i]

Return the running sum of nums.

Example 1:
Input:  nums = [1, 2, 3, 4]
Output: [1, 3, 6, 10]

Example 2:
Input:  nums = [1, 1, 1, 1, 1]
Output: [1, 2, 3, 4, 5]

Example 3:
Input:  nums = [3, 1, 2, 10, 1]
Output: [3, 4, 6, 16, 17]


------------------------------------------------------------
2. UNDERSTANDING THE PROBLEM
------------------------------------------------------------

We need to calculate the cumulative sum of elements from
the beginning of the array up to the current index.

For every index i:

runningSum[i] = nums[0] + nums[1] + ... + nums[i]

Instead of calculating the sum from the beginning every
time, we can maintain the previously calculated sum and
add the current element to it.

This avoids unnecessary repeated calculations.


------------------------------------------------------------
3. APPROACH: PREFIX SUM / CUMULATIVE SUM
------------------------------------------------------------

We use three variables:

1. ans:
   An empty vector used to store the calculated running sums.

2. n:
   Stores the size of the input array.

3. currentSum:
   Maintains the cumulative sum.
   Initially, currentSum = 0.

ALGORITHM:

Step 1:
Create an empty vector named ans.

Step 2:
Calculate the size of nums and store it in n.

Step 3:
Initialize currentSum = 0.

Step 4:
Traverse the input array using a for loop.

Step 5:
At every iteration:

    currentSum += nums[i];

    Add the updated currentSum to ans using push_back().

Step 6:
After completing the traversal, return ans.


------------------------------------------------------------
4. DRY RUN
------------------------------------------------------------

Input:

nums = [1, 2, 3, 4]

Initial values:

ans = []
n = 4
currentSum = 0


ITERATION 1:

i = 0
nums[i] = 1

currentSum = 0 + 1 = 1

ans.push_back(1)

ans = [1]


ITERATION 2:

i = 1
nums[i] = 2

currentSum = 1 + 2 = 3

ans.push_back(3)

ans = [1, 3]


ITERATION 3:

i = 2
nums[i] = 3

currentSum = 3 + 3 = 6

ans.push_back(6)

ans = [1, 3, 6]


ITERATION 4:

i = 3
nums[i] = 4

currentSum = 6 + 4 = 10

ans.push_back(10)

ans = [1, 3, 6, 10]


FINAL OUTPUT:

[1, 3, 6, 10]


DRY RUN TABLE:

------------------------------------------------------------
| i | nums[i] | currentSum | ans                    |
------------------------------------------------------------
| 0 |    1    |     1      | [1]                    |
| 1 |    2    |     3      | [1, 3]                 |
| 2 |    3    |     6      | [1, 3, 6]              |
| 3 |    4    |    10      | [1, 3, 6, 10]          |
------------------------------------------------------------


------------------------------------------------------------
5. LINE-BY-LINE CODE EXPLANATION
------------------------------------------------------------

1. vector<int> ans;

   Creates an empty integer vector to store the running sums.

2. int n = nums.size();

   Stores the total number of elements in the input array.

3. int currentSum = 0;

   Initializes the cumulative sum to zero.

4. for (int i = 0; i < n; i++)

   Traverses the complete input array from index 0 to n - 1.

5. currentSum += nums[i];

   Adds the current element to the previously calculated
   cumulative sum.

   Equivalent to:

   currentSum = currentSum + nums[i];

6. ans.push_back(currentSum);

   Inserts the updated cumulative sum at the end of ans.

7. return ans;

   Returns the completed running-sum vector.


------------------------------------------------------------
6. EDGE CASES
------------------------------------------------------------

CASE 1: SINGLE ELEMENT

Input:  [5]
Output: [5]

Explanation:
The running sum of a single element is the element itself.

Our solution handles this automatically.


CASE 2: ALL ELEMENTS ARE ZERO

Input:  [0, 0, 0, 0]
Output: [0, 0, 0, 0]

Explanation:
Adding zero repeatedly keeps currentSum equal to zero.


CASE 3: NEGATIVE ELEMENTS

Input:  [2, -1, 3, -4]
Output: [2, 1, 4, 0]

Explanation:

2
2 + (-1) = 1
1 + 3 = 4
4 + (-4) = 0

Our algorithm also handles negative numbers.


CASE 4: REPEATED ELEMENTS

Input:  [3, 3, 3]
Output: [3, 6, 9]

Explanation:
The cumulative sum is updated normally.


CASE 5: EMPTY ARRAY

Input:  []
Output: []

Explanation:
The loop does not execute, and an empty vector is returned.

Note:
LeetCode's constraints specify at least one element, but
our implementation safely handles an empty array too.


------------------------------------------------------------
7. TIME AND SPACE COMPLEXITY ANALYSIS
------------------------------------------------------------

Let n represent the number of elements in nums.


TIME COMPLEXITY: O(n)

We traverse the input array exactly once.

For every element, we perform:

1. One addition operation.
2. One push_back() operation.

Vector push_back() has amortized O(1) time complexity.

Therefore:

O(n)


SPACE COMPLEXITY:

Output vector:
O(n)

Auxiliary working space excluding the output vector:
O(1)

Reason:

We create an additional vector containing n elements.
Apart from that vector, we only use a constant number
of variables.

Therefore:

Total additional storage, including output = O(n).

Auxiliary working space, excluding output = O(1).


------------------------------------------------------------
8. WHY IS THIS APPROACH EFFICIENT?
------------------------------------------------------------

A less efficient approach would calculate the sum of all
elements from index 0 to i separately for every position.

Example of the less efficient approach:

    for (int i = 0; i < n; i++) {

        int sum = 0;

        for (int j = 0; j <= i; j++) {
            sum += nums[j];
        }

        ans.push_back(sum);
    }

Problem:

This approach repeatedly calculates sums that have
already been calculated.

Its time complexity is O(n^2).

OUR APPROACH:

We maintain currentSum and reuse the previously calculated
sum at every iteration.

This reduces the time complexity to O(n).


COMPARISON:

Nested loops:
Time Complexity = O(n^2)
Output Space = O(n)

Cumulative Sum:
Time Complexity = O(n)
Output Space = O(n)


------------------------------------------------------------
9. IMPORTANT DSA CONCEPT: PREFIX SUM
------------------------------------------------------------

Prefix Sum is a technique in which we maintain the
cumulative sum of elements from the beginning of an array
up to a particular index.

General formula:

prefix[i] = prefix[i - 1] + nums[i]

For the first index:

prefix[0] = nums[0]

Prefix Sum is useful in:

1. Range Sum Queries.
2. Subarray Sum Problems.
3. Finding Cumulative Totals.
4. Array Optimization Problems.
5. Problems involving repeated sum calculations.

IMPORTANT OBSERVATION:

Instead of calculating the same sum repeatedly, reuse
the result from the previous calculation.

This is the key optimization in this problem.


------------------------------------------------------------
10. INTERVIEW EXPLANATION
------------------------------------------------------------

"I will solve this problem using the Prefix Sum or
Cumulative Sum technique.

First, I will create an empty vector to store the running
sums and initialize a variable called currentSum to zero.

Then I will traverse the input array once.

At every index, I will add the current element to
currentSum and insert the updated sum into the answer
vector.

This way, I don't need to calculate the sum of previous
elements repeatedly. I simply reuse the sum calculated
in the previous iteration.

Finally, I will return the answer vector.

The time complexity is O(n), because I traverse the array
once.

The auxiliary space complexity, excluding the output
vector, is O(1). The output vector requires O(n) space."


------------------------------------------------------------
11. FINAL TAKEAWAYS
------------------------------------------------------------

Problem: LeetCode 1480 - Running Sum of 1D Array

Topic: Arrays

Technique: Prefix Sum / Cumulative Sum

Traversal: Single loop

Additional Data Structure: Vector

Time Complexity: O(n)

Auxiliary Working Space: O(1)

Output Storage: O(n)

In-place Modification: Not required.

Solution Status: Accepted.

MOST IMPORTANT LESSON:

Maintain the previously calculated sum instead of
recalculating it at every index.

This is a fundamental array technique that will help
with more advanced DSA problems.

============================================================
                  FINAL C++ SOLUTION
============================================================
*/

#include <vector>
using namespace std;

class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {

        vector<int> ans;

        int n = nums.size();

        int currentSum = 0;

        for (int i = 0; i < n; i++) {

            currentSum += nums[i];

            ans.push_back(currentSum);

        }

        return ans;
    }
};

/*
============================================================
                    END OF SOLUTION
============================================================
*/