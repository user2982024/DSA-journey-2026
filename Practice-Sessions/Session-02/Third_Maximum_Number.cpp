
/*
===============================================================================
                   LEETCODE 414 - THIRD MAXIMUM NUMBER
===============================================================================

PROBLEM:
--------
Given an integer array nums, return the third distinct maximum number
in this array.

If the third distinct maximum does not exist, return the maximum number.

IMPORTANT:
----------
We need the THIRD DISTINCT maximum.

This means duplicate values must be ignored when determining the
first, second, and third maximum numbers.


EXAMPLE 1:
----------

Input:
nums = [3, 2, 1]

Distinct values in descending order:

3, 2, 1

First maximum  = 3
Second maximum = 2
Third maximum  = 1

Output:
1


EXAMPLE 2:
----------

Input:
nums = [1, 2]

Distinct values:

2, 1

There is no third distinct maximum.

Output:
2


EXAMPLE 3:
----------

Input:
nums = [2, 2, 3, 1]

Distinct values:

3, 2, 1

Output:
1

Notice that the duplicate 2 is counted only once.


===============================================================================
1. UNDERSTANDING THE PROBLEM
===============================================================================

Before writing code, we need to understand what the problem actually
requires.

We are NOT looking for the third element after sorting the original
array.

We are looking for the third LARGEST DISTINCT value.

For example:

nums = [5, 5, 4, 3]

If we simply count positions after sorting:

5, 5, 4, 3

The third element would be 4.

But this is not the correct way to interpret the problem.

The distinct values are:

5, 4, 3

Therefore, the third distinct maximum is 3.

This distinction is extremely important.


===============================================================================
2. POSSIBLE APPROACHES
===============================================================================

APPROACH 1: SORTING
-------------------

We could sort the array in descending order.

Then we could traverse the sorted array and count distinct values.

When we encounter the third distinct value, we return it.

Time complexity:

O(n log n)

This approach is straightforward, but sorting is not necessary.


APPROACH 2: SET
---------------

We could insert all array elements into a set.

A set automatically removes duplicate values and maintains sorted order.

Then we could identify the third-largest distinct value.

However, this requires additional memory.

A balanced-tree set generally provides:

Insertion: O(log n)
Additional space: O(n)


APPROACH 3: THREE VARIABLES (OUR APPROACH)
------------------------------------------

We can solve the problem in one traversal without sorting
and without using an additional data structure.

We maintain three variables:

first  = largest distinct value
second = second-largest distinct value
third  = third-largest distinct value

Whenever we encounter a new number, we determine whether it
belongs in one of these three positions.

This allows us to process the array in O(n) time.


===============================================================================
3. OUR INITIAL THINKING
===============================================================================

The main idea is to maintain the three largest distinct values.

We initialize:

int first = INT_MIN;
int second = INT_MIN;
int third = INT_MIN;

Why INT_MIN?

INT_MIN represents the smallest possible value of a C++ int.

It gives us an initial lower boundary for comparisons.

For example, if the first number is 10:

10 > INT_MIN

Therefore, it can become our first maximum.

However, there is an important problem.

WHAT IF INT_MIN IS ACTUALLY PRESENT IN THE INPUT?

Consider:

nums = [5, 4, INT_MIN]

Initially:

first  = INT_MIN
second = INT_MIN
third  = INT_MIN

If we only use INT_MIN to represent an uninitialized variable,
we cannot distinguish between:

1. A variable that has not received a valid array value.
2. A variable whose actual value is INT_MIN.

Both look exactly the same.

This is why we introduced BOOLEAN FLAGS.


===============================================================================
4. WHY DO WE NEED BOOLEAN FLAGS?
===============================================================================

We use three boolean variables:

bool firstUpdated = false;
bool secondUpdated = false;
bool thirdUpdated = false;

Their responsibilities:

firstUpdated:
--------------
Indicates whether first contains a valid distinct maximum.

secondUpdated:
---------------
Indicates whether second contains a valid second distinct maximum.

thirdUpdated:
--------------
Indicates whether third contains a valid third distinct maximum.

Initially, all three are false because we have not processed
any array elements.

When a value is assigned to one of these variables, its
corresponding flag becomes true.

IMPORTANT EXAMPLE:
------------------

Suppose:

nums = [5, 4, INT_MIN]

When we eventually process INT_MIN, we must be able to store
it as the third distinct maximum.

The boolean flags tell us whether a position is occupied,
even when its actual value equals INT_MIN.

This is the key reason for using flags.


===============================================================================
5. THE FOUR MAIN CONDITIONS IN OUR ALGORITHM
===============================================================================

We traverse the array:

for (int i = 0; i < n; i++)

For each number, we evaluate several conditions.


CONDITION 1: HANDLE INT_MIN AS THE FIRST VALID VALUE
-----------------------------------------------------

if (nums[i] == INT_MIN && !firstUpdated)

This condition handles an important edge case.

Suppose the first array element is INT_MIN.

Our initial first variable is already INT_MIN.

Therefore:

nums[i] > first

would be false.

Without a special condition, we would never recognize that
INT_MIN is an actual value in the array.

So we explicitly check:

1. Is the current value INT_MIN?
2. Has the first maximum not been initialized?

If both are true:

first = nums[i];
firstUpdated = true;

Now first contains a valid maximum.


CONDITION 2: CURRENT VALUE IS GREATER THAN FIRST
------------------------------------------------

else if (nums[i] > first)

This means the current number is greater than the existing
largest distinct value.

Therefore, the current number becomes the new first maximum.

But we must shift the existing values down.

Before:

first = 10
second = 8
third = 5

Suppose we encounter:

nums[i] = 12

After updating:

first = 12
second = 10
third = 8

The shifting operation is:

third = second;
second = first;
first = nums[i];

However, we also need to update the corresponding boolean flags.

WHY?

Because we must preserve information about which positions
contain valid values.

We use:

if (secondUpdated) {
    thirdUpdated = true;
}

This means that if the old second maximum was valid,
it becomes a valid third maximum.

Next:

if (firstUpdated) {
    secondUpdated = true;
}

The old first maximum becomes the new second maximum.

Finally:

firstUpdated = true;

The current number is now our valid first maximum.


CONDITION 3: CURRENT VALUE IS BETWEEN FIRST AND SECOND
------------------------------------------------------

else if (
    firstUpdated &&
    nums[i] < first &&
    (nums[i] > second || !secondUpdated)
)

This condition handles a number that belongs in the second position.

Let's understand each part.

firstUpdated:

We must already have a valid first maximum.

nums[i] < first:

The current value must be smaller than the first maximum.

(nums[i] > second || !secondUpdated):

The current number must either:

1. Be greater than the existing second maximum.
2. Or the second maximum must not exist yet.

If all conditions are satisfied, the current number becomes
the new second maximum.

Before:

first = 10
second = 6
third = 3

Current number:

8

After:

first = 10
second = 8
third = 6

We shift:

third = second;
second = nums[i];

We also update thirdUpdated if the old second maximum was valid.


CONDITION 4: CURRENT VALUE BELONGS IN THIRD POSITION
-----------------------------------------------------

else if (
    secondUpdated &&
    nums[i] < second &&
    (nums[i] > third || !thirdUpdated)
)

This condition handles the third-largest distinct value.

The conditions mean:

1. A valid second maximum must already exist.
2. The current value must be smaller than the second maximum.
3. The current value must either be greater than the existing
   third maximum or the third maximum must not exist yet.

If these conditions are satisfied:

third = nums[i];
thirdUpdated = true;

This updates our third-largest distinct value.


===============================================================================
6. HOW DO WE AVOID DUPLICATES?
===============================================================================

This is one of the most important parts of the solution.

Consider:

nums = [5, 5, 4, 3]

After processing the first 5:

first = 5

Now we encounter another 5.

Check:

nums[i] > first

5 > 5

FALSE.

Check the second maximum condition:

nums[i] < first

5 < 5

FALSE.

Check the third maximum condition:

5 < second

This is also false when second is not a valid lower value.

Therefore, the duplicate 5 is ignored.

This is how the algorithm maintains DISTINCT maximum values
without using a set.


===============================================================================
7. FINAL RETURN CONDITION
===============================================================================

After processing the entire array, we check:

if (thirdUpdated == true)

If true, a third distinct maximum exists.

Therefore:

return third;

Otherwise:

return first;

Why return first?

Because the problem explicitly states that if a third distinct
maximum does not exist, we must return the maximum number.


===============================================================================
8. COMPLETE C++ SOLUTION WITH DETAILED COMMENTS
===============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    int thirdMax(vector<int>& nums) {

        // ---------------------------------------------------------------
        // STEP 1: INITIALIZATION
        // ---------------------------------------------------------------

        // Store the size of the input array.
        int n = nums.size();

        // These variables maintain the three largest DISTINCT values.
        //
        // first  = largest value
        // second = second-largest value
        // third  = third-largest value
        //
        // Initially, all are set to INT_MIN.

        int first = INT_MIN;
        int second = INT_MIN;
        int third = INT_MIN;


        // ---------------------------------------------------------------
        // STEP 2: BOOLEAN FLAGS
        // ---------------------------------------------------------------

        // These flags tell us whether the corresponding variables
        // contain actual values from the input array.
        //
        // They are necessary because INT_MIN itself can be a valid
        // input value.

        bool firstUpdated = false;
        bool secondUpdated = false;
        bool thirdUpdated = false;


        // ---------------------------------------------------------------
        // STEP 3: TRAVERSE THE ARRAY
        // ---------------------------------------------------------------

        for (int i = 0; i < n; i++) {


            // -----------------------------------------------------------
            // CONDITION 1:
            // HANDLE INT_MIN WHEN FIRST HAS NOT BEEN INITIALIZED.
            // -----------------------------------------------------------

            // If the current number is INT_MIN and first has not yet
            // received an actual value, store it as the first maximum.

            if (nums[i] == INT_MIN && !firstUpdated) {

                first = nums[i];

                // Mark first as initialized.
                firstUpdated = true;
            }


            // -----------------------------------------------------------
            // CONDITION 2:
            // CURRENT NUMBER BECOMES THE NEW FIRST MAXIMUM.
            // -----------------------------------------------------------

            else if (nums[i] > first) {

                // The old second maximum moves to the third position.
                third = second;

                // If the old second maximum was valid, the new third
                // maximum is also valid.
                if (secondUpdated) {
                    thirdUpdated = true;
                }

                // The old first maximum moves to the second position.
                second = first;

                // If the old first maximum was valid, the new second
                // maximum is now valid.
                if (firstUpdated) {
                    secondUpdated = true;
                }

                // Store the current number as the new first maximum.
                first = nums[i];

                // Mark the first maximum as valid.
                firstUpdated = true;
            }


            // -----------------------------------------------------------
            // CONDITION 3:
            // CURRENT NUMBER BECOMES THE NEW SECOND MAXIMUM.
            // -----------------------------------------------------------

            else if (
                firstUpdated &&
                nums[i] < first &&
                (nums[i] > second || !secondUpdated)
            ) {

                // The old second maximum moves to the third position.
                third = second;

                // If the old second maximum was valid, it remains
                // valid after moving to the third position.
                if (secondUpdated) {
                    thirdUpdated = true;
                }

                // Store the current number as the new second maximum.
                second = nums[i];

                // Mark the second maximum as valid.
                secondUpdated = true;
            }


            // -----------------------------------------------------------
            // CONDITION 4:
            // CURRENT NUMBER BECOMES THE NEW THIRD MAXIMUM.
            // -----------------------------------------------------------

            else if (
                secondUpdated &&
                nums[i] < second &&
                (nums[i] > third || !thirdUpdated)
            ) {

                // Store the current number as the third maximum.
                third = nums[i];

                // Mark the third maximum as valid.
                thirdUpdated = true;
            }

            // If none of these conditions is satisfied:
            //
            // - The current number might be a duplicate.
            // - Or it might be smaller than the three largest values.
            //
            // In either case, we do not need to update anything.
        }


        // ---------------------------------------------------------------
        // STEP 4: RETURN THE ANSWER
        // ---------------------------------------------------------------

        // If a valid third distinct maximum exists, return it.
        if (thirdUpdated == true) {
            return third;
        }

        // Otherwise, return the largest distinct value.
        else {
            return first;
        }
    }
};


/*
===============================================================================
9. DETAILED DRY RUN - EXAMPLE 1
===============================================================================

INPUT:

nums = [3, 2, 1]


INITIAL STATE:
--------------

first  = INT_MIN
second = INT_MIN
third  = INT_MIN

firstUpdated  = false
secondUpdated = false
thirdUpdated  = false


ITERATION 1:
------------

Current number:

nums[0] = 3

Check whether it is INT_MIN:

NO.

Check:

3 > INT_MIN

TRUE.

Therefore, CONDITION 2 executes.

Before updating:

first  = INT_MIN
second = INT_MIN
third  = INT_MIN

Shift operations:

third = second
second = first
first = 3

Boolean updates:

firstUpdated = true

Because the previous first and second positions were not valid,
the second and third flags remain false.

AFTER ITERATION 1:

first = 3
second = INT_MIN
third = INT_MIN

firstUpdated = true
secondUpdated = false
thirdUpdated = false


ITERATION 2:
------------

Current number:

nums[1] = 2

Check:

2 > 3

FALSE.

Check CONDITION 3:

firstUpdated = true
2 < 3 = true
2 > second OR !secondUpdated = true

Therefore, CONDITION 3 executes.

The current number becomes the second maximum.

AFTER ITERATION 2:

first = 3
second = 2
third = INT_MIN

firstUpdated = true
secondUpdated = true
thirdUpdated = false


ITERATION 3:
------------

Current number:

nums[2] = 1

Check:

1 > 3

FALSE.

Check CONDITION 3:

1 < 3 = true

But:

1 > 2 = false

And:

!secondUpdated = false

Therefore, CONDITION 3 does not execute.

Check CONDITION 4:

secondUpdated = true
1 < 2 = true
1 > third OR !thirdUpdated = true

Therefore, CONDITION 4 executes.

third = 1
thirdUpdated = true

FINAL STATE:

first = 3
second = 2
third = 1

All three flags are true.

Since thirdUpdated is true:

return third;

OUTPUT:

1


===============================================================================
10. DETAILED DRY RUN - EXAMPLE 2
===============================================================================

INPUT:

nums = [2, 2, 3, 1]


ITERATION 1:
------------

Current number = 2

2 > INT_MIN

Therefore:

first = 2

firstUpdated = true


ITERATION 2:
------------

Current number = 2

2 > first?

2 > 2 = false.

2 < first?

2 < 2 = false.

No condition updates the maximum values.

The duplicate is ignored.


ITERATION 3:
------------

Current number = 3

3 > first

TRUE.

The old first maximum moves to second.

New state:

first = 3
second = 2
third = INT_MIN

firstUpdated = true
secondUpdated = true
thirdUpdated = false


ITERATION 4:
------------

Current number = 1

1 is smaller than second = 2.

There is no valid third maximum yet.

Therefore:

third = 1
thirdUpdated = true

FINAL STATE:

first = 3
second = 2
third = 1

OUTPUT:

1


===============================================================================
11. IMPORTANT EDGE CASES
===============================================================================

EDGE CASE 1: ONLY ONE ELEMENT
-----------------------------

Input:

nums = [5]

Distinct maximum values:

5

There is no second or third maximum.

Expected output:

5

Our algorithm returns first because thirdUpdated is false.


EDGE CASE 2: ONLY TWO DISTINCT VALUES
-------------------------------------

Input:

nums = [1, 2]

Distinct values:

2, 1

There is no third distinct maximum.

Expected output:

2

Our algorithm returns first.


EDGE CASE 3: DUPLICATE VALUES
-----------------------------

Input:

nums = [2, 2, 3, 3, 1]

Distinct values:

3, 2, 1

Expected output:

1

Duplicate values do not occupy multiple maximum positions.


EDGE CASE 4: NEGATIVE NUMBERS
-----------------------------

Input:

nums = [-1, -2, -3, -4]

Distinct values:

-1, -2, -3, -4

Expected output:

-3

The comparisons work with negative numbers as well.


EDGE CASE 5: INT_MIN IS PRESENT
-------------------------------

Input:

nums = [5, 4, INT_MIN]

Distinct values:

5, 4, INT_MIN

Expected output:

INT_MIN

This is the most important special case for our implementation.

The boolean flags allow INT_MIN to be treated as a valid
third maximum instead of being confused with an uninitialized
variable.


EDGE CASE 6: INT_MIN IS THE FIRST ELEMENT
-----------------------------------------

Input:

nums = [INT_MIN, 5, 4]

Processing:

First, INT_MIN becomes the first valid maximum.

Then 5 becomes the new first maximum.

The old INT_MIN moves to second.

Then 4 becomes the new second maximum, pushing INT_MIN
into the third position.

Expected output:

INT_MIN

This verifies that our flags correctly preserve valid values
during shifting.


EDGE CASE 7: ALL VALUES ARE IDENTICAL
-------------------------------------

Input:

nums = [7, 7, 7, 7]

There is only one distinct value.

Expected output:

7

The duplicate values are ignored.

thirdUpdated remains false, so we return first.


EDGE CASE 8: THIRD MAXIMUM IS INT_MIN
-------------------------------------

Input:

nums = [10, 5, INT_MIN]

Expected output:

INT_MIN

This confirms that we correctly distinguish a real INT_MIN
from an uninitialized third variable.


===============================================================================
12. ISSUES WE FACED AND HOW WE HANDLED THEM
===============================================================================

ISSUE 1: DUPLICATE VALUES
-------------------------

The problem asks for the third DISTINCT maximum.

If we simply tracked the three largest array elements,
duplicates could occupy multiple positions.

SOLUTION:

Our comparisons use strict greater-than and less-than conditions.

For example:

nums[i] > first

and:

nums[i] < first

A number equal to first cannot replace first or become second.

The same principle applies to second and third.


ISSUE 2: INT_MIN AS A PLACEHOLDER
--------------------------------

Initially, we used INT_MIN to initialize all three variables.

But INT_MIN can also be a real array element.

Therefore, checking only the numeric values is insufficient.

SOLUTION:

We introduced:

firstUpdated
secondUpdated
thirdUpdated

These flags tell us whether a variable has received an actual
distinct value.


ISSUE 3: SHIFTING VALUES CORRECTLY
----------------------------------

When a new first maximum is discovered, the old first and
second values must move down.

For example:

Before:

first = 10
second = 8
third = 5

New value:

12

After:

first = 12
second = 10
third = 8

SOLUTION:

We shift the existing values in descending order:

third = second;
second = first;
first = nums[i];

We also shift the validity information through the boolean flags.


ISSUE 4: WHEN THIRD MAXIMUM DOES NOT EXIST
------------------------------------------

The problem requires returning the largest number if there are
fewer than three distinct values.

SOLUTION:

We use thirdUpdated.

If true, return third.

Otherwise, return first.


ISSUE 5: HANDLING INT_MIN AS THE FIRST INPUT VALUE
--------------------------------------------------

The ordinary comparison:

nums[i] > first

cannot recognize INT_MIN as a new maximum when first
is initialized to INT_MIN.

SOLUTION:

We added a special condition:

if (nums[i] == INT_MIN && !firstUpdated)

This allows INT_MIN to become a valid first maximum.


===============================================================================
13. COMPLEXITY ANALYSIS
===============================================================================

TIME COMPLEXITY:
----------------

O(n)

Why?

We traverse the input array exactly once.

For every element, we perform a constant number of comparisons
and assignments.

We do not sort the array.

We do not perform nested traversals.

Therefore:

Time Complexity = O(n)


SPACE COMPLEXITY:
-----------------

O(1)

Why?

We only use a fixed number of variables:

- first
- second
- third
- firstUpdated
- secondUpdated
- thirdUpdated
- i
- n

The number of variables does not increase with the size
of the input array.

Therefore:

Space Complexity = O(1)


===============================================================================
14. IMPORTANT INTERVIEW LESSONS
===============================================================================

LESSON 1: DISTINCT MEANS DIFFERENT VALUES
-----------------------------------------

Always distinguish between the third element and the third
distinct element.

Duplicates must not occupy multiple ranking positions.


LESSON 2: MAINTAIN ONLY WHAT YOU NEED
-------------------------------------

If a problem asks for the three largest values, we do not
necessarily need to sort the entire array.

We can maintain only three variables.


LESSON 3: ONE-PASS OPTIMIZATION
-------------------------------

A one-pass algorithm can often replace sorting when we only
need a small number of maximum or minimum values.


LESSON 4: SENTINEL VALUES NEED CARE
-----------------------------------

INT_MIN is useful as an initial value.

However, if INT_MIN is also allowed in the input, we need
another way to identify whether a variable is initialized.

Boolean flags solve this problem.


LESSON 5: UPDATE FLAGS ALONG WITH VALUES
-----------------------------------------

Whenever we shift first, second, and third, we must also
preserve their validity information.

Updating values without updating flags can produce incorrect
results in edge cases.


===============================================================================
15. FINAL SUMMARY
===============================================================================

Problem:
LeetCode 414 - Third Maximum Number

Main Technique:
One-pass array traversal.

Data Structures:
Three integer variables and three boolean flags.

Main Variables:
first, second, third.

Main Idea:
Maintain the three largest DISTINCT values during one traversal.

Time Complexity:
O(n)

Auxiliary Space Complexity:
O(1)

Important Edge Case:
INT_MIN can be a valid input value, so boolean flags are necessary.

Final Rule:
Return third if it exists; otherwise return first.


===============================================================================
                     END OF LEETCODE 414 NOTES
===============================================================================
*/
