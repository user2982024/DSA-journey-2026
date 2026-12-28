/*
===============================================================================
LEETCODE #977 — SQUARES OF A SORTED ARRAY
C++ REVISION NOTES | ARRAYS | TWO POINTERS | SORTED ARRAY
===============================================================================


1. PROBLEM STATEMENT
-------------------------------------------------------------------------------

You are given an integer array nums sorted in non-decreasing order.

Return an array containing the squares of every number, also sorted in
non-decreasing order.

Example 1:

    Input:
        nums = [-4, -1, 0, 3, 10]

    Output:
        [0, 1, 9, 16, 100]

    Explanation:

        Squares:

        -4 * -4 = 16
        -1 * -1 = 1
         0 *  0 = 0
         3 *  3 = 9
        10 * 10 = 100

        After sorting:

        [0, 1, 9, 16, 100]


Example 2:

    Input:
        nums = [-7, -3, 2, 3, 11]

    Output:
        [4, 9, 9, 49, 121]


2. UNDERSTANDING THE ACTUAL PROBLEM
-------------------------------------------------------------------------------

At first glance, this problem looks very simple.

We only need to:

    1. Square every element.
    2. Return the elements in sorted order.

However, there is an important observation.

The original array is already sorted.

For example:

    [-7, -3, 2, 3, 11]

After squaring:

    [49, 9, 4, 9, 121]

The resulting array is NOT sorted.

Why?

Because negative numbers behave differently when squared.

For example:

    (-7)^2 = 49
    (-3)^2 = 9
    (-1)^2 = 1

Although -7 is smaller than -3, its square is larger.

Therefore, simply squaring every element does not preserve the original
sorted order.

We need another way to construct the sorted answer.


3. YOUR FIRST APPROACH — SQUARING + SORTING
-------------------------------------------------------------------------------

Your first accepted implementation was:

    1. Traverse the entire array.
    2. Square every element.
    3. Sort the modified array.
    4. Return it.

YOUR FIRST IMPLEMENTATION:

    class Solution {
    public:
        vector<int> sortedSquares(vector<int>& nums) {
            int n = nums.size();

            for (int i = 0; i < n; i ++) {
                nums[i] *= nums[i];
            }

            sort(nums.begin(), nums.end());
            return nums;
        }
    };

STEP-BY-STEP EXAMPLE:

    Input:

        [-4, -1, 0, 3, 10]

STEP 1 — Square every element:

        [16, 1, 0, 9, 100]

STEP 2 — Sort the array:

        [0, 1, 9, 16, 100]

STEP 3 — Return the answer.

This approach is completely correct.

TIME COMPLEXITY:

    Squaring all elements:
        O(n)

    Sorting:
        O(n log n)

    Total:
        O(n log n)

SPACE COMPLEXITY:

    The squaring operation modifies the input array in place.

    The sorting implementation may use additional stack space.

    The overall auxiliary space depends on the sorting implementation.

IMPORTANT:

    This approach is correct, but it does not fully utilize the fact that
    the original array is already sorted.

    That observation leads us to a better solution.


4. THE IMPORTANT OBSERVATION
-------------------------------------------------------------------------------

Here is the most important concept in this problem:

    The largest square must come from either the first or last element.

Why?

Because the original array is sorted.

Consider:

    [-7, -3, 2, 3, 11]

The two endpoints are:

    Left  = -7
    Right = 11

Their absolute values are:

    abs(-7) = 7
    abs(11) = 11

Their squares are:

    (-7)^2 = 49
    11^2   = 121

The right endpoint produces the largest square.

Now consider:

    [-10, -5, -2, 1, 3]

Endpoints:

    Left  = -10
    Right = 3

Absolute values:

    abs(-10) = 10
    abs(3)   = 3

Squares:

    (-10)^2 = 100
    3^2     = 9

This time, the left endpoint produces the largest square.

GENERAL RULE:

    The largest absolute value in a sorted array must be at one of its
    endpoints.

Therefore:

    Compare the absolute values at both ends.

    The larger absolute value produces the largest square.

    Place that square at the END of the answer array.

This is the key to solving the problem in O(n).


5. RECOGNIZING THE TWO-POINTER PATTERN
-------------------------------------------------------------------------------

We can use two pointers:

    i = 0
    j = n - 1

Where:

    i points to the first element.
    j points to the last element.

We also need another pointer:

    k = n - 1

Where:

    k represents the position where we place the next largest square.

VISUAL REPRESENTATION:

    Original array:

       i                         j
       |                         |
       v                         v
      [-7, -3, 2, 3, 11]

    Answer array:

      [_, _, _, _, _]
                   ^
                   k

Our job:

    Compare nums[i] and nums[j] using their absolute values.

    Put the larger square at ans[k].

    Move the corresponding pointer inward.

    Decrease k.

Repeat until all elements have been processed.

WHY DO WE FILL FROM RIGHT TO LEFT?

Because we are finding the LARGEST remaining square first.

The largest value belongs at the last position of a sorted array.

Then we find the second largest and put it before the largest.

Eventually, the answer becomes sorted.


6. YOUR OPTIMIZED ACCEPTED IMPLEMENTATION
-------------------------------------------------------------------------------

This is your actual accepted solution.

I have preserved your implementation and added explanatory comments.

class Solution {
public:
    vector<int> sortedSquares(vector<int>& nums) {

        // Size of the original array.
        int n = nums.size();

        // Answer array with the same size as nums.
        vector<int> ans(n);

        // Left pointer.
        int i = 0;

        // Right pointer.
        int j = n - 1;

        // We fill the answer array from right to left.
        int k = n - 1;

        // Continue until all original elements are processed.
        while (i <= j) {

            // Compare absolute values at both endpoints.
            if (abs(nums[i]) >= abs(nums[j])) {

                // Left endpoint has the larger absolute value.
                // Its square is the largest remaining square.
                ans[k] = nums[i];

                // Move the left pointer forward.
                i ++;

                // Move the answer position backward.
                k --;
            }

            else if (abs(nums[i]) < abs(nums[j])) {

                // Right endpoint has the larger absolute value.
                // Its square belongs at the current answer position.
                ans[k] = nums[j];

                // Move the right pointer backward.
                j --;

                // Move the answer position backward.
                k --;
            }
        }

        // Every element has been placed in descending order of its
        // original absolute-value comparison.
        //
        // Now square every element in the answer array.
        for (int it = 0; it < ans.size(); it ++) {
            ans[it] *= ans[it];
        }

        // Return the sorted squares.
        return ans;
    }
};


7. EXPLANATION OF EVERY IMPORTANT VARIABLE
-------------------------------------------------------------------------------

A. int n = nums.size();

Stores the total number of elements.

Example:

    nums = [-4, -1, 0, 3, 10]

    n = 5


B. vector<int> ans(n);

Creates an answer array of the same size.

Initially:

    ans = [0, 0, 0, 0, 0]

We will fill every position.

We use a separate array because we need the original values available
while comparing the two endpoints.


C. int i = 0;

The left pointer.

Initially points to:

    nums[0]


D. int j = n - 1;

The right pointer.

Initially points to:

    nums[n - 1]


E. int k = n - 1;

The answer pointer.

It starts at the final index because we place the largest square first.

IMPORTANT:

    i and j work on the original array.

    k works on the answer array.


F. while (i <= j)

Continues while there are still unprocessed elements.

Why <= instead of <?

Because the pointers can meet at the same element.

That final element must also be processed.


G. abs(nums[i]) >= abs(nums[j])

Compares the absolute values of both endpoints.

Why absolute values?

Because squaring a negative number makes it positive.

For example:

    abs(-8) = 8

    (-8) * (-8) = 64

We compare absolute values to determine which square is larger.


H. ans[k] = nums[i];

Places the selected original value at the answer position.

Notice:

    We do not square immediately in your implementation.

    We square the entire answer array afterward.


I. i ++ and j --

Move the corresponding pointer inward after processing an element.


J. k --

Moves the answer pointer one position to the left.

We have placed one of the largest remaining elements.


8. COMPLETE DRY RUN — EXAMPLE 1
-------------------------------------------------------------------------------

Input:

    nums = [-4, -1, 0, 3, 10]

Initial values:

    i = 0
    j = 4
    k = 4

    ans = [_, _, _, _, _]


ITERATION 1:

    Current array:

        [-4, -1, 0, 3, 10]
         ^
         i

                            ^
                            j

    Compare:

        abs(nums[i]) = abs(-4) = 4
        abs(nums[j]) = abs(10) = 10

    4 < 10

    Right endpoint is larger.

    Execute:

        ans[4] = nums[4]

    Answer:

        [_, _, _, _, 10]

    Update:

        j = 3
        k = 3


ITERATION 2:

    Current pointers:

        i = 0
        j = 3
        k = 3

    Compare:

        abs(-4) = 4
        abs(3)  = 3

    4 >= 3

    Left endpoint is larger.

    Execute:

        ans[3] = nums[0]

    Answer:

        [_, _, _, -4, 10]

    Update:

        i = 1
        k = 2


ITERATION 3:

    Current pointers:

        i = 1
        j = 3
        k = 2

    Compare:

        abs(-1) = 1
        abs(3)  = 3

    1 < 3

    Right endpoint is larger.

    Execute:

        ans[2] = nums[3]

    Answer:

        [_, _, 3, -4, 10]

    Update:

        j = 2
        k = 1


ITERATION 4:

    Current pointers:

        i = 1
        j = 2
        k = 1

    Compare:

        abs(-1) = 1
        abs(0)  = 0

    1 >= 0

    Left endpoint is larger.

    Execute:

        ans[1] = nums[1]

    Answer:

        [_, -1, 3, -4, 10]

    Update:

        i = 2
        k = 0


ITERATION 5:

    Current pointers:

        i = 2
        j = 2
        k = 0

    Both pointers point to the same element.

    Compare:

        abs(0) >= abs(0)

    TRUE.

    Execute:

        ans[0] = nums[2]

    Answer:

        [0, -1, 3, -4, 10]

    Update:

        i = 3
        k = -1


The loop terminates because:

    i > j


Now we square every element:

    [0, -1, 3, -4, 10]

After squaring:

    [0, 1, 9, 16, 100]

FINAL ANSWER:

    [0, 1, 9, 16, 100]


9. COMPLETE DRY RUN — EXAMPLE 2
-------------------------------------------------------------------------------

Input:

    nums = [-10, -5, -2, 1, 3]

Initial:

    i = 0
    j = 4
    k = 4

    ans = [_, _, _, _, _]


ITERATION 1:

    abs(-10) = 10
    abs(3)   = 3

    Left is larger.

    ans[4] = -10

    ans = [_, _, _, _, -10]

    i = 1
    k = 3


ITERATION 2:

    abs(-5) = 5
    abs(3)  = 3

    Left is larger.

    ans[3] = -5

    ans = [_, _, _, -5, -10]

    i = 2
    k = 2


ITERATION 3:

    abs(-2) = 2
    abs(3)  = 3

    Right is larger.

    ans[2] = 3

    ans = [_, _, 3, -5, -10]

    j = 3
    k = 1


ITERATION 4:

    abs(-2) = 2
    abs(1)  = 1

    Left is larger.

    ans[1] = -2

    ans = [_, -2, 3, -5, -10]

    i = 3
    k = 0


ITERATION 5:

    abs(1) = 1
    abs(1) = 1

    Both pointers meet.

    ans[0] = 1

    ans = [1, -2, 3, -5, -10]


Square everything:

    [1, 4, 9, 25, 100]

FINAL ANSWER:

    [1, 4, 9, 25, 100]


10. DRY RUN TABLE
-------------------------------------------------------------------------------

Example:

    nums = [-4, -1, 0, 3, 10]

| Iteration | Left value | Right value | Selected | Answer index |
|---|---:|---:|---:|---:|
| 1 | -4 | 10 | 10 | 4 |
| 2 | -4 | 3 | -4 | 3 |
| 3 | -1 | 3 | 3 | 2 |
| 4 | -1 | 0 | -1 | 1 |
| 5 | 0 | 0 | 0 | 0 |

Before squaring:

    [0, -1, 3, -4, 10]

After squaring:

    [0, 1, 9, 16, 100]


11. WHY DOES THIS ALGORITHM WORK?
-------------------------------------------------------------------------------

This is the most important reasoning behind the optimized solution.

We know:

    nums is sorted in non-decreasing order.

For example:

    [-8, -5, -2, 1, 4, 9]

The largest absolute value must be at one of the endpoints.

Why?

Because:

    -8 is the smallest value.
     9 is the largest value.

Every element between them lies within this range.

Therefore, no middle element can have an absolute value greater than
both endpoints.

This means:

    max(abs(nums[i]), abs(nums[j]))

gives us the largest absolute value among all unprocessed elements.

Its square is therefore the largest remaining square.

We place it at the last available position in ans.

Then we remove that element from consideration by moving its pointer.

We repeat this process.

Eventually:

    The largest square goes to the last index.
    The second largest square goes to the second-last index.
    The third largest square goes to the third-last index.

And so on.

As a result, the answer array is filled in ascending order after
all selected values are squared.


12. LOOP INVARIANTS
-------------------------------------------------------------------------------

A loop invariant is a condition that remains true throughout the execution
of the algorithm.

INVARIANT 1 — UNPROCESSED RANGE

    All unprocessed elements are between i and j.

    nums[0 ... i-1] have already been processed.

    nums[j+1 ... n-1] have already been processed.


INVARIANT 2 — ANSWER SUFFIX

    The positions from k+1 to n-1 contain the largest squares
    already selected, in their correct final positions after squaring.


INVARIANT 3 — POINTER MOVEMENT

    Every iteration processes exactly one element.

    If the left endpoint is selected, i increases.

    Otherwise, j decreases.

    In both cases, k decreases.


INVARIANT 4 — NO ELEMENT IS PROCESSED TWICE

    Every original element is selected exactly once.

    The pointers move inward and never move backward.


13. CORRECTNESS PROOF
-------------------------------------------------------------------------------

We want to prove that the algorithm returns all squared elements in
non-decreasing order.

BASE CASE:

    Initially, no element has been processed.

    The answer array is empty in terms of assigned positions.

    The invariants hold.

INDUCTIVE STEP:

    Assume the algorithm has correctly placed the largest squares selected
    so far into the suffix of ans.

    The remaining elements are between i and j.

    Since nums is sorted, the largest absolute value among the remaining
    elements must be at one of these two endpoints.

    The algorithm compares their absolute values and selects the larger.

    Its square is the largest remaining square.

    The algorithm places this value at ans[k], which is the last unfilled
    position.

    Therefore, the selected element is placed in its correct final position.

    The corresponding pointer moves inward and k decreases.

    The invariants remain true.

TERMINATION:

    The loop terminates when i > j.

    At that point, every element has been processed exactly once.

    Every square has been placed in its correct position.

    Squaring the stored values produces the sorted squared array.

Therefore, the algorithm is correct.


14. TIME COMPLEXITY
-------------------------------------------------------------------------------

Let n be the number of elements.

A. Creating the answer array:

    vector<int> ans(n);

    O(n) initialization.


B. Two-pointer loop:

    while (i <= j)

    Every iteration processes exactly one element.

    There are exactly n elements.

    Therefore:

        O(n)


C. Squaring the answer array:

    for (int it = 0; it < ans.size(); it ++)

    Visits every element once.

    Therefore:

        O(n)


TOTAL:

    O(n) + O(n) + O(n)

    O(3n)

    O(n)


FINAL TIME COMPLEXITY:

    O(n)


15. SPACE COMPLEXITY
-------------------------------------------------------------------------------

We create:

    vector<int> ans(n);

This answer array stores n elements.

Therefore:

    Auxiliary space = O(n)

The two-pointer variables:

    i, j, k, it

Each uses constant space.

    O(1)

FINAL SPACE COMPLEXITY:

    O(n)

IMPORTANT:

    The algorithm uses an additional answer array.

    Therefore, it is not an O(1) auxiliary-space solution.


16. COMPARISON — YOUR TWO APPROACHES
-------------------------------------------------------------------------------

| Feature | First approach | Optimized approach |
|---|---|---|
| Technique | Squaring + sorting | Two pointers |
| Time | O(n log n) | O(n) |
| Extra answer array | No | Yes |
| Uses sorted input | Not fully | Yes |
| Sorting operation | Required | Not required |
| Accepted | Yes | Yes |

The optimized approach reduces the time complexity from:

    O(n log n)

to:

    O(n)


17. IMPORTANT EDGE CASES
-------------------------------------------------------------------------------

CASE 1 — All positive numbers

    Input:
        [1, 2, 3, 4]

    Output:
        [1, 4, 9, 16]

    The right endpoint always has the largest absolute value.


CASE 2 — All negative numbers

    Input:
        [-7, -5, -3, -1]

    Output:
        [1, 9, 25, 49]

    The left endpoint has the largest absolute value.


CASE 3 — Negative and positive numbers

    Input:
        [-4, -1, 0, 3, 10]

    Output:
        [0, 1, 9, 16, 100]


CASE 4 — Equal absolute values

    Input:
        [-5, 5]

    Output:
        [25, 25]

    Your >= condition selects the left element when both absolute values
    are equal.

    This is completely fine because their squares are equal.


CASE 5 — Single element

    Input:
        [-8]

    Output:
        [64]

    Initially:

        i = 0
        j = 0

    The condition i <= j is true.

    The single element is processed.


CASE 6 — All zeros

    Input:
        [0, 0, 0]

    Output:
        [0, 0, 0]


CASE 7 — Two elements

    Input:
        [-3, 2]

    Output:
        [4, 9]


18. COMMON MISTAKES
-------------------------------------------------------------------------------

MISTAKE 1 — Comparing actual values instead of absolute values

Incorrect idea:

    if (nums[i] > nums[j])

Why wrong?

    [-10, 2]

    -10 is smaller than 2.

    But:

        (-10)^2 = 100
        2^2 = 4

    The left element produces the larger square.

Correct:

    Compare abs(nums[i]) and abs(nums[j]).


MISTAKE 2 — Filling the answer from left to right

Why wrong?

    We identify the largest remaining square first.

    The largest value belongs at the end.

Correct:

    Start k at n - 1 and move backward.


MISTAKE 3 — Forgetting to move k

Why wrong?

    We would repeatedly overwrite the same answer position.

Correct:

    Decrease k after every processed element.


MISTAKE 4 — Moving the wrong pointer

If the left absolute value is larger:

    Move i forward.

If the right absolute value is larger:

    Move j backward.


MISTAKE 5 — Using i < j instead of i <= j

Why wrong?

    The final element would not be processed when both pointers meet.

Correct:

    while (i <= j)


MISTAKE 6 — Forgetting that negative numbers become positive

For example:

    -6 * -6 = 36

This is why absolute-value comparison is necessary.


MISTAKE 7 — Squaring before comparing endpoints

If we overwrite nums[i] or nums[j] before all comparisons are finished,
we can lose the original values needed for the two-pointer decisions.

Your implementation avoids this by storing selected values in ans first.


19. A SMALL OPTIONAL OPTIMIZATION
-------------------------------------------------------------------------------

Your accepted implementation has two stages:

    1. Select values and store them in ans.
    2. Square every value in ans.

We can combine these stages.

Instead of:

    ans[k] = nums[i];

We can write:

    ans[k] = nums[i] * nums[i];

And instead of:

    ans[k] = nums[j];

We can write:

    ans[k] = nums[j] * nums[j];

This means we no longer need the final loop that squares the answer array.

An alternative implementation:

class Solution {
public:
    vector<int> sortedSquares(vector<int>& nums) {
        int n = nums.size();

        vector<int> ans(n);

        int i = 0;
        int j = n - 1;
        int k = n - 1;

        while (i <= j) {
            if (abs(nums[i]) >= abs(nums[j])) {
                ans[k] = nums[i] * nums[i];
                i ++;
            }
            else {
                ans[k] = nums[j] * nums[j];
                j --;
            }

            k --;
        }

        return ans;
    }
};

Complexity remains:

    Time: O(n)
    Space: O(n)

IMPORTANT:

    This is an optional refinement.

    Your original accepted solution is already correct and optimal
    in asymptotic time complexity.

    You do not need to change your original revision code.


20. INTERVIEW-READY EXPLANATION
-------------------------------------------------------------------------------

If an interviewer asks you to explain your optimized approach, you can say:

"I am given a sorted array, but squaring its elements does not necessarily
preserve the sorted order because negative numbers can have large squares.

Instead of squaring everything and sorting again, I use two pointers at
the beginning and end of the array.

Since the array is sorted, the largest absolute value among the remaining
elements must be at one of these two endpoints.

I compare their absolute values and place the larger square at the last
available position of the answer array.

Then I move the corresponding pointer inward and move the answer pointer
backward.

I repeat this until all elements have been processed.

This allows me to construct the sorted answer in O(n) time using O(n)
additional space."


21. INTERVIEW FOLLOW-UP QUESTIONS
-------------------------------------------------------------------------------

Q1. Why do we use two pointers?

A. Because the largest absolute value in a sorted array must be at one
   of its endpoints.

Q2. Why do we compare absolute values?

A. Because a negative number can produce a larger square than a positive
   number even when its actual value is smaller.

Q3. Why do we fill the answer array from right to left?

A. We identify the largest remaining square first, so it belongs at
   the last available position.

Q4. Why do we need an additional answer array?

A. We need to preserve the original values while comparing the endpoints
   and construct the sorted answer separately.

Q5. What happens if both absolute values are equal?

A. Either endpoint can be selected because both produce the same square.

Q6. Why is the loop condition i <= j?

A. Because the two pointers can meet at the final unprocessed element.

Q7. What is the time complexity of your optimized approach?

A. O(n), because each element is processed exactly once.

Q8. What is the space complexity?

A. O(n), because we create an additional answer array.

Q9. Could you solve this without sorting?

A. Yes. The two-pointer approach constructs the sorted result directly.

Q10. Why is sorting not necessary?

A. The original sorted order provides enough information to identify
    the largest remaining absolute value from the endpoints.

Q11. What is the difference between the first and second approaches?

A. The first approach squares and sorts in O(n log n), while the
   optimized approach uses two pointers in O(n).

Q12. Can this approach work on an unsorted array?

A. Not directly. The endpoint observation depends on the original array
   being sorted.


22. RELATED DSA PATTERNS
-------------------------------------------------------------------------------

This problem reinforces several important concepts:

    1. Two Pointers
    2. Sorted Array Processing
    3. In-place Traversal of Input
    4. Constructing an Answer from Right to Left
    5. Absolute Value Comparison
    6. Optimization from Sorting to Linear Time

Related problem-solving ideas:

    - Finding two largest or smallest values using endpoints.
    - Merging sorted arrays.
    - Two-pointer partitioning.
    - Building a result in reverse order.
    - Exploiting sorted input to avoid unnecessary sorting.

The most important pattern here is:

    SORTED INPUT + LARGEST ELEMENT AT ENDPOINTS
    = TWO-POINTER APPROACH


23. WHAT YOU LEARNED FROM THIS PROBLEM
-------------------------------------------------------------------------------

There are several important takeaways.

1. A correct solution is not necessarily the most efficient solution.

   Your first approach was correct, but it used sorting.

2. Always examine the input constraints and properties.

   The array was already sorted. That information was valuable.

3. Think about extreme values.

   The largest square comes from the largest absolute value.

4. Use two pointers when the structure of the sorted input allows it.

5. Construct the answer in the direction that makes the problem easier.

   Here, filling from right to left simplified the algorithm.

6. Understand WHY an optimization works.

   Memorizing the two-pointer code is less useful than understanding
   why the endpoints contain the largest absolute value.

MOST IMPORTANT LESSON:

    Before applying sorting, ask yourself:

    "Can I use the existing sorted order to solve this problem
     without sorting again?"


24. REVISION CHECKLIST
-------------------------------------------------------------------------------

Before considering this problem fully revised, make sure you can answer:

[ ] Why does squaring a sorted array destroy its sorted order?

[ ] Why can a negative number produce a larger square?

[ ] Why must the largest absolute value be at an endpoint?

[ ] Why do we use two pointers?

[ ] What are i, j, and k responsible for?

[ ] Why does k start at n - 1?

[ ] Why do we fill the answer from right to left?

[ ] Why do we use abs()?

[ ] Why is the loop condition i <= j?

[ ] Why do we need an answer array?

[ ] How does the optimized solution achieve O(n)?

[ ] What is the space complexity?

[ ] How does the optimized solution improve on sorting?


25. FINAL SUMMARY
-------------------------------------------------------------------------------

PROBLEM:

    LeetCode #977 — Squares of a Sorted Array

INITIAL APPROACH:

    Square every element.
    Sort the resulting array.

    Time: O(n log n)

OPTIMIZED APPROACH:

    Two pointers.
    Compare absolute values at both endpoints.
    Place the larger square at the end of the answer.
    Move the corresponding pointer inward.

DATA STRUCTURES:

    vector<int>

POINTERS:

    i = left pointer
    j = right pointer
    k = answer pointer

LOOP:

    while (i <= j)

TIME COMPLEXITY:

    O(n)

SPACE COMPLEXITY:

    O(n)

MOST IMPORTANT OBSERVATION:

    The largest absolute value in a sorted array must be at one
    of its endpoints.

FINAL TAKEAWAY:

    Do not sort an array again when its existing sorted structure
    can help you construct the answer directly.

===============================================================================
END OF REVISION DOCUMENT
===============================================================================
*/