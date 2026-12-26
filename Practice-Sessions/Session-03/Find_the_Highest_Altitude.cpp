
/*
================================================================================
                         DSA LEARNING RECORD
================================================================================

PROBLEM NUMBER:       1732
PROBLEM NAME:         Find the Highest Altitude
DIFFICULTY:           Easy
TOPICS:               Arrays, Prefix Sum, Running Sum, Greedy Traversal
LANGUAGE:             C++
PLATFORM:             LeetCode

================================================================================
1. PROBLEM STATEMENT
================================================================================

We are given an integer array called gain.

The array represents the net gain in altitude between consecutive
points during a biker's journey.

The biker starts the journey at altitude 0.

For every element gain[i]:

    gain[i] represents the change in altitude from point i to
    point i + 1.

Our task is to find and return the highest altitude reached
during the entire journey.

IMPORTANT:

    The starting altitude is also 0.

    Therefore, even if all altitude changes are negative, the
    highest altitude might still be 0.

--------------------------------------------------------------------------------
EXAMPLE 1:

    Input:

        gain = [-5, 1, 5, 0, -7]

    Output:

        1

    Explanation:

        Starting altitude = 0

        After first change:
            0 + (-5) = -5

        After second change:
            -5 + 1 = -4

        After third change:
            -4 + 5 = 1

        After fourth change:
            1 + 0 = 1

        After fifth change:
            1 + (-7) = -6

    Altitudes:

        [0, -5, -4, 1, 1, -6]

    The highest altitude is 1.

--------------------------------------------------------------------------------
EXAMPLE 2:

    Input:

        gain = [-4, -3, -2, -1, 4, 3, 2]

    Output:

        0

    Explanation:

        Starting altitude = 0

        All altitude changes initially decrease the altitude.

        The biker never reaches an altitude higher than 0.

    Altitudes:

        [0, -4, -7, -9, -10, -6, -3, -1]

    The highest altitude is 0.

================================================================================
2. UNDERSTANDING THE PROBLEM
================================================================================

Before writing code, we need to understand what the gain array
actually represents.

Consider:

    gain = [2, -1, 3, -2]

The biker starts at altitude 0.

The first element tells us that the biker gains 2 units
of altitude.

The second element tells us that the biker loses 1 unit.

The third element tells us that the biker gains 3 units.

The fourth element tells us that the biker loses 2 units.

Let's calculate the altitude after every movement.

    Starting altitude:

        0

    First movement:

        0 + 2 = 2

    Second movement:

        2 + (-1) = 1

    Third movement:

        1 + 3 = 4

    Fourth movement:

        4 + (-2) = 2

The complete altitude sequence is:

    [0, 2, 1, 4, 2]

The highest altitude is:

    4

Therefore, the answer is 4.

IMPORTANT OBSERVATION:

    The gain array does not directly contain the altitude.

    It contains the changes in altitude.

    We must calculate the cumulative altitude after every
    movement.

This is the central idea behind the solution.

================================================================================
3. IDENTIFYING THE PATTERN: PREFIX SUM
================================================================================

The most important concept in this problem is PREFIX SUM.

A prefix sum represents the cumulative sum of elements
from the beginning of an array up to a particular index.

Mathematically:

    altitude[0] = 0

    altitude[1] = gain[0]

    altitude[2] = gain[0] + gain[1]

    altitude[3] = gain[0] + gain[1] + gain[2]

In general:

    altitude[i + 1] = altitude[i] + gain[i]

This means that every new altitude depends on:

    1. The previous altitude.
    2. The current altitude change.

We do not need to recalculate the entire sum from the beginning
for every position.

Instead, we maintain a running sum.

This is called a RUNNING SUM or RUNNING PREFIX SUM.

--------------------------------------------------------------------------------
MATHEMATICAL FORMULA:

    altitude at position k = sum of gain[0] through gain[k - 1]

    altitude[0] = 0

The highest altitude is:

    max(
        0,
        gain[0],
        gain[0] + gain[1],
        gain[0] + gain[1] + gain[2],
        ...
    )

Our task is to calculate these cumulative values and find
their maximum.

================================================================================
4. HOW WE APPROACHED THE SOLUTION
================================================================================

We identified that we needed two variables.

VARIABLE 1:

    int currentAltitude = 0;

Purpose:

    Stores the biker's current altitude.

Why initialize it to zero?

    Because the biker starts the journey at altitude 0.

VARIABLE 2:

    int maxAltitude = 0;

Purpose:

    Stores the highest altitude reached so far.

Why initialize it to zero?

    Because the starting altitude itself is 0.

    We must consider the starting position when finding
    the highest altitude.

This initialization also handles cases where every altitude
change is negative.

--------------------------------------------------------------------------------
STEP 1: GET THE ARRAY SIZE

    int n = gain.size();

This stores the number of altitude changes.

--------------------------------------------------------------------------------
STEP 2: TRAVERSE THE ARRAY

    for (int i = 0; i < n; i++)

We visit every altitude change exactly once.

--------------------------------------------------------------------------------
STEP 3: UPDATE THE CURRENT ALTITUDE

    currentAltitude += gain[i];

This is equivalent to:

    currentAltitude = currentAltitude + gain[i];

We add the current altitude change to the previous altitude.

--------------------------------------------------------------------------------
STEP 4: UPDATE THE MAXIMUM ALTITUDE

    maxAltitude = max(maxAltitude, currentAltitude);

The max() function compares:

    1. The highest altitude found previously.
    2. The current altitude.

It returns whichever value is greater.

This guarantees that maxAltitude always stores the highest
altitude encountered so far.

--------------------------------------------------------------------------------
STEP 5: RETURN THE ANSWER

    return maxAltitude;

After processing every element, maxAltitude contains the
highest altitude reached during the complete journey.

================================================================================
5. COMPLETE DRY RUN
================================================================================

Let's perform a detailed dry run using:

    gain = [-5, 1, 5, 0, -7]

INITIALIZATION:

    n = 5

    currentAltitude = 0

    maxAltitude = 0

The biker starts at altitude 0.

--------------------------------------------------------------------------------
ITERATION 1:

    i = 0

    gain[0] = -5

    Update current altitude:

        currentAltitude = 0 + (-5)

        currentAltitude = -5

    Update maximum altitude:

        maxAltitude = max(0, -5)

        maxAltitude = 0

    Current altitude = -5
    Highest altitude so far = 0

--------------------------------------------------------------------------------
ITERATION 2:

    i = 1

    gain[1] = 1

    Update current altitude:

        currentAltitude = -5 + 1

        currentAltitude = -4

    Update maximum altitude:

        maxAltitude = max(0, -4)

        maxAltitude = 0

    Current altitude = -4
    Highest altitude so far = 0

--------------------------------------------------------------------------------
ITERATION 3:

    i = 2

    gain[2] = 5

    Update current altitude:

        currentAltitude = -4 + 5

        currentAltitude = 1

    Update maximum altitude:

        maxAltitude = max(0, 1)

        maxAltitude = 1

    Current altitude = 1
    Highest altitude so far = 1

--------------------------------------------------------------------------------
ITERATION 4:

    i = 3

    gain[3] = 0

    Update current altitude:

        currentAltitude = 1 + 0

        currentAltitude = 1

    Update maximum altitude:

        maxAltitude = max(1, 1)

        maxAltitude = 1

    Current altitude = 1
    Highest altitude so far = 1

--------------------------------------------------------------------------------
ITERATION 5:

    i = 4

    gain[4] = -7

    Update current altitude:

        currentAltitude = 1 + (-7)

        currentAltitude = -6

    Update maximum altitude:

        maxAltitude = max(1, -6)

        maxAltitude = 1

    Current altitude = -6
    Highest altitude so far = 1

--------------------------------------------------------------------------------
FINAL RESULT:

    currentAltitude = -6

    maxAltitude = 1

    return 1;

OUTPUT:

    1

================================================================================
6. DRY RUN TABLE
================================================================================

Input:

    gain = [-5, 1, 5, 0, -7]

The starting altitude is 0.

    ---------------------------------------------------------------------------
    | Step | Index | Gain | Current Altitude | Maximum Altitude |
    ---------------------------------------------------------------------------
    | Start|   -   |  -   |        0         |        0         |
    |   1  |   0   |  -5  |       -5         |        0         |
    |   2  |   1   |   1  |       -4         |        0         |
    |   3  |   2   |   5  |        1         |        1         |
    |   4  |   3   |   0  |        1         |        1         |
    |   5  |   4   |  -7  |       -6         |        1         |
    ---------------------------------------------------------------------------

Final answer:

    1

Notice:

    currentAltitude changes at every iteration.

    maxAltitude changes only when a new highest altitude is reached.

This distinction is very important.

================================================================================
7. UNDERSTANDING THE TWO VARIABLES DEEPLY
================================================================================

A common source of confusion is the difference between:

    currentAltitude

and:

    maxAltitude

They have different responsibilities.

--------------------------------------------------------------------------------
CURRENT ALTITUDE:

    It represents the biker's current position.

    It can increase.

    It can decrease.

    It can become negative.

    It changes after every movement.

--------------------------------------------------------------------------------
MAXIMUM ALTITUDE:

    It represents the highest altitude reached so far.

    It never decreases.

    It only changes when currentAltitude becomes greater
    than its previous maximum.

Example:

    gain = [3, -5, 2, 4]

Altitude sequence:

    [0, 3, -2, 0, 4]

Let's observe both variables:

    Starting:

        currentAltitude = 0
        maxAltitude = 0

    After first movement:

        currentAltitude = 3
        maxAltitude = 3

    After second movement:

        currentAltitude = -2
        maxAltitude = 3

    After third movement:

        currentAltitude = 0
        maxAltitude = 3

    After fourth movement:

        currentAltitude = 4
        maxAltitude = 4

The current altitude can decrease, but the maximum altitude
remembers the highest value previously encountered.

================================================================================
8. WHY DO WE INITIALIZE maxAltitude WITH ZERO?
================================================================================

This is one of the most important decisions in our solution.

We wrote:

    int maxAltitude = 0;

Why not initialize it with:

    int maxAltitude = INT_MIN;

Because the biker starts at altitude zero.

The starting altitude is part of the journey and must be
considered when finding the highest altitude.

Consider:

    gain = [-4, -3, -2, -1]

The altitude sequence becomes:

    [0, -4, -7, -9, -10]

The highest altitude is 0.

If we initialized maxAltitude with INT_MIN, we would still
need to explicitly account for the starting altitude.

Initializing it with zero handles this naturally.

IMPORTANT LESSON:

    When calculating the maximum prefix sum of an array
    representing changes from an initial value of zero,
    remember that the initial zero may itself be the maximum.

================================================================================
9. UNDERSTANDING THE max() FUNCTION
================================================================================

Our implementation uses:

    maxAltitude = max(maxAltitude, currentAltitude);

The C++ max() function returns the greater of two values.

Example 1:

    max(0, -5) = 0

Example 2:

    max(0, 1) = 1

Example 3:

    max(1, 1) = 1

Example 4:

    max(1, -6) = 1

The function does not modify either argument.

We assign its returned value back to maxAltitude.

Equivalent implementation:

    if (currentAltitude > maxAltitude) {
        maxAltitude = currentAltitude;
    }

Both approaches are logically equivalent.

================================================================================
10. FINAL SUBMITTED IMPLEMENTATION
================================================================================

class Solution {
public:
    int largestAltitude(vector<int>& gain) {
        int n = gain.size();
        int currentAltitude = 0;
        int maxAltitude = 0;

        for (int i = 0; i < n; i++) {
            currentAltitude += gain[i];
            maxAltitude = max(maxAltitude, currentAltitude);
        }

        return maxAltitude;
    }
};

This implementation is correct.

It traverses the array once and updates the current altitude
and maximum altitude in the same loop.

================================================================================
11. TIME COMPLEXITY ANALYSIS
================================================================================

Let:

    n = gain.size()

Our solution contains one loop:

    for (int i = 0; i < n; i++)

The loop executes exactly n times.

Inside every iteration, we perform:

    1. One array access: gain[i].
    2. One addition.
    3. One max() comparison.
    4. One assignment to maxAltitude.

All these operations take constant time:

    O(1)

Therefore:

    Total time = n * O(1)

    TIME COMPLEXITY = O(n)

We visit each element exactly once.

There is no nested loop and no repeated traversal.

================================================================================
12. SPACE COMPLEXITY ANALYSIS
================================================================================

Our solution uses only a constant number of variables:

    int n;
    int currentAltitude;
    int maxAltitude;
    int i;

No additional vector, array, stack, map, or other data structure
is created.

The amount of additional memory does not grow with the input size.

Therefore:

    AUXILIARY SPACE COMPLEXITY = O(1)

This is an in-place traversal with constant extra space.

================================================================================
13. EDGE CASE ANALYSIS
================================================================================

EDGE CASE 1: ALL ALTITUDE CHANGES ARE NEGATIVE

    Input:

        gain = [-4, -3, -2, -1]

    Altitudes:

        [0, -4, -7, -9, -10]

    Output:

        0

    Why?

        The starting altitude is higher than every subsequent
        altitude.

--------------------------------------------------------------------------------

EDGE CASE 2: ALL ALTITUDE CHANGES ARE POSITIVE

    Input:

        gain = [1, 2, 3, 4]

    Altitudes:

        [0, 1, 3, 6, 10]

    Output:

        10

    Why?

        The altitude increases after every movement.

--------------------------------------------------------------------------------

EDGE CASE 3: ZERO ALTITUDE CHANGE

    Input:

        gain = [0, 0, 0]

    Altitudes:

        [0, 0, 0, 0]

    Output:

        0

    Why?

        The biker never changes altitude.

--------------------------------------------------------------------------------

EDGE CASE 4: MIXED POSITIVE AND NEGATIVE VALUES

    Input:

        gain = [2, -5, 4, 3, -1]

    Altitudes:

        [0, 2, -3, 1, 4, 3]

    Output:

        4

    Why?

        The highest altitude is reached after the fourth
        altitude change.

--------------------------------------------------------------------------------

EDGE CASE 5: THE HIGHEST ALTITUDE OCCURS AT THE START

    Input:

        gain = [-1, 5, -10]

    Altitudes:

        [0, -1, 4, -6]

    Output:

        4

    This example also demonstrates that a negative first
    movement does not mean the final answer must be zero.

================================================================================
14. WHY WE DO NOT NEED AN ADDITIONAL ARRAY
================================================================================

One alternative approach would be to create an array containing
every altitude.

For example:

    gain = [2, -1, 3, -2]

We could create:

    altitude = [0, 2, 1, 4, 2]

Then traverse this altitude array to find its maximum.

However, this approach requires additional memory.

Our implementation avoids that.

Instead, we calculate each altitude and immediately update
the maximum altitude.

The two variables maintain everything we need:

    currentAltitude:
        Stores the current cumulative sum.

    maxAltitude:
        Stores the highest cumulative sum.

Therefore, an additional array is unnecessary.

This is an example of space optimization.

================================================================================
15. CONNECTION WITH PREFIX SUM PROBLEMS
================================================================================

This problem is a basic example of the PREFIX SUM pattern.

The same idea appears in many DSA problems.

A prefix sum is calculated by adding the current array element
to the sum of all previous elements.

General pattern:

    int sum = 0;

    for (int i = 0; i < n; i++) {
        sum += nums[i];
    }

In this problem, we extend the pattern by tracking the
maximum prefix sum:

    int currentSum = 0;
    int maxSum = 0;

    for (int i = 0; i < n; i++) {
        currentSum += nums[i];
        maxSum = max(maxSum, currentSum);
    }

Notice the similarity.

Our problem is essentially finding the maximum prefix sum
while including the initial value zero.

This pattern can be useful in problems involving:

    - Cumulative sums.
    - Running totals.
    - Altitude changes.
    - Account balances.
    - Running scores.
    - Maximum prefix sums.
    - Cumulative profits and losses.

================================================================================
16. COMMON MISTAKES TO AVOID
================================================================================

MISTAKE 1:

    Calculating only the sum of the entire gain array.

WHY IT IS WRONG:

    The problem asks for the highest altitude reached at
    any point, not the final altitude.

    The final altitude may be lower than an earlier altitude.

MISTAKE 2:

    Initializing maxAltitude with the first gain value.

WHY IT CAN BE WRONG:

    The initial altitude is zero and must be considered.

MISTAKE 3:

    Updating maxAltitude before updating currentAltitude.

WHY IT IS WRONG:

    The current movement must first be applied before checking
    the altitude reached after that movement.

MISTAKE 4:

    Creating an unnecessary second array.

WHY IT IS UNNECESSARY:

    We can calculate and track the maximum in one traversal.

MISTAKE 5:

    Confusing currentAltitude with maxAltitude.

WHY IT IS WRONG:

    Current altitude represents the current position.

    Maximum altitude represents the highest position reached
    at any point.

================================================================================
17. INTERVIEW EXPLANATION
================================================================================

If an interviewer asks you to explain your solution, you can say:

"I will solve this problem using a running prefix sum.

The biker starts at altitude zero, and every element of the
gain array represents the change in altitude after a movement.

I maintain two variables:

    currentAltitude:
        Tracks the current cumulative altitude.

    maxAltitude:
        Tracks the highest altitude reached so far.

I initialize both variables to zero because the starting
altitude is zero.

Then I traverse the gain array once.

At every index, I add gain[i] to currentAltitude and update
maxAltitude using the maximum of its previous value and the
current altitude.

After processing every element, maxAltitude contains the
highest altitude reached during the journey.

The time complexity is O(n), because I traverse the array once.

The auxiliary space complexity is O(1), because I only use
a constant number of variables."

================================================================================
18. IMPORTANT INTERVIEW TAKEAWAYS
================================================================================

1. Recognize when an array represents changes rather than
   actual values.

2. Convert changes into actual values using a running sum.

3. Recognize prefix sum patterns.

4. Use a separate variable to track the maximum value reached.

5. Remember to include the initial state when calculating
   a maximum or minimum over a sequence.

6. Avoid unnecessary arrays when values can be processed
   immediately.

7. Understand that one traversal can calculate both the
   cumulative sum and its maximum.

8. Distinguish between the current value and the best value
   encountered so far.

================================================================================
19. FINAL SUMMARY
================================================================================

PROBLEM:

    Find the highest altitude reached by a biker.

APPROACH:

    Running Prefix Sum + Maximum Tracking.

MAIN VARIABLES:

    currentAltitude = 0
    maxAltitude = 0

CORE OPERATIONS:

    currentAltitude += gain[i];

    maxAltitude = max(maxAltitude, currentAltitude);

TIME COMPLEXITY:

    O(n)

AUXILIARY SPACE COMPLEXITY:

    O(1)

MAIN LEARNING:

    Calculate the cumulative value at every position and
    continuously maintain the maximum encountered value.

FINAL VERDICT:

    The submitted solution is correct, efficient, and optimal
    in both time and auxiliary space complexity.

================================================================================
                         END OF LEARNING RECORD
================================================================================
*/
