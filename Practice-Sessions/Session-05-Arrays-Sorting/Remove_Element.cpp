
/*
===============================================================================
LEETCODE #27 — REMOVE ELEMENT
COMPLETE C++ REVISION DOCUMENT
TOPIC: ARRAYS | TWO POINTERS | IN-PLACE MODIFICATION
===============================================================================


1. PROBLEM STATEMENT
-------------------------------------------------------------------------------

You are given:

    1. An integer array nums.
    2. An integer val.

Your task is to remove all occurrences of val from nums IN-PLACE.

You must return the number of elements in nums that are NOT equal to val.

IMPORTANT REQUIREMENTS:

    - You must modify the original array.
    - You cannot create another array to store the answer.
    - The relative order of the remaining elements may be changed,
      but it is not required to change.
    - The first k positions of nums must contain the elements
      that are not equal to val.
    - The remaining positions do not matter.
    - Return k, the number of valid elements.


EXAMPLE 1:

    Input:

        nums = [3, 2, 2, 3]
        val = 3

    Output:

        2

    Explanation:

        The elements equal to 3 must be removed.

        The modified array can be:

            [2, 2, _, _]

        The first 2 positions contain the valid elements.

        Therefore:

            k = 2


EXAMPLE 2:

    Input:

        nums = [0, 1, 2, 2, 3, 0, 4, 2]
        val = 2

    Output:

        5

    Explanation:

        The elements equal to 2 must be removed.

        One valid modified array is:

            [0, 1, 3, 0, 4, _, _, _]

        The first 5 positions contain the valid elements.

        Therefore:

            k = 5


2. UNDERSTANDING THE ACTUAL REQUIREMENT
-------------------------------------------------------------------------------

Before thinking about code, understand what "remove in-place" means.

Suppose:

    nums = [3, 2, 2, 3]

    val = 3

We want to remove every occurrence of 3.

The logical result should be:

    [2, 2]

However, the problem does NOT require us to physically shrink
the vector's size.

Instead, we must:

    1. Move all valid elements to the beginning.
    2. Count how many valid elements exist.
    3. Return that count.

The resulting vector might internally look like:

    [2, 2, 2, 3]

That is still acceptable if the first two positions contain
the correct elements.

Why?

Because the judge checks the first k positions.

The remaining positions are irrelevant.

IMPORTANT:

    We are not required to call nums.erase().

    We are not required to create a new vector.

    We only need to overwrite the beginning of the existing vector.


3. IDENTIFYING THE DSA PATTERN
-------------------------------------------------------------------------------

The primary pattern is:

    TWO POINTERS

More specifically:

    READ POINTER + WRITE POINTER

We use two indexes:

    i = Read pointer
    j = Write pointer

Their responsibilities are different.


A. READ POINTER — i

    i scans the original array from left to right.

    It examines every element.

    It answers:

        Is this element equal to val?


B. WRITE POINTER — j

    j identifies the next position where a valid element should be placed.

    Whenever we find an element that is not equal to val,
    we write it at nums[j].

    Then we increase j.

The important relationship:

    i explores the array.

    j builds the valid prefix.


4. YOUR ACCEPTED SOLUTION
-------------------------------------------------------------------------------

Your original accepted implementation:

class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int n = nums.size();
        int j = 0;

        for (int i = 0; i < n; i ++) {
            if (nums[i] != val) {
                nums[j] = nums[i];
                j ++;
            }
        }

        return j;
    }
};

This is the exact implementation you submitted.

It is already optimal in terms of asymptotic time and auxiliary space.

Let's understand how it works.


5. YOUR PROBLEM-SOLVING APPROACH
-------------------------------------------------------------------------------

Your approach follows a simple but powerful idea:

    Keep every valid element at the beginning of the array.

You do not need to physically delete elements.

Instead, you overwrite positions that are no longer needed.

Let's understand your approach step by step.

STEP 1 — STORE THE ARRAY SIZE

    int n = nums.size();

This stores the original number of elements.

Example:

    nums = [0, 1, 2, 2, 3, 0, 4, 2]

    n = 8


STEP 2 — INITIALIZE THE WRITE POINTER

    int j = 0;

This is one of the most important lines.

Initially:

    j = 0

Why?

Because the first valid element, if one exists, must be placed
at index 0.

Think of j as:

    The next available position for a valid element.


STEP 3 — TRAVERSE THE ARRAY

    for (int i = 0; i < n; i ++) {

The variable i visits every position.

Initially:

    i = 0

Then:

    i = 1
    i = 2
    i = 3

And so on, until the original array has been completely examined.


STEP 4 — CHECK WHETHER THE CURRENT ELEMENT IS VALID

    if (nums[i] != val) {

There are two possible situations.


CASE A — CURRENT ELEMENT IS NOT EQUAL TO val

The element should remain in the valid portion.

Execute:

    nums[j] = nums[i];

This places the current valid element at the next available
write position.

Then:

    j ++;

This advances the write pointer.

We have placed one additional valid element.


CASE B — CURRENT ELEMENT IS EQUAL TO val

The condition becomes false.

Nothing happens.

We do not move j.

We simply continue to the next element using the for loop.

Why?

Because the current element should not appear in the valid prefix.


STEP 5 — RETURN j

    return j;

This is extremely important.

The variable j counts how many valid elements we have placed.

Therefore:

    j = number of elements not equal to val.

And that is exactly what the problem asks us to return.


6. THE MOST IMPORTANT CONCEPT — WHAT DOES j REPRESENT?
-------------------------------------------------------------------------------

This deserves special attention.

In your solution:

    j = 0

And whenever we find a valid element:

    nums[j] = nums[i];
    j ++;

Therefore:

    j represents the COUNT of valid elements.

It also represents:

    The index of the next available position in the valid prefix.

It does NOT represent the index of the last valid element.

Example:

    nums = [4, 2, 4, 1, 4]

    val = 4

After processing:

    nums = [2, 1, 4, 1, 4]

The valid prefix is:

    [2, 1]

Here:

    j = 2

The last valid element is at index:

    j - 1 = 1

The next available position is:

    index j = 2

The number of valid elements is:

    2

Therefore:

    return j;

NOT:

    return j - 1;


IMPORTANT DIFFERENCE:

    j = number of valid elements.

    j - 1 = index of the last valid element, if one exists.


7. COMPLETE DRY RUN — EXAMPLE 1
-------------------------------------------------------------------------------

INPUT:

    nums = [3, 2, 2, 3]

    val = 3

INITIALIZATION:

    n = 4

    j = 0

    nums = [3, 2, 2, 3]


ITERATION 1:

    i = 0

    Current element:

        nums[0] = 3

    Compare:

        nums[0] != val

        3 != 3

        FALSE

    The element must be ignored.

    No assignment.

    j remains:

        j = 0

    Array:

        [3, 2, 2, 3]


ITERATION 2:

    i = 1

    Current element:

        nums[1] = 2

    Compare:

        2 != 3

        TRUE

    This element is valid.

    Execute:

        nums[j] = nums[i];

        nums[0] = nums[1];

    Array becomes:

        [2, 2, 2, 3]

    Now:

        j ++;

        j = 1


ITERATION 3:

    i = 2

    Current element:

        nums[2] = 2

    Compare:

        2 != 3

        TRUE

    This element is valid.

    Execute:

        nums[j] = nums[i];

        nums[1] = nums[2];

    Array:

        [2, 2, 2, 3]

    Now:

        j = 2


ITERATION 4:

    i = 3

    Current element:

        nums[3] = 3

    Compare:

        3 != 3

        FALSE

    Ignore this element.

    j remains:

        j = 2


LOOP TERMINATES.

Return:

    j = 2


FINAL RESULT:

    k = 2

    Valid prefix:

        [2, 2]


8. COMPLETE DRY RUN — EXAMPLE 2
-------------------------------------------------------------------------------

INPUT:

    nums = [0, 1, 2, 2, 3, 0, 4, 2]

    val = 2

INITIALIZATION:

    n = 8

    j = 0


ITERATION 1:

    i = 0

    nums[0] = 0

    0 != 2

    TRUE

    nums[j] = nums[i]

    nums[0] = 0

    j = 1

    Array:

        [0, 1, 2, 2, 3, 0, 4, 2]


ITERATION 2:

    i = 1

    nums[1] = 1

    1 != 2

    TRUE

    nums[1] = nums[1]

    j = 2

    Array:

        [0, 1, 2, 2, 3, 0, 4, 2]


ITERATION 3:

    i = 2

    nums[2] = 2

    2 != 2

    FALSE

    Ignore it.

    j = 2


ITERATION 4:

    i = 3

    nums[3] = 2

    2 != 2

    FALSE

    Ignore it.

    j = 2


ITERATION 5:

    i = 4

    nums[4] = 3

    3 != 2

    TRUE

    Execute:

        nums[2] = nums[4];

    Array:

        [0, 1, 3, 2, 3, 0, 4, 2]

    j = 3


ITERATION 6:

    i = 5

    nums[5] = 0

    0 != 2

    TRUE

    Execute:

        nums[3] = nums[5];

    Array:

        [0, 1, 3, 0, 3, 0, 4, 2]

    j = 4


ITERATION 7:

    i = 6

    nums[6] = 4

    4 != 2

    TRUE

    Execute:

        nums[4] = nums[6];

    Array:

        [0, 1, 3, 0, 4, 0, 4, 2]

    j = 5


ITERATION 8:

    i = 7

    nums[7] = 2

    2 != 2

    FALSE

    Ignore it.

    j remains 5.


LOOP TERMINATES.

Return:

    5

FINAL VALID PREFIX:

    [0, 1, 3, 0, 4]

The elements after index 4 do not matter.


9. DETAILED DRY RUN TABLE
-------------------------------------------------------------------------------

Input:

    nums = [0, 1, 2, 2, 3, 0, 4, 2]

    val = 2


| i | nums[i] | Valid? | Write operation | j after iteration |
|---:|---:|---|---|---:|
| 0 | 0 | Yes | nums[0] = 0 | 1 |
| 1 | 1 | Yes | nums[1] = 1 | 2 |
| 2 | 2 | No | None | 2 |
| 3 | 2 | No | None | 2 |
| 4 | 3 | Yes | nums[2] = 3 | 3 |
| 5 | 0 | Yes | nums[3] = 0 | 4 |
| 6 | 4 | Yes | nums[4] = 4 | 5 |
| 7 | 2 | No | None | 5 |

Final result:

    j = 5

    Valid prefix:

        [0, 1, 3, 0, 4]


10. HOW THE TWO POINTERS MOVE
-------------------------------------------------------------------------------

Let's visualize the two pointers.

Input:

    [0, 1, 2, 2, 3, 0, 4, 2]

    val = 2


Initially:

    i
    |
    v
    [0, 1, 2, 2, 3, 0, 4, 2]

    j
    |
    v
    [0, 1, 2, 2, 3, 0, 4, 2]


After processing 0:

    i moves forward.

    j moves forward because 0 is valid.


After processing 1:

    i moves forward.

    j moves forward because 1 is valid.


After processing 2:

    i moves forward.

    j stays in place because 2 must be removed.


After processing the next 2:

    i moves forward.

    j stays in place again.


After processing 3:

    i moves forward.

    j moves forward because 3 is valid.

    The value 3 overwrites the earlier invalid position.


GENERAL RULE:

    i ALWAYS moves forward.

    j moves forward ONLY when a valid element is found.

This is the central idea of your implementation.


11. WHY DOES OVERWRITING WORK?
-------------------------------------------------------------------------------

A common question is:

    If we overwrite nums[j], are we losing an element?

Let's understand.

Our write pointer always satisfies:

    j <= i

Why?

Initially:

    i = 0
    j = 0

Whenever a valid element is found:

    j increases by one.

But i also advances on every iteration.

Whenever an invalid element is found:

    j does not increase.

Therefore, j can never move ahead of i.

This means:

    The write position is always at or behind the current read position.

When:

    j < i

We have already examined the position j.

Its original value was either:

    1. Equal to val, or
    2. An earlier position that is no longer needed.

Therefore, overwriting it cannot destroy an unprocessed element.

When:

    j == i

We are simply assigning an element to itself.

That is also safe.


12. LOOP INVARIANTS
-------------------------------------------------------------------------------

Loop invariants are conditions that remain true throughout the loop.

They help us prove that our algorithm works.


INVARIANT 1 — READ POINTER

    All positions before i have already been examined.

    The current iteration examines nums[i].


INVARIANT 2 — VALID PREFIX

    All positions from 0 to j - 1 contain valid elements.

    In other words:

        nums[0 ... j-1] != val

    Every element in this prefix is not equal to val.


INVARIANT 3 — WRITE POINTER

    j represents the number of valid elements found so far.

    It also identifies the next position where a valid element
    should be written.


INVARIANT 4 — POINTER RELATIONSHIP

    j <= i

    The write pointer never moves ahead of the read pointer.


INVARIANT 5 — PRESERVATION OF VALID ELEMENTS

    The valid elements are copied into the prefix in the same
    relative order in which they appear in the input.

This means your algorithm preserves the relative order of valid elements.


13. CORRECTNESS PROOF
-------------------------------------------------------------------------------

We want to prove that the algorithm returns the number of elements
not equal to val and places all those elements in the first j positions.

BASE CASE:

    Initially:

        i = 0
        j = 0

    No elements have been examined.

    The valid prefix is empty.

    Therefore, the invariants hold.


INDUCTIVE STEP:

    Assume the first i elements have been processed correctly.

    The first j positions contain exactly the valid elements
    found so far.

    Now examine nums[i].

    CASE A — nums[i] == val

        The current element must not be included.

        We do not write it.

        j remains unchanged.

        The valid prefix remains correct.

    CASE B — nums[i] != val

        The current element must be included.

        We write it at nums[j].

        Then we increase j.

        The valid prefix now contains one additional valid element.

    In both cases, the algorithm preserves the invariants.


TERMINATION:

    The loop ends when:

        i == n

    Every element has been examined.

    Every element not equal to val has been copied into the prefix.

    Since j was increased exactly once for each valid element,
    j equals the total number of valid elements.

Therefore:

    return j;

returns the correct answer.

Hence, the algorithm is correct.


14. TIME COMPLEXITY
-------------------------------------------------------------------------------

Let n represent the number of elements in nums.

Your loop:

    for (int i = 0; i < n; i ++)

visits every element exactly once.

Inside the loop:

    1. One comparison is performed.
    2. If the element is valid, one assignment and one increment occur.

Each operation takes constant time:

    O(1)

The loop executes n times.

Therefore:

    O(n)


FINAL TIME COMPLEXITY:

    O(n)


IMPORTANT:

    We do not use nested loops.

    We do not shift all remaining elements every time we encounter val.

    Every element is processed only once.


15. SPACE COMPLEXITY
-------------------------------------------------------------------------------

Your solution uses only a few variables:

    n
    i
    j

No additional array is created.

No stack is created.

No queue is created.

No dynamic data structure grows with n.

Therefore:

    Auxiliary space = O(1)


FINAL SPACE COMPLEXITY:

    O(1)


This is one of the most important properties of your solution:

    O(n) time
    O(1) auxiliary space

It modifies the original array directly.


16. IMPORTANT EDGE CASES
-------------------------------------------------------------------------------

CASE 1 — NO OCCURRENCE OF val

    Input:

        nums = [1, 2, 3, 4]
        val = 5

    Every element is valid.

    The array remains unchanged.

    Return:

        4

    Here j reaches n.


CASE 2 — ALL ELEMENTS EQUAL val

    Input:

        nums = [3, 3, 3, 3]
        val = 3

    Every element is ignored.

    j remains 0.

    Return:

        0


CASE 3 — EMPTY ARRAY

    Input:

        nums = []
        val = 3

    n = 0.

    The loop never executes.

    Return:

        0

    Your implementation handles this correctly.


CASE 4 — SINGLE VALID ELEMENT

    Input:

        nums = [7]
        val = 3

    The element is valid.

    nums[0] = nums[0].

    j becomes 1.

    Return:

        1


CASE 5 — SINGLE ELEMENT EQUAL TO val

    Input:

        nums = [3]
        val = 3

    The element is ignored.

    j remains 0.

    Return:

        0


CASE 6 — val AT THE BEGINNING

    Input:

        nums = [3, 1, 2, 4]
        val = 3

    The first valid element overwrites index 0.

    Final valid prefix:

        [1, 2, 4]

    Return:

        3


CASE 7 — val AT THE END

    Input:

        nums = [1, 2, 3, 4, 3]
        val = 3

    The valid elements already appear mostly in the correct positions.

    Return:

        3


CASE 8 — CONSECUTIVE INVALID ELEMENTS

    Input:

        nums = [1, 3, 3, 3, 2]
        val = 3

    The write pointer stays still while the read pointer continues.

    When 2 is found, it overwrites the first invalid position.

    Final valid prefix:

        [1, 2]

    Return:

        2


17. COMMON MISTAKES
-------------------------------------------------------------------------------

MISTAKE 1 — INCREASING j EVEN WHEN AN ELEMENT IS INVALID

Incorrect:

    if (nums[i] != val) {
        nums[j] = nums[i];
    }

    j ++;

Why wrong?

    j would increase even when the current element should be ignored.

    It would no longer count valid elements.

Correct:

    if (nums[i] != val) {
        nums[j] = nums[i];
        j ++;
    }


MISTAKE 2 — RETURNING n

Incorrect:

    return n;

Why wrong?

    n is the original array size.

    We need the number of elements that remain valid.

Correct:

    return j;


MISTAKE 3 — RETURNING j - 1

Incorrect:

    return j - 1;

Why wrong?

    j already represents the number of valid elements.

    j - 1 represents the last valid index, if a valid element exists.

Correct:

    return j;


MISTAKE 4 — USING AN EXTRA ARRAY

For example:

    vector<int> ans;

This could solve a different version of the problem, but it would
not satisfy the in-place requirement with O(1) auxiliary space.

Your solution avoids this.


MISTAKE 5 — USING erase() REPEATEDLY

A possible approach:

    for (...) {
        if (nums[i] == val) {
            nums.erase(nums.begin() + i);
        }
    }

This is problematic because:

    - Removing an element shifts the remaining elements.
    - Index positions change.
    - Elements can be skipped if i is advanced incorrectly.
    - Repeated shifting can lead to O(n^2) time.

Your two-pointer approach avoids repeated shifting.


MISTAKE 6 — THINKING THE VECTOR MUST PHYSICALLY SHRINK

The problem only requires the first k elements to be valid.

You do not need to change nums.size().

The returned k tells the judge which prefix matters.


MISTAKE 7 — MOVING j WHEN AN INVALID ELEMENT IS FOUND

Why wrong?

    j must point to the next position available for a valid element.

    An invalid element does not occupy a position in the valid prefix.

Therefore, j must remain unchanged.


18. A DIFFERENT APPROACH — REVERSE-END SWAPPING
-------------------------------------------------------------------------------

During your learning process, you also considered moving target elements
toward the end of the array.

That is another valid idea.

For example:

    nums = [3, 2, 2, 3]

    val = 3

We can use two pointers:

    i = 0
    j = n - 1

If nums[i] == val, we can replace it with nums[j] and decrease j.

This moves a target element toward the unused end.

However, there are two important differences.

A. The relative order of valid elements may change.

B. We must carefully manage the right boundary and return the correct
   valid-prefix length.

The read/write approach you eventually implemented is simpler when
preserving relative order is convenient.

Your final solution is therefore an excellent choice.


19. WHY YOUR SOLUTION IS OPTIMAL
-------------------------------------------------------------------------------

Let's examine whether we can improve its complexity.

TIME:

    Your algorithm visits every element.

    O(n) is optimal because, in the general case, we must inspect
    every element to determine whether it equals val.

SPACE:

    Your algorithm uses O(1) auxiliary space.

    We cannot improve asymptotically below constant auxiliary space.

Therefore:

    Time: O(n)
    Space: O(1)

This is asymptotically optimal for this problem.

IMPORTANT:

    There are alternative implementations that may reduce the number
    of writes by swapping elements from the end.

    However, your implementation already has optimal asymptotic
    complexity and preserves relative order.

There is no need to complicate it.


20. INTERVIEW-READY EXPLANATION
-------------------------------------------------------------------------------

If an interviewer asks you to explain your solution, you can say:

"I use two pointers to modify the array in-place.

The first pointer, i, traverses the entire array.

The second pointer, j, tracks the next position where an element
not equal to the target value should be written.

For every element, I check whether it is different from val.

If it is different, I copy it to nums[j] and increment j.

If it equals val, I simply skip it and leave j unchanged.

After traversing the array, j represents the total number of valid
elements and therefore the length of the valid prefix.

The algorithm takes O(n) time because I traverse the array once,
and O(1) auxiliary space because I modify the original array directly."


21. POSSIBLE INTERVIEW FOLLOW-UP QUESTIONS
-------------------------------------------------------------------------------

Q1. What is the purpose of i?

A. It is the read pointer. It examines every element in the array.

Q2. What is the purpose of j?

A. It is the write pointer. It identifies the next position for
   a valid element.

Q3. Why does j not increase when nums[i] == val?

A. Because that element is not part of the valid prefix.

Q4. Why do you return j?

A. Because j counts exactly how many valid elements were written.

Q5. Does the vector physically shrink?

A. No. The problem only requires the first k positions to contain
   valid elements.

Q6. Why is your solution in-place?

A. It modifies the original vector without creating another array.

Q7. What is the time complexity?

A. O(n), because every element is examined once.

Q8. What is the auxiliary space complexity?

A. O(1), because only a constant number of variables are used.

Q9. Does your solution preserve the relative order of valid elements?

A. Yes. It scans from left to right and writes valid elements
   in the same order.

Q10. Can j ever become greater than i?

A. No. j increases only when an element is processed, and i increases
   on every iteration. Therefore, j <= i throughout the loop.

Q11. What happens if every element equals val?

A. No write occurs, j remains zero, and the algorithm returns zero.

Q12. What happens if no element equals val?

A. Every element is copied to its original position, j reaches n,
   and the algorithm returns n.

Q13. Why not use erase()?

A. Repeated erase operations can shift elements and lead to
   O(n^2) time.

Q14. Is this the same pattern as Remove Duplicates from Sorted Array?

A. They share the read/write two-pointer pattern, but the condition
   deciding whether an element is valid is different.

Q15. What is the difference between j and j - 1?

A. j is the number of valid elements and the next write position.
   j - 1 is the index of the last valid element, if one exists.


22. CONNECTION TO LEETCODE #26 — REMOVE DUPLICATES FROM SORTED ARRAY
-------------------------------------------------------------------------------

This is an especially useful connection because you also solved
LeetCode #26.

Both problems use:

    Read pointer + Write pointer

However, the validity conditions are different.


PROBLEM #27 — REMOVE ELEMENT

Condition:

    nums[i] != val

If true:

    nums[j] = nums[i];
    j ++;


PROBLEM #26 — REMOVE DUPLICATES FROM SORTED ARRAY

Condition:

    nums[i] != nums[j]

If true:

    j ++;
    nums[j] = nums[i];


The main difference:

    #27:

        j represents the count of valid elements and the next write index.

    #26:

        j represents the index of the last unique element.


This is a very important distinction.

Do not blindly copy pointer logic from one problem to another.

Understand what each pointer represents in the specific algorithm.


23. RELATED DSA PATTERNS
-------------------------------------------------------------------------------

This problem helps build a foundation for:

    1. Remove Duplicates from Sorted Array.
    2. Move Zeroes.
    3. Sort Array By Parity.
    4. Partition Array.
    5. In-place filtering.
    6. Stable compaction.
    7. Read/write pointer techniques.

The common idea is:

    Traverse the array with one pointer.

    Maintain a boundary for the valid portion using another pointer.

    Write valid elements into the prefix.


24. WHAT THIS PROBLEM TAUGHT YOU
-------------------------------------------------------------------------------

There are several important lessons here.

1. UNDERSTANDING IN-PLACE MODIFICATION

   You do not always need to physically delete an element.

   Sometimes overwriting is enough.

2. TWO-POINTER THINKING

   One pointer reads.

   Another pointer writes.

3. POINTER RESPONSIBILITIES

   The two pointers do not have to move at the same speed.

   i moves every iteration.

   j moves only when a valid element is found.

4. PREFIX CONSTRUCTION

   You learned how to build a valid prefix while scanning an array.

5. COMPLEXITY OPTIMIZATION

   Instead of repeatedly deleting and shifting elements,
   you process the array once.

6. RETURN VALUE UNDERSTANDING

   The problem asks for a count, not the last valid index.

7. INVARIANT-BASED REASONING

   You can explain why overwriting earlier positions is safe.


25. FINAL REVISION CHECKLIST
-------------------------------------------------------------------------------

Before considering this problem fully mastered, make sure you can answer:

[ ] What does in-place modification mean?

[ ] Why does the vector not need to physically shrink?

[ ] What is the purpose of i?

[ ] What is the purpose of j?

[ ] Why does i move on every iteration?

[ ] Why does j move only when a valid element is found?

[ ] What exactly does j represent?

[ ] Why do we return j rather than j - 1?

[ ] Why is overwriting nums[j] safe?

[ ] Can j ever move ahead of i?

[ ] Does the solution preserve the order of valid elements?

[ ] Why is the time complexity O(n)?

[ ] Why is the auxiliary space complexity O(1)?

[ ] How is this problem related to LeetCode #26?

[ ] Can you explain the entire solution without looking at the code?


26. FINAL SUMMARY
-------------------------------------------------------------------------------

PROBLEM:

    LeetCode #27 — Remove Element

PATTERN:

    Two Pointers — Read Pointer + Write Pointer

VARIABLES:

    n = Original array size.

    i = Read pointer.

    j = Write pointer and count of valid elements.

CORE CONDITION:

    nums[i] != val

WHEN THE CONDITION IS TRUE:

    nums[j] = nums[i];

    j ++;


WHEN THE CONDITION IS FALSE:

    Do nothing.

    j remains unchanged.


RETURN:

    return j;


TIME COMPLEXITY:

    O(n)


AUXILIARY SPACE COMPLEXITY:

    O(1)


MOST IMPORTANT OBSERVATION:

    j represents the number of valid elements, not the index of the
    last valid element.


FINAL TAKEAWAY:

    Instead of physically deleting unwanted elements and shifting
    the remaining array, use a read pointer to examine elements
    and a write pointer to construct the valid prefix in-place.

===============================================================================
END OF REVISION DOCUMENT
===============================================================================
*/
