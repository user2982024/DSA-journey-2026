
/*
===============================================================================
                    LEETCODE 228 - SUMMARY RANGES
===============================================================================

PROBLEM:
--------
You are given a sorted array of unique integers.

Your task is to summarize all consecutive numbers into ranges.

A range is represented in one of two ways:

1. If a number does not have any consecutive number following it,
   represent it as a single number.

2. If multiple consecutive numbers exist, represent them as:

   starting_number->ending_number

EXAMPLE 1:
----------
Input:
nums = [0,1,2,4,5,7]

Output:
["0->2","4->5","7"]

Explanation:

0, 1, 2 are consecutive       => "0->2"
4, 5 are consecutive          => "4->5"
7 has no consecutive number   => "7"


EXAMPLE 2:
----------
Input:
nums = [0,2,3,4,6,8,9]

Output:
["0","2->4","6","8->9"]


===============================================================================
1. UNDERSTANDING THE PROBLEM
===============================================================================

The first thing we need to understand is that the input array is:

- Sorted in ascending order.
- Made up of unique integers.

This makes our problem easier.

We do not need to sort the array.
We only need to identify groups of consecutive numbers.

For example:

nums = [1,2,3,6,7,10]

We can divide this array into three groups:

Group 1: [1,2,3]
Group 2: [6,7]
Group 3: [10]

Our final answer becomes:

["1->3", "6->7", "10"]


===============================================================================
2. HOW WE APPROACHED THE PROBLEM
===============================================================================

Our approach is based on identifying where a consecutive sequence ends.

We use two indexes:

int i = 1;
int j = 0;

RESPONSIBILITY OF i:
--------------------
The i pointer traverses the array and checks whether the current
number is consecutive with the previous number.

We compare:

nums[i - 1] and nums[i]

If:

nums[i] == nums[i - 1] + 1

Then both numbers belong to the same consecutive range.

Otherwise, the current consecutive range has ended.

RESPONSIBILITY OF j:
--------------------
The j pointer stores the starting index of the current range.

Initially:

j = 0

This means the first range starts at index zero.

Whenever we discover that a range has ended, we use j to identify
its starting number.


===============================================================================
3. THE MAIN LOGIC
===============================================================================

We start traversing from index 1 because we need to compare
the current element with its previous element.

For every index i:

STEP 1:
-------
Check whether the current number is consecutive with the previous one.

Condition:

(long long)nums[i - 1] + 1 != nums[i]

We use long long in this comparison to avoid integer overflow
when nums[i - 1] is INT_MAX.

STEP 2:
-------
If the condition is true, we have found the end of a range.

Now we have two possibilities.

CASE A: SINGLE ELEMENT
----------------------

If:

i - 1 == j

It means the range contains only one element.

For example:

nums = [1,3,4]

When i reaches index 1:

nums[0] = 1
nums[1] = 3

They are not consecutive.

The first range contains only 1.

Therefore, we convert nums[j] into a string:

to_string(nums[j])

And add it to our answer.

CASE B: MULTIPLE CONSECUTIVE ELEMENTS
--------------------------------------

If:

i - 1 != j

It means the current range contains multiple consecutive numbers.

For example:

nums = [1,2,3,6]

When i reaches index 3:

nums[2] = 3
nums[3] = 6

They are not consecutive.

The range starts at index j = 0 and ends at index i - 1 = 2.

Therefore, we construct:

to_string(nums[j]) + "->" + to_string(nums[i - 1])

The resulting string is:

"1->3"

We add it to our answer.

STEP 3:
-------
After processing a completed range, we update:

j = i;

Why?

Because the next range starts at the current index i.

We must remember this new starting position.


===============================================================================
4. WHY DO WE NEED THE FINAL CHECK?
===============================================================================

This is one of the most important parts of the algorithm.

Our for loop only identifies ranges when it encounters a break
in consecutive numbers.

But what happens if the final range reaches the end of the array?

There is no next element available to tell us that the range ended.

For example:

nums = [1,2,3,6,7]

The loop identifies:

"1->3"

But the final range [6,7] reaches the end of the array.

The loop never encounters another number after 7.

Therefore, we must process the final range separately.

We check:

CASE A:
-------
If:

j == n - 1

It means the final range contains only one element.

We add:

to_string(nums[j])

CASE B:
-------
If:

j < n - 1

It means the final range contains multiple elements.

We add:

to_string(nums[j]) + "->" + to_string(nums[n - 1])

This ensures that the last range is never missed.


===============================================================================
5. COMPLETE C++ SOLUTION
===============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    vector<string> summaryRanges(vector<int>& nums) {

        // ---------------------------------------------------------------
        // STEP 1: INITIALIZATION
        // ---------------------------------------------------------------

        // This vector stores all the summarized ranges.
        vector<string> ans;

        // Store the size of the input array.
        int n = nums.size();

        // j represents the starting index of the current range.
        // Initially, the first range starts at index 0.
        int j = 0;


        // ---------------------------------------------------------------
        // STEP 2: TRAVERSE THE ARRAY
        // ---------------------------------------------------------------

        // Start from index 1 because we compare every element
        // with its previous element.
        for (int i = 1; i < n; i++) {

            // Check whether the current number is consecutive
            // with the previous number.
            //
            // If they are NOT consecutive, the current range ends.
            //
            // long long prevents overflow when nums[i - 1] is INT_MAX.

            if ((long long)nums[i - 1] + 1 != nums[i]) {

                // -------------------------------------------------------
                // CASE 1: THE RANGE CONTAINS ONLY ONE ELEMENT
                // -------------------------------------------------------

                // If the ending index equals the starting index,
                // this range contains only one number.
                if (i - 1 == j) {

                    // Convert the number into a string.
                    string current = to_string(nums[j]);

                    // Add the single number to our answer.
                    ans.push_back(current);
                }

                // -------------------------------------------------------
                // CASE 2: THE RANGE CONTAINS MULTIPLE ELEMENTS
                // -------------------------------------------------------

                else {

                    // Construct the range:
                    //
                    // Starting number -> Ending number
                    //
                    // Example:
                    // 1, 2, 3 becomes "1->3"

                    string current =
                        to_string(nums[j]) +
                        "->" +
                        to_string(nums[i - 1]);

                    // Add the completed range to our answer.
                    ans.push_back(current);
                }

                // -------------------------------------------------------
                // STEP 3: UPDATE THE STARTING INDEX
                // -------------------------------------------------------

                // The current range has ended.
                // The next range starts at index i.
                j = i;
            }
        }


        // ---------------------------------------------------------------
        // STEP 4: PROCESS THE FINAL RANGE
        // ---------------------------------------------------------------

        // The final range needs separate processing because the loop
        // cannot detect the end of a range without another element.

        // CASE 1: FINAL RANGE CONTAINS ONLY ONE ELEMENT.
        if (j == n - 1) {

            string st = to_string(nums[j]);

            ans.push_back(st);
        }

        // CASE 2: FINAL RANGE CONTAINS MULTIPLE ELEMENTS.
        else if (j < n - 1) {

            string st =
                to_string(nums[j]) +
                "->" +
                to_string(nums[n - 1]);

            ans.push_back(st);
        }


        // ---------------------------------------------------------------
        // STEP 5: RETURN THE RESULT
        // ---------------------------------------------------------------

        return ans;
    }
};


/*
===============================================================================
6. DETAILED DRY RUN
===============================================================================

INPUT:

nums = [0,1,2,4,5,7]

Initial values:

n = 6
j = 0
ans = []


ITERATION 1:
------------
i = 1

Compare:

nums[0] = 0
nums[1] = 1

Are they consecutive?

YES.

No range has ended.

j remains 0.


ITERATION 2:
------------
i = 2

Compare:

nums[1] = 1
nums[2] = 2

Are they consecutive?

YES.

No range has ended.

j remains 0.


ITERATION 3:
------------
i = 3

Compare:

nums[2] = 2
nums[3] = 4

Are they consecutive?

NO.

The first range has ended.

Starting index:

j = 0

Ending index:

i - 1 = 2

Check:

i - 1 == j

2 == 0

FALSE.

Therefore, this range contains multiple elements.

Construct:

"0->2"

Now:

ans = ["0->2"]

Update:

j = i

j = 3


ITERATION 4:
------------
i = 4

Compare:

nums[3] = 4
nums[4] = 5

Are they consecutive?

YES.

No range has ended.

j remains 3.


ITERATION 5:
------------
i = 5

Compare:

nums[4] = 5
nums[5] = 7

Are they consecutive?

NO.

The second range has ended.

Starting index:

j = 3

Ending index:

i - 1 = 4

Check:

i - 1 == j

4 == 3

FALSE.

Therefore, this range contains multiple elements.

Construct:

"4->5"

Now:

ans = ["0->2", "4->5"]

Update:

j = i

j = 5


FINAL RANGE:
------------
The for loop has finished.

Current value:

j = 5

n - 1 = 5

Check:

j == n - 1

TRUE.

Therefore, the final range contains only one element.

Add:

"7"

Final answer:

["0->2", "4->5", "7"]


===============================================================================
7. EDGE CASES
===============================================================================

EDGE CASE 1: EMPTY ARRAY
-----------------------

Input:

nums = []

Expected output:

[]

Explanation:

n = 0.

The for loop does not execute.

The final conditions are also false:

j == n - 1
0 == -1 -> false

j < n - 1
0 < -1 -> false

The answer remains empty.

No invalid array access occurs.


EDGE CASE 2: SINGLE ELEMENT
---------------------------

Input:

nums = [5]

Expected output:

["5"]

Explanation:

n = 1.

The for loop does not execute.

j = 0
n - 1 = 0

Therefore, j == n - 1 is true.

We add "5".


EDGE CASE 3: ALL ELEMENTS ARE CONSECUTIVE
-----------------------------------------

Input:

nums = [1,2,3,4,5]

Expected output:

["1->5"]

Explanation:

The loop never detects a break in consecutiveness.

Therefore, j remains 0.

The final range contains multiple elements.

We add:

"1->5"


EDGE CASE 4: NO CONSECUTIVE ELEMENTS
------------------------------------

Input:

nums = [1,3,5,7]

Expected output:

["1","3","5","7"]

Explanation:

Every adjacent pair is different by more than one.

Every element forms an independent range.

The final element is handled by the final check.


EDGE CASE 5: NEGATIVE NUMBERS
-----------------------------

Input:

nums = [-5,-4,-3,-1,0,2]

Expected output:

["-5->-3","-1->0","2"]

Explanation:

Negative numbers work exactly like positive numbers.

The only thing that matters is whether the difference between
two adjacent numbers is exactly one.


EDGE CASE 6: INTEGER BOUNDARY
-----------------------------

Input:

nums = [INT_MAX]

Expected output:

["2147483647"]

Explanation:

We use:

(long long)nums[i - 1] + 1

This prevents overflow during the consecutive-number comparison.

The comparison is only performed when the loop has a valid
previous and current index.


===============================================================================
8. ISSUES WE FACED AND HOW WE HANDLED THEM
===============================================================================

ISSUE 1: IDENTIFYING THE STARTING AND ENDING POSITIONS
------------------------------------------------------

We needed to know where every consecutive range starts and ends.

SOLUTION:

We used j to store the starting index.

We used i - 1 to identify the ending index whenever a break
in consecutiveness was detected.


ISSUE 2: SINGLE ELEMENT VS MULTIPLE ELEMENT RANGE
-------------------------------------------------

Not every range contains multiple numbers.

For example:

[1,2,3,5]

The first range contains three numbers.

The second range contains only one number.

SOLUTION:

We used:

if (i - 1 == j)

If true, we store only the number.

Otherwise, we construct a range using "->".


ISSUE 3: THE FINAL RANGE
------------------------

The loop cannot detect the final range through a comparison
with a next element because there is no next element.

SOLUTION:

We added a separate final-range check after the loop.


ISSUE 4: INTEGER OVERFLOW
------------------------

The original comparison:

nums[i - 1] + 1 != nums[i]

Can overflow if nums[i - 1] is INT_MAX.

SOLUTION:

We use:

(long long)nums[i - 1] + 1 != nums[i]

This makes the addition safe for the given integer input range.


===============================================================================
9. COMPLEXITY ANALYSIS
===============================================================================

TIME COMPLEXITY:
----------------

O(n), where n is the number of elements in the input array.

Why?

1. We traverse the array once using the for loop.
2. Every adjacent pair is checked once.
3. Every element belongs to exactly one summarized range.
4. Constructing the output strings requires work proportional
   to the total number of characters in the output.

Therefore, the overall time complexity is:

O(n)

SPACE COMPLEXITY:
-----------------

O(1) auxiliary space, excluding the output.

Why?

We only use a constant number of additional variables:

- n
- i
- j
- current
- st

We do not create another array or map.

However, the answer vector and its strings require memory
proportional to the output size.

If output memory is included, the space complexity is O(n).


===============================================================================
10. IMPORTANT INTERVIEW LESSONS
===============================================================================

LESSON 1:
---------

When an array is sorted, always look for opportunities to identify
consecutive sequences by comparing adjacent elements.

LESSON 2:
---------

A pointer can maintain the beginning of a range while another
pointer traverses the array.

LESSON 3:
---------

When processing ranges, always consider what happens when:

- A range ends in the middle of the array.
- A range reaches the end of the array.
- A range contains only one element.

LESSON 4:
---------

Never forget to handle the final range separately when your algorithm
detects range boundaries by looking at the next element.

LESSON 5:
---------

Always consider integer overflow when performing arithmetic
on integer values, even if the main algorithm is correct.


===============================================================================
                    END OF LEETCODE 228 NOTES
===============================================================================
*/
