/*
    ============================================================
                    LEETCODE #283 - MOVE ZEROES
    ============================================================

    PROBLEM STATEMENT:

    Given an integer array nums, move all zeroes to the end
    of the array while maintaining the relative order of
    all non-zero elements.

    You must perform this operation in-place without making
    a copy of the array.

    In simple words:

    1. Move every non-zero element to the beginning.
    2. Move all zeroes to the end.
    3. Maintain the original relative order of non-zero elements.
    4. Do not create another array.
    5. Modify the original array itself.

    EXAMPLES:

    Example 1:

    Input:
        nums = [0, 1, 0, 3, 12]

    Output:
        [1, 3, 12, 0, 0]

    Explanation:

    All non-zero elements are moved to the beginning.

    Their original order is maintained:

        1 -> 3 -> 12

    All zeroes are placed at the end.


    Example 2:

    Input:
        nums = [0]

    Output:
        [0]

    Explanation:

    The array contains only one zero, so it remains unchanged.


    Example 3:

    Input:
        nums = [1, 2, 3]

    Output:
        [1, 2, 3]

    Explanation:

    There are no zeroes, so the array remains unchanged.


    ============================================================
                    APPROACH: TWO POINTERS
    ============================================================

    We use two pointers:

        i -> Traversal pointer.
        j -> Position where the next non-zero element
             should be placed.

    The pointer i traverses the entire array from left to right.

    The pointer j starts at index 0.

    Whenever we encounter a non-zero element at nums[i]:

        nums[j] = nums[i];

        j++;

    This places the non-zero element at the next available
    position at the beginning of the array.

    After processing all non-zero elements, j points to the
    first position after the last non-zero element.

    We then fill every remaining position from j to n - 1
    with zeroes.

    This approach modifies the original array without
    creating an additional array.


    ============================================================
                    UNDERSTANDING BOTH POINTERS
    ============================================================

    POINTER i:

        int i

    This is the traversal pointer.

    It moves through every index of the original array.

    Its responsibility is to find non-zero elements.

    POINTER j:

        int j = 0;

    This pointer tracks the next available position where
    a non-zero element should be placed.

    It only moves forward when we find a non-zero element.

    IMPORTANT DIFFERENCE:

        i moves on every iteration.

        j moves only when nums[i] is non-zero.

    Therefore, j never moves faster than i.

    At the end of the first loop:

        [All non-zero elements][Unprocessed positions]

    After the second loop:

        [All non-zero elements][All zeroes]


    ============================================================
                    STEP-BY-STEP CODE EXPLANATION
    ============================================================

    STEP 1: GET THE ARRAY SIZE

        int n = nums.size();

    We store the total number of elements in the array.

    This value remains constant because we are modifying
    existing elements, not adding or removing elements.

    Example:

        nums = [0, 1, 0, 3, 12]

        n = 5


    STEP 2: INITIALIZE THE POSITION POINTER

        int j = 0;

    We initialize j with zero.

    It represents the next available index for placing
    a non-zero element.

    Initially, no non-zero elements have been placed.

    Therefore, the first available position is index 0.


    STEP 3: TRAVERSE THE ARRAY

        for (int i = 0; i < n; i++) {

    We use i to traverse the entire array.

    The loop starts at index 0 and continues until index n - 1.

    We check every element exactly once.


    STEP 4: CHECK WHETHER THE CURRENT ELEMENT IS NON-ZERO

        if (nums[i] != 0) {

    We check whether the current element is not equal to zero.

    If it is non-zero, we need to move it to the position
    indicated by j.

    If it is zero, we simply skip it.

    Notice that when we encounter zero, j does not increase.

    This means the next non-zero element will occupy the
    position where that zero was encountered or another
    earlier skipped-zero position.


    STEP 5: PLACE THE NON-ZERO ELEMENT

        nums[j] = nums[i];

    We copy the current non-zero element into the position
    indicated by j.

    This modifies the original array.

    We do not need another array to store the result.

    Example:

        nums = [0, 1, 0, 3, 12]

        When i = 1:

            nums[i] = 1
            j = 0

        Therefore:

            nums[0] = nums[1]

        The array becomes:

            [1, 1, 0, 3, 12]

    Do not worry about the duplicate 1 temporarily.

    The second loop will fill all remaining positions
    with zeroes.


    STEP 6: MOVE THE POSITION POINTER

        j++;

    After placing a non-zero element, we move j forward.

    This means the next non-zero element should be placed
    at the next available position.

    IMPORTANT:

    We increment j only after placing a non-zero element.

    We do not increment j when the current element is zero.

    This is the main logic behind the solution.


    STEP 7: FILL THE REMAINING POSITIONS WITH ZEROES

        for (int i = j; i < n; i++) {
            nums[i] = 0;
        }

    After the first loop, all non-zero elements are already
    placed at the beginning of the array.

    The variable j points to the first position after the
    last non-zero element.

    Therefore, we start another loop from index j.

    We continue until the last index of the array.

    At every position, we assign zero:

        nums[i] = 0;

    This ensures that all remaining positions contain zeroes.


    EXAMPLE:

        Original array:

            [0, 1, 0, 3, 12]

        After the first loop:

            [1, 3, 12, 3, 12]

        At this point:

            j = 3

        The remaining positions are:

            index 3
            index 4

        We fill them with zeroes:

            [1, 3, 12, 0, 0]

        Final result:

            [1, 3, 12, 0, 0]


    ============================================================
                            COMPLETE DRY RUN
    ============================================================

    INPUT:

        nums = [0, 1, 0, 3, 12]

    INITIAL VALUES:

        n = 5
        j = 0

    FIRST LOOP:

    ------------------------------------------------------------
    ITERATION 1:

        i = 0

        nums[i] = nums[0] = 0

        Condition:

            nums[i] != 0

        0 != 0 is false.

        Therefore, we skip the if block.

        j remains 0.

        Array:

            [0, 1, 0, 3, 12]


    ------------------------------------------------------------
    ITERATION 2:

        i = 1

        nums[i] = nums[1] = 1

        Condition:

            1 != 0

        True.

        Execute:

            nums[j] = nums[i];

            nums[0] = nums[1];

        Array becomes:

            [1, 1, 0, 3, 12]

        Now increment j:

            j = 1


    ------------------------------------------------------------
    ITERATION 3:

        i = 2

        nums[i] = nums[2] = 0

        Condition:

            0 != 0

        False.

        We skip the if block.

        j remains 1.

        Array:

            [1, 1, 0, 3, 12]


    ------------------------------------------------------------
    ITERATION 4:

        i = 3

        nums[i] = nums[3] = 3

        Condition:

            3 != 0

        True.

        Execute:

            nums[j] = nums[i];

            nums[1] = nums[3];

        Array becomes:

            [1, 3, 0, 3, 12]

        Now increment j:

            j = 2


    ------------------------------------------------------------
    ITERATION 5:

        i = 4

        nums[i] = nums[4] = 12

        Condition:

            12 != 0

        True.

        Execute:

            nums[j] = nums[i];

            nums[2] = nums[4];

        Array becomes:

            [1, 3, 12, 3, 12]

        Now increment j:

            j = 3


    ------------------------------------------------------------
    END OF FIRST LOOP:

        i = 5

        Condition:

            i < n

            5 < 5

        False.

        The first loop terminates.

        Current array:

            [1, 3, 12, 3, 12]

        j = 3

    IMPORTANT:

        The first three positions contain all the non-zero
        elements in their original relative order.

        The remaining positions still contain old values.

        We will overwrite them in the second loop.


    ============================================================
                    SECOND LOOP: FILL ZEROES
    ============================================================

    Current values:

        j = 3
        n = 5

    SECOND LOOP:

    ------------------------------------------------------------
    ITERATION 1:

        i = 3

        Execute:

            nums[3] = 0;

        Array:

            [1, 3, 12, 0, 12]


    ------------------------------------------------------------
    ITERATION 2:

        i = 4

        Execute:

            nums[4] = 0;

        Array:

            [1, 3, 12, 0, 0]


    ------------------------------------------------------------
    LOOP TERMINATION:

        i = 5

        Condition:

            5 < 5

        False.

        The second loop terminates.


    FINAL OUTPUT:

        [1, 3, 12, 0, 0]


    ============================================================
                    DRY RUN SUMMARY TABLE
    ============================================================

    Input:

        [0, 1, 0, 3, 12]

    ------------------------------------------------------------
    i       nums[i]       Action             j
    ------------------------------------------------------------
    0          0          Skip               0
    1          1          Place at index 0   1
    2          0          Skip               1
    3          3          Place at index 1   2
    4         12          Place at index 2   3
    ------------------------------------------------------------

    After the first loop:

        [1, 3, 12, 3, 12]

    After the second loop:

        [1, 3, 12, 0, 0]


    ============================================================
                    IMPORTANT CONCEPT: IN-PLACE
    ============================================================

    The problem explicitly requires us to modify the original
    array without creating another array.

    This is called an in-place operation.

    Our solution satisfies this requirement because:

        - We modify nums directly.
        - We do not create another vector.
        - We use only a few integer variables.
        - We maintain the original array size.

    The statement:

        nums[j] = nums[i];

    copies an element within the same array.

    It does not create another array.


    ============================================================
                    WHY DOES THE ORDER REMAIN THE SAME?
    ============================================================

    The problem requires maintaining the relative order
    of non-zero elements.

    Consider:

        nums = [4, 0, 2, 0, 7, 1]

    We traverse from left to right.

    Non-zero elements are encountered in this order:

        4 -> 2 -> 7 -> 1

    We place them in exactly the same order:

        [4, 2, 7, 1, 0, 0]

    Because we never process a later non-zero element
    before an earlier one, their relative order is preserved.


    ============================================================
                        EDGE CASES
    ============================================================

    1. ARRAY CONTAINS ONLY ZEROES

        Input:

            [0, 0, 0, 0]

        During the first loop:

            No non-zero element is found.

        Therefore:

            j = 0

        The second loop starts from index 0 and fills
        every position with zero.

        Output:

            [0, 0, 0, 0]


    2. ARRAY CONTAINS NO ZEROES

        Input:

            [1, 2, 3, 4]

        Every element is non-zero.

        Each element is assigned to its existing position.

        At the end:

            j = 4

        The second loop does not execute.

        Output:

            [1, 2, 3, 4]


    3. ARRAY CONTAINS ONLY ONE ZERO

        Input:

            [0]

        No non-zero element is found.

        j = 0

        The second loop assigns zero to index 0.

        Output:

            [0]


    4. ARRAY CONTAINS ONLY ONE NON-ZERO ELEMENT

        Input:

            [5]

        The element is placed at index 0.

        j = 1

        The second loop does not execute.

        Output:

            [5]


    5. ZEROES AT THE BEGINNING

        Input:

            [0, 0, 1, 2]

        Non-zero elements are moved to the beginning.

        Output:

            [1, 2, 0, 0]


    6. ZEROES AT THE END

        Input:

            [1, 2, 0, 0]

        Non-zero elements are already at the beginning.

        Output:

            [1, 2, 0, 0]


    7. ZEROES BETWEEN NON-ZERO ELEMENTS

        Input:

            [1, 0, 2, 0, 3]

        Output:

            [1, 2, 3, 0, 0]


    8. EMPTY ARRAY

        Input:

            []

        n = 0

        Both loops are skipped.

        The array remains empty.

        Output:

            []


    ============================================================
                    TIME COMPLEXITY ANALYSIS
    ============================================================

    Let n represent the total number of elements in nums.

    FIRST LOOP:

        for (int i = 0; i < n; i++) {
            ...
        }

    The first loop traverses the entire array exactly once.

    Each iteration performs a constant amount of work:

        - Check whether the current element is non-zero.
        - Possibly copy the element.
        - Possibly increment j.

    Therefore:

        Time complexity = O(n)


    SECOND LOOP:

        for (int i = j; i < n; i++) {
            nums[i] = 0;
        }

    The second loop fills the remaining positions with zeroes.

    It executes at most n times.

    Therefore:

        Time complexity = O(n)


    OVERALL TIME COMPLEXITY:

        O(n) + O(n)

        O(2n)

        Removing the constant factor:

        O(n)

    FINAL TIME COMPLEXITY:

        O(n)


    ============================================================
                    SPACE COMPLEXITY ANALYSIS
    ============================================================

    We use only:

        int n;
        int j;
        int i;

    These are a constant number of integer variables.

    We do not create another array or vector.

    We modify the original array directly.

    Therefore:

        Auxiliary space complexity = O(1)

    FINAL SPACE COMPLEXITY:

        O(1)


    ============================================================
                    WHY NOT USE AN EXTRA ARRAY?
    ============================================================

    One possible approach is to create another vector.

    We could:

        1. Store all non-zero elements in a new vector.
        2. Append zeroes until the new vector reaches
           the original array size.
        3. Copy the result back to nums.

    However, this would require O(n) additional space.

    Our two-pointer approach is better because it performs
    the operation in-place using O(1) auxiliary space.


    ============================================================
                    WHY NOT USE REPEATED SHIFTING?
    ============================================================

    Another possible approach is to find every zero and shift
    all the elements after it one position to the left.

    However, repeatedly shifting elements can take O(n^2)
    time in the worst case.

    For example:

        [0, 0, 1, 2, 3]

    Repeated shifting would move the same elements multiple
    times.

    Our two-pointer approach processes the array linearly
    and takes O(n) time.


    ============================================================
                    INTERVIEW EXPLANATION
    ============================================================

    If the interviewer asks:

    "Explain your approach."

    You can say:

    "I use a two-pointer approach.

    The first pointer i traverses the array and finds
    non-zero elements.

    The second pointer j tracks the next available position
    where a non-zero element should be placed.

    Whenever I encounter a non-zero element, I copy it
    to nums[j] and increment j.

    After processing the entire array, all non-zero elements
    are at the beginning in their original relative order.

    The remaining positions start from index j, so I fill
    them with zeroes.

    This modifies the original array in-place.

    The time complexity is O(n), because both loops
    collectively perform linear work.

    The auxiliary space complexity is O(1), because I use
    only a constant number of variables."


    ============================================================
                    IMPORTANT TAKEAWAYS
    ============================================================

    1. This problem uses the two-pointer technique.

    2. Pointer i traverses the entire array.

    3. Pointer j tracks the next available position for
       a non-zero element.

    4. Pointer i moves in every iteration.

    5. Pointer j moves only when a non-zero element is found.

    6. We copy non-zero elements to the beginning of the
       original array.

    7. The second loop fills all remaining positions
       with zeroes.

    8. The original relative order of non-zero elements
       is preserved because we process from left to right.

    9. The solution is in-place.

    10. Time complexity is O(n).

    11. Auxiliary space complexity is O(1).

    12. Two-pointer techniques are commonly used in array
        problems to reduce unnecessary operations.


    ============================================================
                        FINAL SOLUTION
    ============================================================
*/

#include <vector>
using namespace std;

class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int n = nums.size();
        int j = 0;

        for (int i = 0; i < n; i++) {
            if (nums[i] != 0) {
                nums[j] = nums[i];
                j++;
            }
        }

        for (int i = j; i < n; i++) {
            nums[i] = 0;
        }
    }
};