
/*
===============================================================================
          LEETCODE 1658 - MINIMUM OPERATIONS TO REDUCE X TO ZERO
===============================================================================

PROBLEM:
--------
You are given an integer array nums and an integer x.

In one operation, you can remove either the leftmost or the rightmost
element from the array and subtract its value from x.

You must perform the minimum number of operations such that x becomes
exactly zero.

If it is impossible, return -1.


EXAMPLE 1:
----------

Input:

nums = [1,1,4,2,3]
x = 5

Output:

2

Explanation:

Remove the rightmost element 3:

x = 5 - 3 = 2

Remove the rightmost element 2:

x = 2 - 2 = 0

Total operations = 2.


EXAMPLE 2:
----------

Input:

nums = [5,6,7,8,9]
x = 4

Output:

-1

Explanation:

It is impossible to remove elements from the two ends whose sum
is exactly 4.


EXAMPLE 3:
----------

Input:

nums = [3,2,20,1,1,3]
x = 10

Output:

5

Explanation:

We can remove the elements from the ends whose total sum is 10
using five operations.


===============================================================================
1. UNDERSTANDING THE PROBLEM
===============================================================================

At first glance, the problem appears to require removing elements
from the left and right sides of an array.

We need to find the minimum number of removals.

A straightforward way to think about it would be:

1. Remove elements from the left.
2. Remove elements from the right.
3. Try different combinations.
4. Find the combination that makes x equal to zero.
5. Minimize the number of removed elements.

However, this would lead to unnecessary complexity.

Instead, we need to think about the problem differently.

THE IMPORTANT OBSERVATION:
--------------------------

If we remove elements from the left and right sides, whatever remains
in the middle must be a contiguous subarray.

For example:

nums = [1,1,4,2,3]

Suppose we remove:

1 from the left
3 from the right

The remaining array is:

[1,4,2]

This remaining section is a contiguous subarray.

Therefore, instead of directly finding which elements to remove,
we can find which elements we should KEEP.


===============================================================================
2. THE MOST IMPORTANT MATHEMATICAL TRANSFORMATION
===============================================================================

This was the central breakthrough in our problem-solving journey.

Let:

totalSum = sum of all elements in nums

We know that:

Total sum = Removed elements + Remaining elements

The problem asks us to remove elements whose sum is exactly x.

Therefore:

Removed elements = x

So:

Remaining elements = totalSum - x

We define:

target = totalSum - x


IMPORTANT TRANSFORMATION:
--------------------------

Original problem:

Find the minimum number of elements to remove from both ends
such that their sum equals x.

Transformed problem:

Find the LONGEST CONTIGUOUS SUBARRAY whose sum equals:

totalSum - x

Why the longest subarray?

Because:

Number of removed elements = Total elements - Remaining elements

Therefore:

Operations = n - Length of remaining subarray

To minimize operations, we must maximize the length of the
remaining subarray.

Our final formula becomes:

answer = n - maxLength


===============================================================================
3. UNDERSTANDING THE TRANSFORMATION WITH AN EXAMPLE
===============================================================================

INPUT:

nums = [1,1,4,2,3]
x = 5

STEP 1: CALCULATE TOTAL SUM
---------------------------

totalSum = 1 + 1 + 4 + 2 + 3

totalSum = 11


STEP 2: CALCULATE TARGET
------------------------

target = totalSum - x

target = 11 - 5

target = 6


STEP 3: FIND THE LONGEST CONTIGUOUS SUBARRAY WITH SUM 6
-------------------------------------------------------

Our array:

[1,1,4,2,3]

Possible subarrays with sum 6 include:

[1,1,4]

Length = 3

There is no longer valid subarray with sum 6.

Therefore:

maxLength = 3


STEP 4: CALCULATE MINIMUM OPERATIONS
------------------------------------

answer = n - maxLength

answer = 5 - 3

answer = 2


FINAL ANSWER:

2


WHY DOES THIS WORK?
-------------------

The remaining subarray is:

[1,1,4]

Therefore, the removed elements are:

[2,3]

Their sum is:

2 + 3 = 5

Exactly equal to x.

We removed two elements, which is the minimum possible number.


===============================================================================
4. CHOOSING THE RIGHT ALGORITHM
===============================================================================

After transforming the problem, we now need to find the longest
contiguous subarray with sum equal to target.

There are several possible approaches.

APPROACH 1: BRUTE FORCE
-----------------------

We could generate every possible contiguous subarray.

For each subarray:

1. Calculate its sum.
2. Compare it with target.
3. If equal, calculate its length.
4. Maintain the maximum length.

However, this would take O(n^2) time with an optimized running
sum approach.

We can do better.


APPROACH 2: SLIDING WINDOW
--------------------------

We can use the sliding-window technique.

IMPORTANT CONDITION:

The elements of nums are positive integers.

This property makes sliding window suitable because:

1. When we expand the window by adding an element, its sum increases.
2. When we shrink the window by removing an element from the left,
   its sum decreases.

This predictable behavior allows us to efficiently maintain
a window whose sum does not exceed target.


===============================================================================
5. UNDERSTANDING THE TWO POINTERS
===============================================================================

We use two pointers:

left
right

We also maintain:

windowSum

maxLength


RESPONSIBILITY OF RIGHT:
------------------------

The right pointer expands the current window.

Whenever we move right forward, we add the newly included element
to windowSum.

Operation:

windowSum += nums[right];


RESPONSIBILITY OF LEFT:
-----------------------

The left pointer shrinks the current window.

Whenever windowSum becomes greater than target, we remove elements
from the left until the window becomes valid again.

Operations:

windowSum -= nums[left];
left++;


WINDOW SUM:
-----------

windowSum represents the sum of all elements between left and right,
including both boundaries.


WINDOW LENGTH:
--------------

The length of the current window is:

right - left + 1

We use this formula whenever windowSum equals target.


===============================================================================
6. INITIALIZATION
===============================================================================

Our variables:

int n = nums.size();

int totalSum = 0;

int target = 0;

int windowSum = 0;

int maxLength = 0;

int left = 0;

int right = 0;


PURPOSE OF EACH VARIABLE:
-------------------------

n:
Stores the number of elements in nums.

totalSum:
Stores the sum of the complete array.

target:
Stores totalSum - x.

windowSum:
Stores the sum of the current sliding window.

maxLength:
Stores the maximum length of any valid window found so far.

left:
Marks the beginning of the current window.

right:
Marks the end of the current window.


===============================================================================
7. CALCULATING TOTAL SUM
===============================================================================

Before applying sliding window, we calculate the sum of the
entire array.

for (int i = 0; i < n; i++) {
    totalSum += nums[i];
}

After calculating the total sum, we calculate:

target = totalSum - x;

This gives us the sum of the subarray that we want to keep.


===============================================================================
8. IMPORTANT EDGE CASES BEFORE SLIDING WINDOW
===============================================================================

Before entering the sliding-window loop, we must handle two
important situations.


EDGE CASE 1: TARGET IS NEGATIVE
-------------------------------

Condition:

if (target < 0) {
    return -1;
}

Why?

Remember:

target = totalSum - x

If:

x > totalSum

Then:

target < 0

Since all array elements are positive, it is impossible to
find a subarray whose sum is negative.

Therefore, no valid answer exists.

We immediately return -1.


EXAMPLE:

nums = [5,6,7,8,9]

totalSum = 35

x = 40

target = 35 - 40

target = -5

A negative-sum subarray is impossible.

Return:

-1


EDGE CASE 2: TARGET IS ZERO
---------------------------

Condition:

if (target == 0) {
    return n;
}

Why?

Remember:

target = totalSum - x

If target is zero:

totalSum - x = 0

Therefore:

totalSum = x

This means we must remove all elements from the array.

There is no remaining nonempty subarray.

Therefore, the number of operations is exactly n.

Return:

n


EXAMPLE:

nums = [1,1,4,2,3]

totalSum = 11

x = 11

target = 0

We must remove every element.

Operations = 5

Return:

5


===============================================================================
9. THE SLIDING-WINDOW ALGORITHM
===============================================================================

Now we reach the central part of our solution.

Our loop:

while (right < n) {

    windowSum += nums[right];

    while (windowSum > target) {

        windowSum -= nums[left];

        left++;
    }

    if (windowSum == target) {

        maxLength = max(maxLength, right - left + 1);
    }

    right++;
}


Let's understand every operation.


STEP 1: EXPAND THE WINDOW
-------------------------

windowSum += nums[right];

We include the element at the right pointer in our current window.

The window expands by one position.


STEP 2: SHRINK THE WINDOW WHEN NECESSARY
----------------------------------------

while (windowSum > target)

If the current window sum exceeds our target, the window is invalid.

We must remove elements from the left.

windowSum -= nums[left];

left++;

WHY DO WE USE WHILE INSTEAD OF IF?
----------------------------------

This was one of the important implementation lessons we learned.

Suppose:

target = 6

Current window:

[1,2,5]

windowSum = 8

If we remove only one element:

windowSum = 8 - 1

windowSum = 7

The window is still invalid because:

7 > 6

Therefore, we must continue shrinking.

Using while ensures that we keep removing elements until:

windowSum <= target

This is why a while loop is necessary.


STEP 3: CHECK WHETHER THE WINDOW SUM EQUALS TARGET
--------------------------------------------------

if (windowSum == target)

If this condition is true, we have found a valid contiguous
subarray.

We calculate its length:

right - left + 1

Then update:

maxLength = max(maxLength, right - left + 1);


WHY DO WE USE MAX?
------------------

There may be multiple subarrays whose sum equals target.

We need the longest one.

For example:

target = 6

Possible valid windows:

[1,1,4]  -> length 3
[4,2]    -> length 2

We want:

maxLength = 3

The longest remaining subarray produces the minimum number
of removals.


STEP 4: MOVE RIGHT FORWARD
--------------------------

right++;

This advances the right pointer so that the next element
can enter the window.

IMPORTANT:

We increment right exactly once during each outer-loop iteration.

We do not need separate right increments for different conditions.

This avoids pointer-management errors.


===============================================================================
10. THE MOST IMPORTANT IMPLEMENTATION ISSUES WE FACED
===============================================================================

This problem required considerable debugging and reasoning.

Let's document the actual issues we encountered.


ISSUE 1: THINKING ABOUT REMOVALS DIRECTLY
-----------------------------------------

Initially, the problem seemed to require trying different
combinations of removing elements from the left and right.

This can become complicated.

SOLUTION:

We transformed the problem.

Instead of finding the elements to remove, we found the
longest subarray to keep.

This changed the problem into a standard sliding-window problem.


ISSUE 2: USING IF INSTEAD OF WHILE
----------------------------------

An early pointer-management idea was to remove only one element
when the window exceeded target.

But one removal might not be sufficient.

SOLUTION:

We use:

while (windowSum > target)

This ensures that the window becomes valid before we continue.


ISSUE 3: INCREMENTING RIGHT IN MULTIPLE PLACES
----------------------------------------------

During our earlier implementation attempts, pointer increments
were being handled in different conditional branches.

This made it easy to:

- Skip an element.
- Process an element twice.
- Forget to advance right.
- Create incorrect window boundaries.

SOLUTION:

We established one consistent structure:

1. Add nums[right].
2. Shrink from left while necessary.
3. Check equality.
4. Increment right exactly once.


ISSUE 4: CALCULATING WINDOW LENGTH MANUALLY
-------------------------------------------

We initially considered maintaining another variable for
the current window length.

However, this creates unnecessary state.

SOLUTION:

We calculate the length directly:

right - left + 1

This is simpler and less error-prone.


ISSUE 5: NEGATIVE TARGET
------------------------

This was a particularly important debugging issue.

Suppose:

target = -5

windowSum starts at zero.

The condition:

windowSum > target

is immediately true.

We start subtracting elements from the left.

But because all elements are positive, windowSum cannot become
negative.

Eventually, left can move beyond the array boundaries.

This can cause an out-of-bounds access.

SOLUTION:

Before entering the sliding-window loop:

if (target < 0) {
    return -1;
}


ISSUE 6: TARGET EQUALS ZERO
--------------------------

When target is zero, we must remove the entire array.

If we enter the ordinary sliding-window loop without handling
this situation, the implementation can become unnecessarily
complicated.

SOLUTION:

if (target == 0) {
    return n;
}

This handles the case immediately and cleanly.


ISSUE 7: KNOWING WHEN NO VALID WINDOW EXISTS
--------------------------------------------

Even when target is positive, it is possible that no contiguous
subarray has exactly that sum.

For example:

nums = [5,6,7]
target = 4

No valid subarray exists.

SOLUTION:

We initialize:

maxLength = 0

If we never find a valid window, maxLength remains zero.

After the loop:

if (maxLength == 0) {
    return -1;
}

Otherwise:

return n - maxLength;


===============================================================================
11. COMPLETE C++ SOLUTION WITH DETAILED COMMENTS
===============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    int minOperations(vector<int>& nums, int x) {

        // ---------------------------------------------------------------
        // STEP 1: INITIALIZATION
        // ---------------------------------------------------------------

        // Store the size of the input array.
        int n = nums.size();

        // Stores the sum of the complete array.
        int totalSum = 0;

        // The sum of the subarray that we need to keep.
        int target = 0;

        // Stores the sum of the current sliding window.
        int windowSum = 0;

        // Stores the longest valid subarray length found so far.
        int maxLength = 0;

        // Left and right boundaries of our sliding window.
        int left = 0;
        int right = 0;


        // ---------------------------------------------------------------
        // STEP 2: CALCULATE THE TOTAL ARRAY SUM
        // ---------------------------------------------------------------

        for (int i = 0; i < n; i++) {

            totalSum += nums[i];
        }


        // ---------------------------------------------------------------
        // STEP 3: TRANSFORM THE PROBLEM
        // ---------------------------------------------------------------

        // Instead of finding the minimum number of elements to remove,
        // we find the longest subarray that should remain.
        //
        // The sum of the remaining subarray must equal:
        //
        // totalSum - x

        target = totalSum - x;


        // ---------------------------------------------------------------
        // STEP 4: HANDLE EDGE CASES
        // ---------------------------------------------------------------

        // CASE 1:
        // If target is negative, x is greater than totalSum.
        // It is impossible to remove elements whose sum is greater
        // than the sum of the entire array.

        if (target < 0) {

            return -1;
        }


        // CASE 2:
        // If target is zero, we must remove every element.
        // Therefore, the minimum number of operations is n.

        if (target == 0) {

            return n;
        }


        // ---------------------------------------------------------------
        // STEP 5: APPLY SLIDING WINDOW
        // ---------------------------------------------------------------

        // Expand the window using right until we process every element.
        while (right < n) {

            // Add the current right element to the window.
            windowSum += nums[right];


            // -----------------------------------------------------------
            // STEP 6: SHRINK THE WINDOW IF ITS SUM EXCEEDS TARGET
            // -----------------------------------------------------------

            // If the window becomes too large, remove elements
            // from the left until its sum is no greater than target.

            while (windowSum > target) {

                // Remove the leftmost element from the window sum.
                windowSum -= nums[left];

                // Move the left pointer forward.
                left++;
            }


            // -----------------------------------------------------------
            // STEP 7: CHECK WHETHER WE FOUND A VALID WINDOW
            // -----------------------------------------------------------

            // If the current window sum equals target,
            // we have found a valid remaining subarray.

            if (windowSum == target) {

                // Calculate the current window length.
                //
                // Length = right - left + 1
                //
                // We want the longest valid window because
                // a longer remaining subarray means fewer removals.

                maxLength = max(maxLength, right - left + 1);
            }


            // -----------------------------------------------------------
            // STEP 8: MOVE RIGHT FORWARD
            // -----------------------------------------------------------

            // Advance the right pointer exactly once.
            right++;
        }


        // ---------------------------------------------------------------
        // STEP 9: DETERMINE WHETHER A VALID WINDOW WAS FOUND
        // ---------------------------------------------------------------

        // If maxLength is still zero, no valid subarray was found.

        if (maxLength == 0) {

            return -1;
        }

        // Otherwise, remove everything outside the longest valid window.
        //
        // Minimum operations = Total elements - Remaining elements.

        else {

            return n - maxLength;
        }
    }
};


/*
===============================================================================
12. DETAILED DRY RUN - EXAMPLE 1
===============================================================================

INPUT:

nums = [1,1,4,2,3]
x = 5


STEP 1: TOTAL SUM
-----------------

totalSum = 1 + 1 + 4 + 2 + 3

totalSum = 11


STEP 2: TARGET
--------------

target = totalSum - x

target = 11 - 5

target = 6


STEP 3: INITIAL STATE
---------------------

left = 0
right = 0
windowSum = 0
maxLength = 0


ITERATION 1:
------------

right = 0

Add:

nums[0] = 1

windowSum = 0 + 1 = 1

Is windowSum greater than target?

1 > 6

NO.

Is windowSum equal to target?

1 == 6

NO.

Move right:

right = 1


ITERATION 2:
------------

right = 1

Add:

nums[1] = 1

windowSum = 1 + 1 = 2

Is windowSum greater than target?

2 > 6

NO.

Is windowSum equal to target?

2 == 6

NO.

Move right:

right = 2


ITERATION 3:
------------

right = 2

Add:

nums[2] = 4

windowSum = 2 + 4 = 6

Is windowSum greater than target?

6 > 6

NO.

Is windowSum equal to target?

6 == 6

YES.

Current window:

[1,1,4]

Window length:

right - left + 1

2 - 0 + 1 = 3

Update:

maxLength = 3

Move right:

right = 3


ITERATION 4:
------------

right = 3

Add:

nums[3] = 2

windowSum = 6 + 2 = 8

Is windowSum greater than target?

8 > 6

YES.

We must shrink the window.


SHRINKING:

Remove nums[left]:

windowSum = 8 - 1 = 7

left = 1

Is windowSum still greater than target?

7 > 6

YES.

Remove nums[left] again:

windowSum = 7 - 1 = 6

left = 2

Now:

windowSum = 6

The window is valid again.


CHECK EQUALITY:

windowSum == target

6 == 6

YES.

Current window:

[4,2]

Window length:

3 - 2 + 1 = 2

Update:

maxLength = max(3,2)

maxLength = 3

Move right:

right = 4


ITERATION 5:
------------

right = 4

Add:

nums[4] = 3

windowSum = 6 + 3 = 9

Is windowSum greater than target?

9 > 6

YES.

Shrink the window.


SHRINKING:

Remove nums[left]:

windowSum = 9 - 4 = 5

left = 3

Now:

5 <= 6

The window is valid.


CHECK EQUALITY:

5 == 6

NO.

Move right:

right = 5


LOOP ENDS:
----------

right = 5

n = 5

Condition:

right < n

5 < 5

FALSE.

The loop ends.


FINAL CALCULATION:
------------------

maxLength = 3

Minimum operations:

n - maxLength

5 - 3 = 2


OUTPUT:

2


===============================================================================
13. DETAILED DRY RUN - EXAMPLE 2
===============================================================================

INPUT:

nums = [5,6,7,8,9]
x = 4


STEP 1: TOTAL SUM
-----------------

totalSum = 5 + 6 + 7 + 8 + 9

totalSum = 35


STEP 2: TARGET
--------------

target = 35 - 4

target = 31


STEP 3: SLIDING WINDOW
----------------------

The total array sum is 35.

We need a contiguous subarray whose sum equals 31.

However, the smallest element is 5.

To remove only 4 from the array is impossible because no
element has a value of 4, and the required remaining subarray
sum would be 31.

No contiguous subarray has sum 31.

Therefore:

maxLength = 0

Return:

-1


===============================================================================
14. DETAILED DRY RUN - EXAMPLE 3
===============================================================================

INPUT:

nums = [3,2,21,1,1,3]
x = 10


STEP 1: TOTAL SUM
-----------------

totalSum = 3 + 2 + 21 + 1 + 1 + 3

totalSum = 31


STEP 2: TARGET
--------------

target = 31 - 10

target = 21


STEP 3: FIND LONGEST WINDOW
---------------------------

The longest contiguous subarray whose sum equals 21 is:

[21]

Length = 1

Therefore:

maxLength = 1


STEP 4: MINIMUM OPERATIONS
--------------------------

n = 6

answer = n - maxLength

answer = 6 - 1

answer = 5


OUTPUT:

5


===============================================================================
15. IMPORTANT EDGE CASES
===============================================================================

EDGE CASE 1: TARGET IS NEGATIVE
-------------------------------

Input:

nums = [1,2,3]
x = 10

totalSum = 6

target = 6 - 10

target = -4

No solution is possible.

Expected output:

-1


EDGE CASE 2: TARGET IS ZERO
---------------------------

Input:

nums = [1,1,4,2,3]
x = 11

totalSum = 11

target = 0

We must remove all elements.

Expected output:

5


EDGE CASE 3: NO VALID SUBARRAY EXISTS
-------------------------------------

Input:

nums = [5,6,7,8,9]
x = 4

totalSum = 35

target = 31

No contiguous subarray has sum 31.

Expected output:

-1


EDGE CASE 4: ENTIRE ARRAY IS THE VALID SUBARRAY
------------------------------------------------

Input:

nums = [1,2,3]
x = 0

totalSum = 6

target = 6

The entire array is the longest valid subarray.

maxLength = 3

answer = 3 - 3

Expected output:

0

We do not need to remove anything.


EDGE CASE 5: ONLY ONE ELEMENT
-----------------------------

Input:

nums = [5]
x = 5

totalSum = 5

target = 0

We must remove the only element.

Expected output:

1


EDGE CASE 6: ALL ELEMENTS MUST BE REMOVED
-----------------------------------------

Input:

nums = [1,2,3]
x = 6

target = 0

We must remove all three elements.

Expected output:

3


EDGE CASE 7: VALID WINDOW STARTS AT INDEX ZERO
----------------------------------------------

Input:

nums = [1,1,1,1]
x = 1

totalSum = 4

target = 3

The longest valid remaining subarray is:

[1,1,1]

Length = 3

Minimum operations:

4 - 3 = 1

Expected output:

1


EDGE CASE 8: VALID WINDOW ENDS AT LAST INDEX
--------------------------------------------

Input:

nums = [1,2,3,4]
x = 3

totalSum = 10

target = 7

The longest valid subarray is:

[3,4]

Length = 2

Minimum operations:

4 - 2 = 2

Expected output:

2


===============================================================================
16. WHY DOES SLIDING WINDOW WORK HERE?
===============================================================================

This is an important interview question.

We use sliding window because all nums[i] values are positive.

When we add an element:

windowSum increases.

When we remove an element from the left:

windowSum decreases.

This predictable behavior allows us to maintain a window
whose sum is no greater than target.

If the window sum becomes greater than target, shrinking
from the left is the correct action.

If the window sum equals target, we have found a valid
subarray.

If the window sum is smaller than target, we continue
expanding to the right.

IMPORTANT:

The standard positive-number sliding-window technique would
not work in exactly the same way if negative numbers were
allowed.

Negative numbers can make the window sum increase or decrease
unpredictably when the window expands.

For this problem, the positive-number constraint is what
makes our technique suitable.


===============================================================================
17. COMPLEXITY ANALYSIS
===============================================================================

TIME COMPLEXITY:
----------------

O(n)

Why?

First, we traverse the entire array once to calculate totalSum.

This takes:

O(n)

Then we use the sliding-window algorithm.

The right pointer moves from index 0 to index n - 1.

Therefore, right moves at most n times.

The left pointer also moves only forward.

It never moves backward.

Across the entire execution, left can move at most n times.

Therefore, the total work performed by the sliding window is O(n).

Overall:

O(n) + O(n)

= O(2n)

Ignoring constant factors:

TIME COMPLEXITY = O(n)


SPACE COMPLEXITY:
-----------------

O(1)

Why?

We use only a fixed number of variables:

- n
- totalSum
- target
- windowSum
- maxLength
- left
- right
- i

We do not create another array, map, vector, or set.

Therefore:

AUXILIARY SPACE COMPLEXITY = O(1)


===============================================================================
18. IMPORTANT INTERVIEW LESSONS
===============================================================================

LESSON 1: TRANSFORM THE PROBLEM
-------------------------------

Do not always solve a problem in the exact way it is described.

Sometimes finding what remains is easier than finding what
must be removed.


LESSON 2: MINIMUM OPERATIONS CAN BECOME MAXIMUM SUBARRAY
--------------------------------------------------------

We need to minimize removed elements.

But:

Operations = n - Remaining length

Therefore, maximizing the remaining length minimizes operations.


LESSON 3: RECOGNIZE POSITIVE ARRAY SLIDING WINDOW
-------------------------------------------------

When all elements are positive and we need to find a contiguous
subarray with a particular sum, sliding window is an important
technique to consider.


LESSON 4: USE WHILE TO RESTORE THE WINDOW
-----------------------------------------

If the window sum exceeds target, one removal might not be enough.

Use a while loop to shrink until the window becomes valid.


LESSON 5: POINTERS SHOULD HAVE CLEAR RESPONSIBILITIES
-----------------------------------------------------

right expands the window.

left shrinks the window.

Keeping their responsibilities separate makes the implementation
easier to reason about.


LESSON 6: HANDLE EDGE CASES BEFORE THE MAIN LOOP
------------------------------------------------

The negative-target and zero-target checks prevent unnecessary
processing and avoid pointer-related errors.


LESSON 7: DERIVE LENGTH INSTEAD OF TRACKING IT
----------------------------------------------

The window length is:

right - left + 1

There is no need for another variable to maintain the length.


===============================================================================
19. FINAL SUMMARY
===============================================================================

PROBLEM:
LeetCode 1658 - Minimum Operations to Reduce X to Zero

DIFFICULTY:
Medium

MAIN TECHNIQUE:
Sliding Window + Two Pointers

MATHEMATICAL TRANSFORMATION:

target = totalSum - x

MAIN OBJECTIVE:

Find the longest contiguous subarray with sum equal to target.

FINAL FORMULA:

answer = n - maxLength

IMPORTANT EDGE CASES:

1. target < 0  -> return -1
2. target == 0 -> return n
3. maxLength == 0 -> return -1

TIME COMPLEXITY:

O(n)

AUXILIARY SPACE COMPLEXITY:

O(1)


===============================================================================
                    END OF LEETCODE 1658 NOTES
===============================================================================
*/
