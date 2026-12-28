
/*
===============================================================================
                 LEETCODE #977 — SQUARES OF A SORTED ARRAY
===============================================================================

TOPIC:
    Arrays

DSA PATTERN:
    Two Pointers
    Opposite Direction Pointers
    Constructing a Sorted Array
    Exploiting Input Properties

DIFFICULTY:
    Easy

APPROACH:
    Compare absolute values at both ends of the sorted input array.
    Place the larger value at the end of the answer array.
    Square the answer elements after filling the array.

TIME COMPLEXITY:
    O(n)

AUXILIARY SPACE COMPLEXITY:
    O(n)

IMPORTANT:
    The O(n) auxiliary space is required by the output vector ans.

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

You are given an integer array nums sorted in non-decreasing order.

Your task is to return an array containing the squares of every element,
also sorted in non-decreasing order.

In other words:

    1. Square every element.
    2. Arrange the squared values in ascending order.
    3. Return the resulting array.

Example 1:

Input:

    nums = [-4, -1, 0, 3, 10]

Output:

    [0, 1, 9, 16, 100]

Explanation:

    Original array:

        [-4, -1, 0, 3, 10]

    After squaring:

        [16, 1, 0, 9, 100]

    After sorting:

        [0, 1, 9, 16, 100]

Example 2:

Input:

    nums = [-7, -3, 2, 3, 11]

Output:

    [4, 9, 9, 49, 121]

Explanation:

    After squaring:

        [49, 9, 4, 9, 121]

    Sorted result:

        [4, 9, 9, 49, 121]

IMPORTANT REQUIREMENT:

The final array must be sorted in non-decreasing order.

The input array is already sorted, but squaring its elements does not
necessarily preserve that order.

===============================================================================
2. THE FIRST APPROACH — SQUARE AND SORT
===============================================================================

Before understanding your optimized solution, let's understand the
straightforward approach.

Suppose:

    nums = [-4, -1, 0, 3, 10]

STEP 1:

Square every element.

    [-4, -1, 0, 3, 10]

becomes:

    [16, 1, 0, 9, 100]

STEP 2:

Sort the resulting array.

    [0, 1, 9, 16, 100]

This approach is simple and correct.

Example implementation:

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

COMPLEXITY:

    Squaring every element: O(n)

    Sorting the array:      O(n log n)

    Overall time:           O(n log n)

This solution works, but we can do better.

The important question is:

    Can we use the fact that the original array is already sorted?

YES!

That observation leads us to the two-pointer solution.

===============================================================================
3. THE KEY OBSERVATION — WHY TWO POINTERS WORK
===============================================================================

Consider this sorted array:

    [-4, -1, 0, 3, 10]

Notice something:

The negative values are arranged from the most negative to the least
negative.

The positive values are arranged from the smallest to the largest.

But when we square negative values, their magnitudes become positive.

For example:

    -4 * -4 = 16
    -1 * -1 = 1

Notice that:

    -4 < -1

but:

    16 > 1

Therefore, squaring negative numbers reverses their relative magnitude.

This is why simply squaring the elements does not produce a sorted array.

NOW THE IMPORTANT OBSERVATION:

The largest square must come from either:

    1. The leftmost element.
    2. The rightmost element.

Why?

Because the original array is sorted.

The leftmost element has the smallest numerical value.

The rightmost element has the largest numerical value.

The largest absolute value must be at one of these two endpoints.

For example:

    nums = [-7, -3, 2, 3, 11]

Absolute values:

    [7, 3, 2, 3, 11]

The largest absolute value is 11, at the right end.

Its square is:

    11 * 11 = 121

Another example:

    nums = [-10, -5, -2, 3, 4]

Absolute values:

    [10, 5, 2, 3, 4]

The largest absolute value is 10, at the left end.

Its square is:

    10 * 10 = 100

Therefore, we do not need to search the entire array for the largest
square.

We only compare the two endpoints.

THIS IS THE FOUNDATION OF YOUR OPTIMIZED SOLUTION.

===============================================================================
4. THE THREE POINTERS
===============================================================================

Your solution uses three pointers:

    i = Left pointer
    j = Right pointer
    k = Result pointer

Let's understand each one.

-------------------------------------------------------------------------------
POINTER i — LEFT POINTER
-------------------------------------------------------------------------------

    int i = 0;

Starts at the beginning of nums.

It represents the leftmost element that has not yet been processed.

It moves toward the right:

    i++;

-------------------------------------------------------------------------------
POINTER j — RIGHT POINTER
-------------------------------------------------------------------------------

    int j = n - 1;

Starts at the end of nums.

It represents the rightmost element that has not yet been processed.

It moves toward the left:

    j--;

-------------------------------------------------------------------------------
POINTER k — RESULT POINTER
-------------------------------------------------------------------------------

    int k = n - 1;

Starts at the last index of the answer vector.

It represents the position where the next largest square should be placed.

It moves backward:

    k--;

WHY DO WE START k FROM THE END?

Because we are finding the largest square first.

The largest value belongs at the last position in an ascending array.

The second-largest belongs at the second-last position.

The third-largest belongs at the third-last position.

Therefore, we fill the answer array from RIGHT TO LEFT.

===============================================================================
5. YOUR ACCEPTED SOLUTION
===============================================================================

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
                ans[k] = nums[i];
                i ++;
                k --;
            }

            else if (abs(nums[i]) < abs(nums[j])) {
                ans[k] = nums[j];
                j --;
                k --;
            }
        }

        for (int it = 0; it < ans.size(); it ++) {
            ans[it] *= ans[it];
        }

        return ans;
    }
};

This is your original accepted implementation.

Notice that you are storing the original number first and squaring the
answer array afterward.

That is perfectly valid.

Let's understand each part.

-------------------------------------------------------------------------------
PART 1 — GET THE ARRAY SIZE
-------------------------------------------------------------------------------

    int n = nums.size();

Stores the number of elements in the input array.

-------------------------------------------------------------------------------
PART 2 — CREATE THE RESULT VECTOR
-------------------------------------------------------------------------------

    vector<int> ans(n);

Creates a vector of size n.

It will store the final sorted squares.

For example, if:

    nums = [-4, -1, 0, 3, 10]

Then:

    n = 5

And:

    ans = [0, 0, 0, 0, 0]

The vector has five positions available.

-------------------------------------------------------------------------------
PART 3 — INITIALIZE THE POINTERS
-------------------------------------------------------------------------------

    int i = 0;
    int j = n - 1;
    int k = n - 1;

For an array of size 5:

    i = 0
    j = 4
    k = 4

Visual representation:

    nums:

    [-4, -1, 0, 3, 10]
      ^             ^
      i             j

    ans:

    [_, _, _, _, _]
                  ^
                  k

We compare the two ends of nums and place the larger absolute value
at position k in ans.

-------------------------------------------------------------------------------
PART 4 — THE WHILE LOOP
-------------------------------------------------------------------------------

    while (i <= j)

Continue until all input elements have been processed.

Why i <= j?

Because the pointers start at opposite ends and move toward each other.

When they cross:

    i > j

there are no remaining elements.

The condition also correctly handles the case where both pointers meet
at the same remaining element:

    i == j

That final element still needs to be processed.

-------------------------------------------------------------------------------
PART 5 — COMPARE ABSOLUTE VALUES
-------------------------------------------------------------------------------

    if (abs(nums[i]) >= abs(nums[j]))

This is the heart of the algorithm.

We compare the absolute values, not the original signed values.

Why?

Because we care about which element produces the larger square.

For example:

    nums[i] = -7
    nums[j] = 4

Numerical comparison:

    -7 < 4

But after squaring:

    (-7) * (-7) = 49
    4 * 4 = 16

The left element produces the larger square.

Therefore, we compare:

    abs(-7) = 7
    abs(4) = 4

The left element wins.

If the left absolute value is greater than or equal to the right absolute
value, we take the left element.

-------------------------------------------------------------------------------
PART 6 — PLACE THE LEFT ELEMENT
-------------------------------------------------------------------------------

    ans[k] = nums[i];

Store the original number at the current result position.

Then:

    i ++;

Move the left pointer forward because that element has been processed.

Finally:

    k --;

Move the result pointer backward because we have filled one position.

-------------------------------------------------------------------------------
PART 7 — PLACE THE RIGHT ELEMENT
-------------------------------------------------------------------------------

Your second condition is:

    else if (abs(nums[i]) < abs(nums[j]))

If the left absolute value is smaller, the right element produces the
larger square.

Therefore:

    ans[k] = nums[j];

Then:

    j --;
    k --;

The right element has been processed, and the next result position is
one place to the left.

IMPORTANT:

Your else-if condition is correct because it is the exact opposite of
the first condition.

You could use a simple else here as an optional simplification.

Your original implementation is already correct.

-------------------------------------------------------------------------------
PART 8 — SQUARE THE ANSWER ARRAY
-------------------------------------------------------------------------------

After the while loop:

    for (int it = 0; it < ans.size(); it ++) {
        ans[it] *= ans[it];
    }

At this point, ans contains the original numbers arranged in
non-increasing order of absolute value.

Squaring them produces the final ascending order.

Why?

Because we placed the largest absolute value first at the rightmost
position, then the next largest at the position before it, and so on.

Squaring does not change that ordering by absolute magnitude.

For example:

    Before squaring:

        [-10, 5, -3, 2]

    After squaring:

        [100, 25, 9, 4]

Wait — this is the order in which the original numbers were selected
from largest absolute value to smallest.

Your actual answer vector is filled from right to left, so its contents
before squaring look like:

        [2, -3, 5, -10]

    After squaring:

        [4, 9, 25, 100]

This is the required ascending order.

===============================================================================
6. DETAILED DRY RUN — EXAMPLE 1
===============================================================================

INPUT:

    nums = [-4, -1, 0, 3, 10]

Initially:

    n = 5

    i = 0
    j = 4
    k = 4

    ans = [_, _, _, _, _]

Let's execute the algorithm carefully.

-------------------------------------------------------------------------------
ITERATION 1
-------------------------------------------------------------------------------

Current pointers:

    i = 0
    j = 4
    k = 4

Current values:

    nums[i] = -4
    nums[j] = 10

Absolute values:

    abs(-4) = 4
    abs(10) = 10

Comparison:

    4 >= 10 ? FALSE

Therefore, execute the else-if branch.

    ans[4] = nums[4];

    ans[4] = 10;

Answer vector:

    [_, _, _, _, 10]

Move pointers:

    j--;
    k--;

New positions:

    i = 0
    j = 3
    k = 3

Why did we choose 10?

Because its absolute value is greater, so its square is the largest
remaining square.

-------------------------------------------------------------------------------
ITERATION 2
-------------------------------------------------------------------------------

Current pointers:

    i = 0
    j = 3
    k = 3

Current values:

    nums[i] = -4
    nums[j] = 3

Absolute values:

    abs(-4) = 4
    abs(3) = 3

Comparison:

    4 >= 3 ? TRUE

Execute the first branch.

    ans[3] = nums[0];

    ans[3] = -4;

Answer vector:

    [_, _, _, -4, 10]

Move pointers:

    i++;
    k--;

New positions:

    i = 1
    j = 3
    k = 2

Why did we choose -4?

Because its absolute value is greater, so its square is greater.

-------------------------------------------------------------------------------
ITERATION 3
-------------------------------------------------------------------------------

Current pointers:

    i = 1
    j = 3
    k = 2

Current values:

    nums[i] = -1
    nums[j] = 3

Absolute values:

    abs(-1) = 1
    abs(3) = 3

Comparison:

    1 >= 3 ? FALSE

Execute the else-if branch.

    ans[2] = nums[3];

    ans[2] = 3;

Answer vector:

    [_, _, 3, -4, 10]

Move pointers:

    j--;
    k--;

New positions:

    i = 1
    j = 2
    k = 1

-------------------------------------------------------------------------------
ITERATION 4
-------------------------------------------------------------------------------

Current pointers:

    i = 1
    j = 2
    k = 1

Current values:

    nums[i] = -1
    nums[j] = 0

Absolute values:

    abs(-1) = 1
    abs(0) = 0

Comparison:

    1 >= 0 ? TRUE

Execute the first branch.

    ans[1] = nums[1];

    ans[1] = -1;

Answer vector:

    [_, -1, 3, -4, 10]

Move pointers:

    i++;
    k--;

New positions:

    i = 2
    j = 2
    k = 0

-------------------------------------------------------------------------------
ITERATION 5
-------------------------------------------------------------------------------

Current pointers:

    i = 2
    j = 2
    k = 0

Current values:

    nums[i] = 0
    nums[j] = 0

Absolute values:

    abs(0) = 0
    abs(0) = 0

Comparison:

    0 >= 0 ? TRUE

Execute the first branch.

    ans[0] = nums[2];

    ans[0] = 0;

Answer vector:

    [0, -1, 3, -4, 10]

Move pointers:

    i++;
    k--;

New positions:

    i = 3
    j = 2
    k = -1

Now:

    i > j

The while loop terminates.

-------------------------------------------------------------------------------
AFTER THE WHILE LOOP
-------------------------------------------------------------------------------

The answer vector currently contains:

    [0, -1, 3, -4, 10]

Notice:

The elements are arranged according to increasing absolute value.

But they have not been squared yet.

Now execute:

    for (int it = 0; it < ans.size(); it ++) {
        ans[it] *= ans[it];
    }

Element by element:

    ans[0] = 0 * 0 = 0

    ans[1] = -1 * -1 = 1

    ans[2] = 3 * 3 = 9

    ans[3] = -4 * -4 = 16

    ans[4] = 10 * 10 = 100

FINAL ANSWER:

    [0, 1, 9, 16, 100]

Correct!

===============================================================================
7. COMPLETE DRY RUN TABLE
===============================================================================

INPUT:

    [-4, -1, 0, 3, 10]

+-------+-------+-------+-----------+-----------+----------------------+
|   i   |   j   |   k   | abs(nums[i]) | abs(nums[j]) | Selected element |
+-------+-------+-------+--------------+--------------+------------------+
|   0   |   4   |   4   |      4       |     10       |       10         |
|   0   |   3   |   3   |      4       |      3       |       -4         |
|   1   |   3   |   2   |      1       |      3       |        3         |
|   1   |   2   |   1   |      1       |      0       |       -1         |
|   2   |   2   |   0   |      0       |      0       |        0         |
+-------+-------+-------+--------------+--------------+------------------+

Before squaring:

    [0, -1, 3, -4, 10]

After squaring:

    [0, 1, 9, 16, 100]

===============================================================================
8. DETAILED DRY RUN — EXAMPLE 2
===============================================================================

INPUT:

    nums = [-7, -3, 2, 3, 11]

Initially:

    i = 0
    j = 4
    k = 4

    ans = [_, _, _, _, _]

ITERATION 1:

    abs(-7) = 7
    abs(11) = 11

Right is larger.

    ans[4] = 11

    j = 3
    k = 3

ans:

    [_, _, _, _, 11]

ITERATION 2:

    abs(-7) = 7
    abs(3) = 3

Left is larger.

    ans[3] = -7

    i = 1
    k = 2

ans:

    [_, _, _, -7, 11]

ITERATION 3:

    abs(-3) = 3
    abs(3) = 3

Both absolute values are equal.

Your condition uses >=, so the left element is selected.

    ans[2] = -3

    i = 2
    k = 1

ans:

    [_, _, -3, -7, 11]

ITERATION 4:

    abs(2) = 2
    abs(3) = 3

Right is larger.

    ans[1] = 3

    j = 2
    k = 0

ans:

    [_, 3, -3, -7, 11]

ITERATION 5:

    i = 2
    j = 2

Both pointers refer to the same element:

    nums[2] = 2

    ans[0] = 2

    i = 3
    k = -1

The loop terminates.

BEFORE SQUARING:

    [2, 3, -3, -7, 11]

AFTER SQUARING:

    [4, 9, 9, 49, 121]

FINAL ANSWER:

    [4, 9, 9, 49, 121]

===============================================================================
9. UNDERSTANDING THE EQUAL ABSOLUTE VALUE CASE
===============================================================================

Your first condition is:

    if (abs(nums[i]) >= abs(nums[j]))

Notice the >= operator.

Why not just > ?

Because both endpoints can have equal absolute values.

For example:

    nums = [-5, -2, 2, 4]

At some point:

    nums[i] = -2
    nums[j] = 2

Their absolute values are equal:

    abs(-2) = 2
    abs(2) = 2

Both produce the same square:

    4

Your condition:

    abs(nums[i]) >= abs(nums[j])

evaluates to TRUE.

Therefore, you choose the left element.

This is perfectly correct.

The right element would also produce the same squared value.

The important thing is that you place exactly one of them and move the
corresponding pointer.

The other one remains available for the next iteration.

===============================================================================
10. WHY DO WE FILL THE ANSWER ARRAY FROM RIGHT TO LEFT?
===============================================================================

This is one of the most important concepts in this problem.

Suppose:

    nums = [-10, -3, 2, 5, 8]

The largest absolute value is 10.

Its square is 100.

In an ascending array, 100 belongs at the final position.

The next largest absolute value is 8.

Its square is 64.

It belongs at the second-last position.

Then:

    5 * 5 = 25

    3 * 3 = 9

    2 * 2 = 4

The result should be:

    [4, 9, 25, 64, 100]

We discover values in this order:

    100, 64, 25, 9, 4

But we place them in these positions:

    ans[4] = 100
    ans[3] = 64
    ans[2] = 25
    ans[1] = 9
    ans[0] = 4

This is why k starts at n - 1 and moves backward.

KEY IDEA:

    Find the largest remaining value.
    Place it at the largest available index.
    Repeat.

This naturally constructs an ascending array.

===============================================================================
11. WHY DOES THE LARGEST SQUARE COME FROM AN ENDPOINT?
===============================================================================

Let's prove the key observation.

The input array is sorted:

    nums[0] <= nums[1] <= ... <= nums[n-1]

The absolute value function measures distance from zero.

In a sorted array, the element farthest from zero must be one of the
two endpoints.

Why?

Consider any middle element nums[x].

Its value lies between the first and last elements.

Therefore, it cannot have a greater absolute value than both endpoints.

More formally:

    nums[0] <= nums[x] <= nums[n-1]

The largest absolute value among all elements must be:

    max(abs(nums[0]), abs(nums[n-1]))

Since squaring preserves the ordering of non-negative absolute values:

    max(nums[x] * nums[x])

also comes from one of the endpoints.

After selecting the larger endpoint, we move that pointer inward.

The remaining elements still form a sorted subarray.

Therefore, the same reasoning applies again.

This is why the greedy choice is safe at every iteration.

===============================================================================
12. LOOP INVARIANTS
===============================================================================

A loop invariant is a condition that remains true throughout the loop.

For your solution, these are the important invariants.

INVARIANT 1:

    All elements outside the range [i, j] have already been processed.

INVARIANT 2:

    ans[k+1 ... n-1] contains the largest squares from the processed
    elements, in their correct final positions.

INVARIANT 3:

    k always represents the next available position in the answer array.

INVARIANT 4:

    i moves only forward.

INVARIANT 5:

    j moves only backward.

INVARIANT 6:

    Every iteration processes exactly one element.

These invariants explain why the algorithm never skips an element and
why the answer is constructed correctly.

===============================================================================
13. WHY IS THE ALGORITHM CORRECT?
===============================================================================

We can prove correctness using initialization, maintenance, and termination.

INITIALIZATION:

Initially:

    i = 0
    j = n - 1
    k = n - 1

No elements have been processed.

The answer array is empty logically.

The invariants hold.

MAINTENANCE:

At each iteration, we compare the absolute values at both endpoints.

Because the input is sorted, the larger absolute value must be at one
of those endpoints.

We select that element and place it at ans[k].

This is its correct final position because it is the largest remaining
square.

We move the corresponding input pointer inward and decrement k.

The remaining unprocessed elements still form a sorted subarray.

Therefore, the same argument remains valid in the next iteration.

TERMINATION:

The loop stops when:

    i > j

This means all input elements have been processed.

Exactly n elements have been placed in ans.

They were placed from the largest square to the smallest square,
starting at the end.

Therefore, the resulting array is in non-decreasing order.

Squaring the stored original values produces exactly the required squares.

Hence, the algorithm is correct.

===============================================================================
14. TIME COMPLEXITY
===============================================================================

Let's analyze both loops separately.

-------------------------------------------------------------------------------
FIRST LOOP — TWO POINTERS
-------------------------------------------------------------------------------

    while (i <= j)

Every iteration processes exactly one element.

The left pointer moves forward OR the right pointer moves backward.

The result pointer moves backward in every iteration.

There are n elements.

Therefore, the loop executes exactly n times.

Each iteration performs constant-time operations:

    - Two absolute-value calculations.
    - One comparison.
    - One assignment.
    - One pointer movement.
    - One result-pointer movement.

Therefore:

    O(n)

-------------------------------------------------------------------------------
SECOND LOOP — SQUARING
-------------------------------------------------------------------------------

    for (int it = 0; it < ans.size(); it ++)

This loop visits every element of ans exactly once.

Therefore:

    O(n)

-------------------------------------------------------------------------------
TOTAL TIME COMPLEXITY
-------------------------------------------------------------------------------

    O(n) + O(n)

    = O(2n)

Ignoring constant factors:

    O(n)

This is a significant improvement over the original O(n log n) approach.

===============================================================================
15. SPACE COMPLEXITY
===============================================================================

Your implementation creates:

    vector<int> ans(n);

This requires n additional integer positions.

Therefore:

    O(n) auxiliary space.

The pointer variables:

    i, j, k, n, it

require constant additional memory:

    O(1)

But the result vector requires:

    O(n)

Overall auxiliary space:

    O(n)

IMPORTANT INTERVIEW DISTINCTION:

The algorithm is in-place with respect to the traversal strategy, but
the implementation is not O(1) auxiliary space because it allocates
a separate output vector.

That is completely appropriate for this problem because the task asks
us to return a new sorted array.

===============================================================================
16. YOUR IMPLEMENTATION VS AN OPTIONAL IMPROVEMENT
===============================================================================

Your accepted solution has two stages:

    STAGE 1:

        Select values by comparing absolute values and place them in
        the result array from right to left.

    STAGE 2:

        Square every element in the result array.

This is a clean and valid approach.

There is also a small optional optimization.

Instead of storing the original number and squaring everything afterward,
we can square immediately when placing it.

For example:

    ans[k] = nums[i] * nums[i];

or:

    ans[k] = nums[j] * nums[j];

Then the final squaring loop is unnecessary.

OPTIONAL OPTIMIZED VERSION:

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

COMPLEXITY:

    Time:  O(n)
    Space: O(n)

IMPORTANT:

Both versions have the same asymptotic time and space complexity.

Your original implementation is correct.

This optional version simply performs squaring during placement and
removes the separate traversal.

For your revision notes, remember your original accepted solution first.

===============================================================================
17. COMMON MISTAKES TO AVOID
===============================================================================

MISTAKE 1 — COMPARING ORIGINAL VALUES INSTEAD OF ABSOLUTE VALUES

Incorrect:

    if (nums[i] >= nums[j])

Why?

Negative numbers can produce larger squares despite being numerically
smaller.

Example:

    -10 and 5

Numerically:

    -10 < 5

After squaring:

    100 > 25

Correct:

    if (abs(nums[i]) >= abs(nums[j]))

-------------------------------------------------------------------------------

MISTAKE 2 — FILLING THE ANSWER FROM LEFT TO RIGHT

If we place the largest square at ans[0], we will need to shift values
or reverse the result later.

Instead, we place the largest square at the end.

Correct initialization:

    int k = n - 1;

-------------------------------------------------------------------------------

MISTAKE 3 — MOVING THE WRONG POINTER

If the left absolute value is larger:

    i++;

If the right absolute value is larger:

    j--;

The selected element has been processed, so only its pointer should move.

-------------------------------------------------------------------------------

MISTAKE 4 — FORGETTING TO DECREMENT k

Every iteration fills exactly one result position.

Therefore, k must move backward after every iteration.

-------------------------------------------------------------------------------

MISTAKE 5 — USING while (i < j)

Incorrect:

    while (i < j)

Why?

When i == j, one element remains unprocessed.

Correct:

    while (i <= j)

This ensures the final middle element is also handled.

-------------------------------------------------------------------------------

MISTAKE 6 — FORGETTING TO SQUARE THE ELEMENTS

Your original implementation initially stores unsquared values.

The final loop is essential:

    for (int it = 0; it < ans.size(); it ++) {
        ans[it] *= ans[it];
    }

Without it, the result would contain original values rather than squares.

-------------------------------------------------------------------------------

MISTAKE 7 — THINKING THAT THE INPUT ARRAY MUST BE MODIFIED

The problem asks us to return a new array.

Your solution correctly creates ans and leaves nums unchanged.

This is different from problems such as #26 and #27, where in-place
modification of the input is required.

===============================================================================
18. EDGE CASES
===============================================================================

CASE 1 — ONE ELEMENT

Input:

    [5]

The two pointers start at the same position.

    i = 0
    j = 0
    k = 0

The algorithm stores 5.

After squaring:

    [25]

Correct.

-------------------------------------------------------------------------------

CASE 2 — ALL POSITIVE NUMBERS

Input:

    [1, 2, 3, 4]

The rightmost element always has the greatest absolute value.

The answer becomes:

    [1, 4, 9, 16]

Correct.

-------------------------------------------------------------------------------

CASE 3 — ALL NEGATIVE NUMBERS

Input:

    [-7, -5, -3, -1]

The leftmost element has the greatest absolute value.

The result becomes:

    [1, 9, 25, 49]

Correct.

-------------------------------------------------------------------------------

CASE 4 — ARRAY CONTAINS ONLY ZERO

Input:

    [0, 0, 0]

Every comparison selects one of two equal absolute values.

The answer becomes:

    [0, 0, 0]

Correct.

-------------------------------------------------------------------------------

CASE 5 — MIXED NEGATIVE AND POSITIVE VALUES

Input:

    [-5, -2, 0, 3, 8]

Compare both ends repeatedly.

Result:

    [0, 4, 9, 25, 64]

Correct.

-------------------------------------------------------------------------------

CASE 6 — SYMMETRIC VALUES

Input:

    [-4, -2, 2, 4]

The largest absolute values are equal at both ends.

Your >= condition selects the left element first.

That is perfectly valid.

Result:

    [4, 4, 16, 16]

Correct.

-------------------------------------------------------------------------------

CASE 7 — EMPTY ARRAY

If nums is empty:

    n = 0

    ans = []

    i = 0
    j = -1
    k = -1

The condition:

    i <= j

becomes:

    0 <= -1

FALSE.

The while loop is skipped.

The squaring loop is also skipped.

The function returns:

    []

Your implementation handles this case correctly.

===============================================================================
19. INTERVIEW EXPLANATION
===============================================================================

If an interviewer asks:

    How did you optimize the solution from O(n log n) to O(n)?

You can say:

"Initially, I could square every element and sort the resulting array,
which takes O(n log n) time.

However, the original array is already sorted.

The largest square must come from either the first or the last element,
because those endpoints have the greatest possible absolute values.

So I use two pointers, one at the beginning and one at the end.

At each step, I compare their absolute values and select the larger one.

I place that value at the end of a separate result array and move the
corresponding pointer inward.

I continue until all elements have been processed.

This constructs the result in sorted order without requiring another
sorting operation.

The overall time complexity is O(n), and the output array requires
O(n) space."

This explanation demonstrates optimization, not just implementation.

===============================================================================
20. POSSIBLE INTERVIEW FOLLOW-UP QUESTIONS
===============================================================================

Q1. Why can we use two pointers?

ANSWER:

Because the input is sorted. The largest absolute value must be at one
of the two endpoints.

Q2. Why compare absolute values?

ANSWER:

Because squaring removes the sign. The magnitude determines the square.

Q3. Why do we fill the output from right to left?

ANSWER:

We discover the largest remaining square first, and the largest value
belongs at the end of an ascending array.

Q4. Why do we use i <= j?

ANSWER:

To make sure the final remaining element is processed when both pointers
meet.

Q5. What is the purpose of k?

ANSWER:

It tracks the next available position in the result array, starting
from the end.

Q6. Can we square elements immediately?

ANSWER:

Yes. We can assign nums[i] * nums[i] or nums[j] * nums[j] directly
to ans[k] and remove the final squaring loop.

Q7. Why is the complexity O(n) instead of O(n log n)?

ANSWER:

Every input element is processed exactly once. We do not sort the result.

Q8. Does this algorithm modify the original array?

ANSWER:

No. It creates a separate answer vector and leaves nums unchanged.

Q9. Can we achieve O(1) auxiliary space?

ANSWER:

Not with this returned-vector implementation, because the required
output itself has n elements. If the problem allowed modifying the
input and returning it, the space discussion would be different.

Q10. What happens when the absolute values at both ends are equal?

ANSWER:

Either endpoint can be selected because both produce the same square.
The >= condition consistently selects the left endpoint.

===============================================================================
21. CONNECTION TO OTHER TWO-POINTER PROBLEMS
===============================================================================

This problem introduces an important variation of the two-pointer pattern.

Compare it with your previous problems:

-------------------------------------------------------------------------------
LEETCODE #26 — REMOVE DUPLICATES FROM SORTED ARRAY
-------------------------------------------------------------------------------

Pointer i:

    Reads elements.

Pointer j:

    Tracks the last unique element.

Main idea:

    Compare the current value with the last unique value.

-------------------------------------------------------------------------------
LEETCODE #27 — REMOVE ELEMENT
-------------------------------------------------------------------------------

Pointer i:

    Reads elements.

Pointer j:

    Tracks the next position for a valid element.

Main idea:

    Keep elements that are not equal to the target.

-------------------------------------------------------------------------------
LEETCODE #905 — SORT ARRAY BY PARITY
-------------------------------------------------------------------------------

Pointer i:

    Reads elements.

Pointer j:

    Tracks the next position for an even element.

Main idea:

    Swap even values into the beginning of the array.

-------------------------------------------------------------------------------
LEETCODE #977 — SQUARES OF A SORTED ARRAY
-------------------------------------------------------------------------------

Pointer i:

    Starts at the left endpoint.

Pointer j:

    Starts at the right endpoint.

Pointer k:

    Fills the result from right to left.

Main idea:

    Compare the largest possible remaining magnitudes.

IMPORTANT DIFFERENCE:

In #26, #27, and #905:

    The two pointers generally move in the same direction.

In #977:

    The two input pointers move toward each other.

And a third pointer constructs the output in reverse.

This is an important two-pointer variation to recognize.

===============================================================================
22. THE GREEDY IDEA BEHIND THIS SOLUTION
===============================================================================

Your algorithm also demonstrates a simple greedy strategy.

At every iteration:

    1. Find the largest remaining absolute value.
    2. Place it at the final available position.
    3. Remove it from consideration by moving its pointer.
    4. Repeat.

Why is this greedy decision safe?

Because no unprocessed element can produce a larger square than both
current endpoints.

The input remains sorted after removing either endpoint.

Therefore, we can safely make the same decision repeatedly.

This is a useful example of how a sorted input can make a greedy approach
possible.

===============================================================================
23. YOUR LEARNING TAKEAWAYS
===============================================================================

This problem teaches several important concepts:

1. An already sorted array can contain useful structure that avoids
   additional sorting.

2. Negative numbers require careful reasoning when squaring.

3. The largest square can be found by comparing the two endpoints.

4. Opposite-direction pointers can reduce a problem to linear time.

5. A third pointer can construct the output in reverse order.

6. Filling from right to left is useful when the largest element is
   discovered first.

7. A separate output vector can preserve the original input.

8. You should always compare the complexity of your first solution
   with a solution that exploits the input constraints.

MOST IMPORTANT:

    Do not memorize the two-pointer code.

    Remember why the largest square must come from one of the endpoints.

Once you understand that observation, the algorithm becomes natural.

===============================================================================
24. REVISION CHECKLIST
===============================================================================

Before considering this problem fully revised, make sure you can answer:

[ ] Why does squaring a sorted array destroy its sorted order?

[ ] Why can the largest square only come from an endpoint?

[ ] Why do we compare absolute values instead of original values?

[ ] What is the responsibility of pointer i?

[ ] What is the responsibility of pointer j?

[ ] What is the responsibility of pointer k?

[ ] Why does k start at n - 1?

[ ] Why do we move i forward when the left absolute value is larger?

[ ] Why do we move j backward when the right absolute value is larger?

[ ] Why do we use i <= j instead of i < j?

[ ] Why does the algorithm achieve O(n) time?

[ ] Why does the solution require O(n) auxiliary space?

[ ] Can you explain the greedy observation?

[ ] Can you implement the optimized version that squares during placement?

===============================================================================
25. FINAL SUMMARY
===============================================================================

PROBLEM:

    LeetCode #977 — Squares of a Sorted Array

PATTERN:

    Two Pointers — Opposite Direction

KEY OBSERVATION:

    The largest square must come from either endpoint of the sorted
    input array.

POINTERS:

    i = Left endpoint.
    j = Right endpoint.
    k = Next available position in the answer array.

COMPARISON:

    abs(nums[i]) >= abs(nums[j])

IF LEFT IS LARGER:

    ans[k] = nums[i];
    i++;

IF RIGHT IS LARGER:

    ans[k] = nums[j];
    j--;

AFTER EVERY ITERATION:

    k--;

FINAL STEP:

    Square every element in ans.

COMPLEXITY:

    Time:  O(n)
    Space: O(n)

===============================================================================
26. FINAL ACCEPTED SOLUTION — YOUR ORIGINAL IMPLEMENTATION
===============================================================================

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
                ans[k] = nums[i];
                i ++;
                k --;
            }

            else if (abs(nums[i]) < abs(nums[j])) {
                ans[k] = nums[j];
                j --;
                k --;
            }
        }

        for (int it = 0; it < ans.size(); it ++) {
            ans[it] *= ans[it];
        }

        return ans;
    }
};

===============================================================================
                         END OF REVISION NOTES
===============================================================================

*/
