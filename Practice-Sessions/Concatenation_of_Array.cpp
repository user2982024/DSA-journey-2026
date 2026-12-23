/*
============================================================
              LEETCODE 1929 - CONCATENATION OF ARRAY
============================================================

Topic: Arrays
Technique: Array Traversal / Vector Operations
Difficulty: Easy
Language: C++


------------------------------------------------------------
1. PROBLEM STATEMENT
------------------------------------------------------------

Given an integer array nums of length n, create an array
ans of length 2n where:

    ans[i] = nums[i]

    ans[i + n] = nums[i]

for 0 <= i < n.

In simple words, concatenate the array with itself and
return the resulting array.


EXAMPLE 1:

Input:
nums = [1, 2, 1]

Output:
[1, 2, 1, 1, 2, 1]

Explanation:
The original array is [1, 2, 1].

Concatenating it with itself gives:

[1, 2, 1] + [1, 2, 1]

Result:

[1, 2, 1, 1, 2, 1]


EXAMPLE 2:

Input:
nums = [1, 3, 2, 1]

Output:
[1, 3, 2, 1, 1, 3, 2, 1]

Explanation:
The original array is repeated twice.


------------------------------------------------------------
2. UNDERSTANDING THE PROBLEM
------------------------------------------------------------

We are required to concatenate an array with itself.

If the original array contains n elements, the resulting
array must contain 2n elements.

For example:

Original array:

[1, 2, 3, 4]

Required result:

[1, 2, 3, 4, 1, 2, 3, 4]

IMPORTANT OBSERVATION:

We do not need to create a separate vector.

We can directly use the original vector and append its
original elements to its end using push_back().

This allows us to solve the problem without creating
another vector.


------------------------------------------------------------
3. APPROACH: IN-PLACE VECTOR EXTENSION
------------------------------------------------------------

We use two variables:

1. n:
   Stores the original size of the input vector.

2. i:
   Used to traverse the original elements of the vector.

ALGORITHM:

Step 1:
Calculate the original size of nums and store it in n.

Step 2:
Start a for loop from i = 0.

Step 3:
Continue the loop while i < n.

Step 4:
At every iteration, append nums[i] to the end of nums
using push_back().

Step 5:
After the loop finishes, the original array will have
been appended to itself.

Step 6:
Return nums.


IMPORTANT:

We must store the original size of nums before starting
the loop.

We should use:

    i < n

NOT:

    i < nums.size()

WHY?

Because push_back() increases the size of the vector.

If we use nums.size() as the loop boundary, the boundary
will keep increasing as elements are appended.

But n stores the original size and remains unchanged.

Therefore, the loop executes exactly n times.


------------------------------------------------------------
4. DRY RUN
------------------------------------------------------------

Input:

nums = [1, 2, 3, 4]

INITIAL VALUES:

n = 4

nums = [1, 2, 3, 4]


ITERATION 1:

i = 0

nums[i] = 1

Operation:

nums.push_back(nums[i]);

The value 1 is appended to the end.

nums = [1, 2, 3, 4, 1]


ITERATION 2:

i = 1

nums[i] = 2

Append 2.

nums = [1, 2, 3, 4, 1, 2]


ITERATION 3:

i = 2

nums[i] = 3

Append 3.

nums = [1, 2, 3, 4, 1, 2, 3]


ITERATION 4:

i = 3

nums[i] = 4

Append 4.

nums = [1, 2, 3, 4, 1, 2, 3, 4]


LOOP TERMINATION:

After the fourth iteration:

i = 4

Condition:

i < n

4 < 4 = FALSE

The loop terminates.


FINAL OUTPUT:

[1, 2, 3, 4, 1, 2, 3, 4]


------------------------------------------------------------
5. DRY RUN TABLE
------------------------------------------------------------

------------------------------------------------------------
| Iteration | i | nums[i] | Vector After push_back()       |
------------------------------------------------------------
|     1     | 0 |    1    | [1, 2, 3, 4, 1]               |
|     2     | 1 |    2    | [1, 2, 3, 4, 1, 2]            |
|     3     | 2 |    3    | [1, 2, 3, 4, 1, 2, 3]         |
|     4     | 3 |    4    | [1, 2, 3, 4, 1, 2, 3, 4]      |
------------------------------------------------------------


------------------------------------------------------------
6. UNDERSTANDING THE ORIGINAL SIZE VARIABLE
------------------------------------------------------------

Consider:

    int n = nums.size();

Initially:

    nums = [1, 2, 3, 4]
    n = 4

During the loop, we append elements to nums.

After the first iteration:

    nums.size() = 5
    n = 4

After the second iteration:

    nums.size() = 6
    n = 4

After the third iteration:

    nums.size() = 7
    n = 4

After the fourth iteration:

    nums.size() = 8
    n = 4

IMPORTANT OBSERVATION:

The vector size increases, but n does not change.

This is why the loop executes exactly four times.

We are using the original size to ensure that we append
only the original elements, not the newly appended ones.


------------------------------------------------------------
7. WHY DOES THIS APPROACH WORK?
------------------------------------------------------------

The loop traverses only the first n positions.

These positions contain the original elements of nums.

At each iteration, we append the element at the current
index to the end of the vector.

Because we never change the values of the original
elements, they remain available throughout the loop.

After n iterations:

- The original n elements remain at the beginning.
- Another n elements are appended at the end.
- The resulting vector contains 2n elements.

Therefore, the final vector is the original array
concatenated with itself.


------------------------------------------------------------
8. EDGE CASES
------------------------------------------------------------

CASE 1: SINGLE ELEMENT

Input:

[5]

Output:

[5, 5]

Explanation:

The single element is appended to the end.


CASE 2: TWO ELEMENTS

Input:

[1, 2]

Output:

[1, 2, 1, 2]


CASE 3: ALL ELEMENTS ARE ZERO

Input:

[0, 0, 0]

Output:

[0, 0, 0, 0, 0, 0]

The algorithm works normally with zero values.


CASE 4: NEGATIVE ELEMENTS

Input:

[-1, -2, -3]

Output:

[-1, -2, -3, -1, -2, -3]

Negative values are also appended correctly.


CASE 5: REPEATED ELEMENTS

Input:

[2, 2, 2]

Output:

[2, 2, 2, 2, 2, 2]

Repeated elements do not create any problem.


CASE 6: EMPTY VECTOR

Input:

[]

Output:

[]

Explanation:

n = 0.

The loop condition i < n is false immediately.

The original empty vector is returned.

Note:
LeetCode's constraints specify at least one element,
but this implementation also handles an empty vector.


------------------------------------------------------------
9. TIME AND SPACE COMPLEXITY ANALYSIS
------------------------------------------------------------

Let n represent the original number of elements.


TIME COMPLEXITY: O(n)

The loop executes exactly n times.

At each iteration, we perform one push_back() operation.

Vector push_back() has amortized O(1) time complexity.

Therefore:

    Total Time Complexity = O(n)


SPACE COMPLEXITY:

The vector grows from n elements to 2n elements.

Therefore, the resulting vector contains n additional
elements.

Additional storage for the appended elements:

    O(n)

Auxiliary working space excluding the appended output
storage:

    O(1)

IMPORTANT DISTINCTION:

Although we modify the original vector directly and do
not create another vector, the vector still needs memory
to store the additional n elements.

Therefore, the algorithm uses O(n) additional storage
for the expanded result.

The algorithm is in-place with respect to the vector
object, but it is not O(1) in total additional storage.


------------------------------------------------------------
10. WHY MUST WE STORE THE ORIGINAL SIZE?
------------------------------------------------------------

Consider this incorrect approach:

    for (int i = 0; i < nums.size(); i++) {
        nums.push_back(nums[i]);
    }

Initially:

    nums = [1, 2, 3]

    nums.size() = 3

After the first iteration:

    nums = [1, 2, 3, 1]

    nums.size() = 4

The loop boundary has increased.

After the next iteration:

    nums = [1, 2, 3, 1, 2]

    nums.size() = 5

The loop keeps extending the vector while the condition
continues to use its changing size.

This can cause the loop to continue indefinitely,
subject to memory and indexing limitations.

CORRECT APPROACH:

    int n = nums.size();

    for (int i = 0; i < n; i++) {
        nums.push_back(nums[i]);
    }

Here n remains equal to the original size.

Therefore, exactly the original elements are appended.


------------------------------------------------------------
11. INTERVIEW EXPLANATION
------------------------------------------------------------

"I will solve this problem by extending the original
vector using the push_back() operation.

First, I will store the original size of the vector in
a variable named n.

Then I will traverse the original elements using a for
loop that runs from index zero to n - 1.

At each iteration, I will append the current element
to the end of the vector using push_back().

I will use the original size n as the loop boundary
because the size of the vector increases every time
we append an element.

After exactly n iterations, the original elements will
have been appended to the end of the vector.

Finally, I will return the modified vector.

The time complexity is O(n), because we perform n
append operations.

The additional storage required for the expanded result
is O(n), while the auxiliary working space excluding
that result storage is O(1)."


------------------------------------------------------------
12. IMPORTANT DSA CONCEPTS LEARNED
------------------------------------------------------------

1. VECTOR SIZE:

   vector.size() returns the current number of elements
   present in the vector.

2. PUSH_BACK():

   push_back() inserts a new element at the end of
   a vector.

3. ORIGINAL SIZE:

   Storing the original size is important when modifying
   a vector while traversing its original elements.

4. AMORTIZED TIME COMPLEXITY:

   push_back() normally takes O(1) amortized time.

   Occasionally, vector capacity may need to grow,
   requiring a reallocation.

5. IN-PLACE MODIFICATION:

   We modify the original vector instead of creating
   another vector for the result.

6. LOOP BOUNDARIES:

   Always consider whether a loop boundary changes
   when the underlying data structure is modified.


------------------------------------------------------------
13. FINAL TAKEAWAYS
------------------------------------------------------------

Problem:
LeetCode 1929 - Concatenation of Array

Topic:
Arrays

Technique:
Array Traversal / Vector Extension

Data Structure:
Vector

Loop:
Single for loop

Time Complexity:
O(n)

Additional Storage for Expanded Result:
O(n)

Auxiliary Working Space:
O(1)

Final Vector Size:
2n

In-place Vector Modification:
Yes

Solution Status:
Accepted


MOST IMPORTANT LESSON:

When modifying a vector while traversing it, store its
original size if you only intend to process the original
elements.

The variable n remains unchanged even when the vector
size increases.

============================================================
                    FINAL C++ SOLUTION
============================================================
*/

#include <vector>
using namespace std;

class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {

        int n = nums.size();

        for (int i = 0; i < n; i++) {

            nums.push_back(nums[i]);

        }

        return nums;
    }
};

/*
============================================================
                    END OF SOLUTION
============================================================
*/