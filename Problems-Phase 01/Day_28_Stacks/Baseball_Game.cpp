
/*
================================================================

                    LEETCODE #682
                     BASEBALL GAME

================================================================

Problem Link:
https://leetcode.com/problems/baseball-game/

Difficulty: Easy
Primary Topic: Stack
Language: C++

Related Concepts:
- Stack (LIFO)
- Simulation
- String Processing
- Integer Conversion
- STL Stack
- Conditional Statements

================================================================
1. PROBLEM STATEMENT
================================================================

You are given a list of strings called operations.

Each string represents an operation in a baseball game.

The operations can be of four different types:

1. INTEGER:
   An integer x.
   Record a new score of x.

2. "+":
   Record a new score that is the sum of the previous
   two valid scores.

3. "D":
   Record a new score that is double the previous
   valid score.

4. "C":
   Invalidate the previous valid score and remove it.

After processing all operations, return the sum of all
the remaining valid scores.

IMPORTANT:

- Every operation is guaranteed to be valid.
- There will always be enough previous scores for
  operations "+" and "D".
- Operation "C" will always have a previous score to remove.

================================================================
2. UNDERSTANDING THE PROBLEM
================================================================

We need to maintain a collection of valid scores.

The important observation is that the operations
frequently require us to access the most recently
recorded scores.

For example:

- "C" removes the most recent score.
- "D" uses the most recent score.
- "+" uses the previous two scores.

This behavior is closely related to the STACK data
structure.

A stack follows the LIFO principle:

LIFO = Last In, First Out.

The most recently inserted element is the first
element that can be accessed or removed.

Therefore, a stack is a suitable data structure
for this problem.

================================================================
3. STACK OPERATIONS USED
================================================================

We use the C++ STL stack:

    stack<int> s;

The following operations are important:

1. push(value)

   Inserts an element at the top of the stack.

   Example:
       s.push(10);

2. top()

   Returns the element currently present at the top.

   Example:
       int x = s.top();

3. pop()

   Removes the top element from the stack.

   IMPORTANT:
   pop() does not return the removed element.

4. empty()

   Checks whether the stack is empty.

   Returns true if the stack contains no elements.

5. size()

   Returns the number of elements in the stack.

All these basic stack operations take O(1) time.

================================================================
4. APPROACH: STACK SIMULATION
================================================================

We simulate every operation using a stack.

We process the operations array from left to right.

For every operation, we check which of the four
possible operations it represents.

---------------------------------------------------------------
CASE 1: OPERATION "C"
---------------------------------------------------------------

If the current operation is "C", we need to invalidate
the most recently recorded score.

The most recent score is present at the top of the stack.

Therefore, we simply call:

    s.pop();

Example:

Stack:

    [10, 20, 30]

Operation:

    "C"

After removing the top element:

    [10, 20]

The score 30 is invalidated.

---------------------------------------------------------------
CASE 2: OPERATION "D"
---------------------------------------------------------------

If the current operation is "D", we need to record
double the previous valid score.

The previous valid score is present at the top.

First, access the top element:

    int el = s.top();

Then multiply it by 2:

    el *= 2;

Finally, insert the new score:

    s.push(el);

Example:

Stack:

    [10, 20]

Operation:

    "D"

Previous valid score = 20

New score:

    20 * 2 = 40

Updated stack:

    [10, 20, 40]

IMPORTANT:

We do not remove the previous score.

We only insert a new score calculated using it.

---------------------------------------------------------------
CASE 3: OPERATION "+"
---------------------------------------------------------------

If the current operation is "+", we need to record
the sum of the previous two valid scores.

The top element represents the most recent score.

The element immediately below it represents the
second most recent score.

We need to access both elements.

However, a standard stack does not provide direct
access to the second element.

Therefore, we temporarily remove the top element.

Consider:

    Stack = [10, 20, 30]

First, store the top element:

    int num1 = s.top();

    num1 = 30

Then remove it:

    s.pop();

Now the new top element is 20.

Store it:

    int num2 = s.top();

    num2 = 20

Calculate the sum:

    int sum = num1 + num2;

    sum = 30 + 20 = 50

Now restore the previously removed element:

    s.push(num1);

Finally, insert the new sum:

    s.push(sum);

Final stack:

    [10, 20, 30, 50]

IMPORTANT OBSERVATION:

We temporarily remove the most recent score only
to access the second most recent score.

After calculating the sum, we restore the original
score before inserting the new sum.

The previous valid scores must remain unchanged.

---------------------------------------------------------------
CASE 4: INTEGER OPERATION
---------------------------------------------------------------

If the operation is not "C", "D", or "+", it must
represent a new integer score.

However, the operations array is:

    vector<string>

Therefore, the numeric value is initially stored
as a string.

We need to convert it into an integer.

For this purpose, we use:

    stoi()

stoi() converts a numeric string into an integer.

Example:

    string number = "25";

    int value = stoi(number);

    value = 25

After conversion, insert the score into the stack:

    s.push(value);

This also supports negative integer strings.

================================================================
5. COMPLETE C++ IMPLEMENTATION
================================================================

*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    int calPoints(vector<string>& operations) {

        // Creating a stack to maintain valid scores.

        stack<int> s;

        // Number of operations.

        int n = operations.size();

        // Process every operation.

        for (int i = 0; i < n; i++) {

            // ------------------------------------------------
            // CASE 1: CANCEL THE PREVIOUS VALID SCORE
            // ------------------------------------------------

            if (operations[i] == "C") {

                // Remove the most recent valid score.

                s.pop();
            }

            // ------------------------------------------------
            // CASE 2: DOUBLE THE PREVIOUS VALID SCORE
            // ------------------------------------------------

            else if (operations[i] == "D") {

                // Access the most recent valid score.

                int el = s.top();

                // Double the score.

                el *= 2;

                // Insert the new score.

                s.push(el);
            }

            // ------------------------------------------------
            // CASE 3: SUM THE PREVIOUS TWO VALID SCORES
            // ------------------------------------------------

            else if (operations[i] == "+") {

                // Store the most recent valid score.

                int num1 = s.top();

                // Temporarily remove it to access
                // the second most recent valid score.

                s.pop();

                // Access the second most recent score.

                int num2 = s.top();

                // Calculate the sum of both scores.

                int sum = num1 + num2;

                // Restore the previously removed score.

                s.push(num1);

                // Insert the newly calculated score.

                s.push(sum);
            }

            // ------------------------------------------------
            // CASE 4: NEW INTEGER SCORE
            // ------------------------------------------------

            else {

                // Convert the numeric string into an integer.

                int validInt = stoi(operations[i]);

                // Insert the new score.

                s.push(validInt);
            }
        }

        // ----------------------------------------------------
        // CALCULATE THE SUM OF ALL VALID SCORES
        // ----------------------------------------------------

        int ans = 0;

        // Process the stack until it becomes empty.

        while (!s.empty()) {

            // Access the top score.

            int elem = s.top();

            // Add the score to the final answer.

            ans += elem;

            // Remove the processed score.

            s.pop();
        }

        // Return the sum of all remaining valid scores.

        return ans;
    }
};


/*
================================================================
6. DETAILED DRY RUN
================================================================

Consider the following example:

operations = ["5", "2", "C", "D", "+"]

We will process every operation one by one.

Initially:

    Stack = []

    ans = 0

---------------------------------------------------------------
STEP 1: OPERATION "5"
---------------------------------------------------------------

"5" is neither "C", "D", nor "+".

Therefore, it represents a new integer score.

Convert:

    stoi("5") = 5

Push 5 into the stack.

Stack:

    [5]

---------------------------------------------------------------
STEP 2: OPERATION "2"
---------------------------------------------------------------

"2" represents another integer score.

Convert:

    stoi("2") = 2

Push 2.

Stack:

    [5, 2]

---------------------------------------------------------------
STEP 3: OPERATION "C"
---------------------------------------------------------------

"C" means cancel the previous valid score.

The top element is 2.

Remove it:

    s.pop();

Stack:

    [5]

---------------------------------------------------------------
STEP 4: OPERATION "D"
---------------------------------------------------------------

"D" means double the previous valid score.

Current top:

    5

Calculate:

    5 * 2 = 10

Push 10.

Stack:

    [5, 10]

---------------------------------------------------------------
STEP 5: OPERATION "+"
---------------------------------------------------------------

"+" means add the previous two valid scores.

Current stack:

    [5, 10]

Store the first score:

    num1 = 10

Remove it temporarily.

Stack:

    [5]

Store the second score:

    num2 = 5

Calculate:

    sum = 10 + 5

    sum = 15

Restore num1:

    s.push(10);

Push the sum:

    s.push(15);

Updated stack:

    [5, 10, 15]

---------------------------------------------------------------
FINAL CALCULATION
---------------------------------------------------------------

Now we calculate the sum of all valid scores.

Initially:

    ans = 0

Pop and add:

    ans = 0 + 15 = 15

Pop and add:

    ans = 15 + 10 = 25

Pop and add:

    ans = 25 + 5 = 30

Final stack:

    []

Final answer:

    30

EXPECTED OUTPUT:

    30

================================================================
7. TIME COMPLEXITY ANALYSIS
================================================================

Let:

    n = Number of operations.

---------------------------------------------------------------
PROCESSING THE OPERATIONS
---------------------------------------------------------------

We traverse the operations vector exactly once.

The loop executes n times.

Inside each iteration, we perform stack operations.

The following operations take O(1) time:

    s.push()
    s.pop()
    s.top()
    s.empty()

The integer conversion using stoi() also takes O(1)
with respect to the fixed-width integer representation
and input length is bounded for valid int values.

Therefore, processing all operations takes:

    O(n)

---------------------------------------------------------------
CALCULATING THE FINAL SUM
---------------------------------------------------------------

After processing all operations, we traverse the
remaining stack.

At most n scores can remain in the stack.

Every score is accessed and removed exactly once.

Therefore:

    O(n)

---------------------------------------------------------------
TOTAL TIME COMPLEXITY
---------------------------------------------------------------

Processing operations:

    O(n)

Calculating the final sum:

    O(n)

Total:

    O(n) + O(n) = O(n)

FINAL TIME COMPLEXITY:

    O(n)

================================================================
8. SPACE COMPLEXITY ANALYSIS
================================================================

We use one stack to store valid scores.

In the worst case, every operation could insert
a new score without removing any previous score.

Therefore, the stack can contain at most O(n) elements.

The remaining variables:

    int n
    int i
    int ans
    int el
    int num1
    int num2
    int sum
    int validInt

All require constant additional space.

Therefore:

    O(n) + O(1) = O(n)

FINAL AUXILIARY SPACE COMPLEXITY:

    O(n)

================================================================
9. IMPORTANT EDGE CASES
================================================================

CASE 1: Only one integer

    operations = ["10"]

    Final score = 10

CASE 2: Negative integer

    operations = ["-5", "-2"]

    Final score = -7

CASE 3: Double operation

    operations = ["5", "D"]

    Scores = [5, 10]

    Final score = 15

CASE 4: Cancel operation

    operations = ["5", "2", "C"]

    Scores = [5]

    Final score = 5

CASE 5: Multiple operations

    operations = ["5", "-2", "4", "C", "D", "9", "+", "+"]

    This tests cancellation, doubling, addition,
    negative values and multiple score updates.

================================================================
10. IMPORTANT INTERVIEW TAKEAWAYS
================================================================

1. A stack is useful when we repeatedly need access
   to the most recently inserted elements.

2. The LIFO principle makes stack suitable for
   operations involving previous scores.

3. stack::top() returns the top element but does not
   remove it.

4. stack::pop() removes the top element but does not
   return its value.

5. To access the second most recent element in a
   standard stack, we can temporarily pop the top,
   access the next element, and restore the first.

6. stoi() converts a numeric string into an integer.

7. An if-else-if-else chain ensures that only the
   matching operation is executed for each iteration.

8. Although we have a loop for processing operations
   and another loop for calculating the final sum,
   the total time complexity is O(n), not O(n^2).

9. Every stack operation used here takes O(1) time.

10. The overall auxiliary space complexity is O(n).

================================================================
11. SOLUTION SUMMARY
================================================================

Problem:
    LeetCode #682 - Baseball Game

Data Structure:
    Stack<int>

Approach:
    Stack Simulation

Time Complexity:
    O(n)

Auxiliary Space Complexity:
    O(n)

Main Concepts Learned:
    - LIFO
    - Stack operations
    - Conditional operation handling
    - Temporary removal and restoration
    - stoi()
    - Simulation
    - Complexity analysis

================================================================
                    END OF SOLUTION
================================================================

*/