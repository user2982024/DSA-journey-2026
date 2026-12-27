/*
===============================================================================
                       LEETCODE #1598 - CRAWLER LOG FOLDER
===============================================================================

Difficulty: Easy

Topics:
    - Stack
    - String
    - Simulation

Data Structure:
    - stack<string>

Approach:
    Stack-Based Simulation

Language:
    C++

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

The file system starts in the main folder, represented by the root directory.

We are given a list of logs describing the operations performed by a
file system crawler.

Each log represents one of three possible operations:

1. "../"

   Move to the parent folder.

   If we are already in the main/root folder, this operation does nothing.

2. "./"

   Remain in the current folder.

3. "x/"

   Move into a child folder named x.

We need to return the minimum number of operations required to move from
the current folder back to the main/root folder after processing all logs.

In other words:

    Return the current folder's depth relative to the root directory.

EXAMPLE 1:

    Input:

        logs = ["d1/", "d2/", "../", "d21/", "./"]

    Output:

        2

    Explanation:

        Initially:
            We are in the root folder.

        Operation 1:
            "d1/"
            Enter folder d1.

        Operation 2:
            "d2/"
            Enter folder d2 inside d1.

        Operation 3:
            "../"
            Move back to d1.

        Operation 4:
            "d21/"
            Enter folder d21 inside d1.

        Operation 5:
            "./"
            Remain in d21.

        Final location:

            root -> d1 -> d21

        We need 2 operations to return to root.

        Answer = 2


EXAMPLE 2:

    Input:

        logs = ["d1/", "d2/", "../", "d21/", "../", "../"]

    Output:

        1

    Explanation:

        Enter d1.
        Enter d2.
        Move back to d1.
        Enter d21.
        Move back to d1.
        Move back to root.

        Final location:

            root

        Wait: after the final operation, the crawler is already at root.

        Therefore, the answer is 0.

        The correct output for this sequence is 0.


EXAMPLE 3:

    Input:

        logs = ["d1/", "../", "../", "../"]

    Output:

        0

    Explanation:

        Enter d1.
        Move back to root.
        The remaining "../" operations do nothing because we are already
        at the root.

        Answer = 0.

IMPORTANT:

    The root directory is the starting point.

    We cannot move above the root directory.

===============================================================================
2. UNDERSTANDING THE CORE PROBLEM
===============================================================================

Before using a Stack, let's understand what we actually need to track.

We are moving through a folder structure.

Consider:

    root
      |
      d1
      |
      d2
      |
      d3

If we enter:

    d1/
    d2/
    d3/

Our current location becomes:

    root -> d1 -> d2 -> d3

The current depth is 3.

If we receive:

    "../"

We move one level upward:

    root -> d1 -> d2

The current depth becomes 2.

If we receive another:

    "../"

We move upward again:

    root -> d1

The current depth becomes 1.

Therefore, the problem is essentially asking us to simulate movement
through a folder hierarchy.

We need to support two important operations:

    1. Enter a child folder.
    2. Move to the parent folder.

The third operation, "./", does not change our location.

===============================================================================
3. WHY USE A STACK?
===============================================================================

A Stack is a linear data structure that follows:

    LIFO = Last In, First Out

This means:

    The last element inserted is the first element removed.

A Stack provides three important operations:

    push(value):
        Insert an element at the top.

    pop():
        Remove the top element.

    top():
        Access the top element.

For this problem, we can represent the current folder path using a Stack.

Whenever we enter a new folder:

    Push its name onto the Stack.

Whenever we move to the parent folder:

    Pop the current folder from the Stack.

Whenever we stay in the current folder:

    Do nothing.

This works because moving to a parent means undoing the most recent
folder entry.

EXAMPLE:

    Current path:

        root -> d1 -> d2 -> d3

    Stack:

        Bottom [d1, d2, d3] Top

If we move to the parent:

    Pop d3.

New path:

    root -> d1 -> d2

New Stack:

        Bottom [d1, d2] Top

The Stack naturally represents the path from root to the current folder.

IMPORTANT:

    We do not need to store the root directory inside the Stack.

    The root is represented by an empty Stack.

    Therefore:

        Empty Stack = We are at root.

        Stack size  = Current folder depth.

===============================================================================
4. UNDERSTANDING THE THREE OPERATIONS
===============================================================================

Our algorithm must handle three possible log values.

OPERATION 1: ENTER A CHILD FOLDER

Example:

    "d1/"

Meaning:

    Move into the folder named d1.

Our Stack operation:

    s.push(logs[i]);

Why?

Because we have entered one additional folder.

Example:

    Before:

        Stack = [d1, d2]

    Operation:

        "d3/"

    After:

        Stack = [d1, d2, d3]

    Depth increases from 2 to 3.

In our code:

    if (logs[i] != "../" && logs[i] != "./") {
        s.push(logs[i]);
    }

This condition identifies child-folder operations.

It says:

    If the current log is neither "../" nor "./",
    then it must represent entering a child folder.

Therefore, push it onto the Stack.

OPERATION 2: MOVE TO THE PARENT FOLDER

Example:

    "../"

Meaning:

    Move one directory level upward.

Our Stack operation:

    s.pop();

Why?

Because the current folder is represented by the top element.

Moving to its parent means removing that current folder from the path.

Example:

    Before:

        Stack = [d1, d2, d3]

    Operation:

        "../"

    After:

        Stack = [d1, d2]

    Depth decreases from 3 to 2.

However, we must handle one important condition:

    We cannot pop an empty Stack.

If the Stack is empty, we are already at root.

Another "../" operation must do nothing.

Therefore, our code checks:

    !s.empty()

This prevents calling pop() on an empty Stack.

OPERATION 3: REMAIN IN THE CURRENT FOLDER

Example:

    "./"

Meaning:

    Stay in the current folder.

No Stack operation is required.

Example:

    Before:

        Stack = [d1, d2]

    Operation:

        "./"

    After:

        Stack = [d1, d2]

The current depth remains 2.

Our code does not need an explicit condition for "./".

Why?

Because the first condition excludes "./", and the second condition
only handles "../".

Therefore, "./" automatically results in no operation.

===============================================================================
5. UNDERSTANDING OUR COMPLETE CODE
===============================================================================

Let's now understand every line of your implementation.

CLASS DECLARATION:

    class Solution {

This is the class structure required by LeetCode.

FUNCTION DECLARATION:

    int minOperations(vector<string>& logs)

The function receives:

    vector<string>& logs

This is a reference to a vector containing the folder operations.

It returns:

    int

Because the answer is the number of directory levels between the current
location and the root.

STACK DECLARATION:

    stack<string> s;

We create a Stack that stores folder names as strings.

Why string?

Because every log representing a child folder is a string.

For example:

    "d1/"
    "d2/"
    "images/"

The Stack stores these folder names as we enter them.

SIZE OF INPUT:

    int n = logs.size();

This stores the total number of operations.

For example:

    logs = ["d1/", "d2/", "../"]

    n = 3

FIRST LOOP:

    for (int i = 0; i < n; i ++) {

We traverse every log exactly once.

Each iteration processes one folder operation.

FIRST CONDITION:

    if (logs[i] != "../" && logs[i] != "./") {

Let's understand the logical operators.

    logs[i] != "../"

Means the current operation is not a parent-directory operation.

    logs[i] != "./"

Means the current operation is not a stay-in-current-directory
operation.

We use && (logical AND).

Therefore, both conditions must be true.

If both are true, the operation represents entering a child folder.

PUSH OPERATION:

    s.push(logs[i]);

We add the current child-folder operation to the top of the Stack.

For example:

    logs[i] = "d1/"

    Stack before:
        []

    Stack after:
        ["d1/"]

ELSE IF CONDITION:

    else if (!s.empty() && logs[i] == "../") {

This condition handles moving to the parent folder.

It contains two checks.

CHECK 1:

    !s.empty()

This ensures that the Stack contains at least one element.

If the Stack is empty, we are at the root directory.

We must not remove anything.

CHECK 2:

    logs[i] == "../"

This verifies that the current operation is a parent-directory operation.

Both conditions must be true.

POP OPERATION:

    s.pop();

We remove the current folder from the Stack.

This simulates moving one directory level upward.

IMPORTANT:

    The empty check prevents calling pop() when the Stack has no elements.

RETURN STATEMENT:

    return s.size();

This is the most elegant part of your solution.

Why can we return the Stack size?

Because every element in the Stack represents one directory level below
the root.

For example:

    Stack = [d1, d2, d3]

There are three folders between root and the current location.

Therefore:

    s.size() = 3

We need three operations to return to root.

If:

    Stack = []

Then:

    s.size() = 0

We are already at root.

Therefore, the Stack size is exactly the required answer.

===============================================================================
6. COMPLETE DRY RUN - EXAMPLE 1
===============================================================================

Input:

    logs = ["d1/", "d2/", "../", "d21/", "./"]

Initially:

    Stack = []
    n = 5

Let's process every operation.

------------------------- ITERATION 1 -------------------------

    i = 0

    logs[0] = "d1/"

Check:

    logs[i] != "../"   -> true
    logs[i] != "./"    -> true

Both conditions are true.

Therefore:

    s.push("d1/");

Stack:

    Bottom [d1/] Top

Stack size:

    1

We are now inside d1.

------------------------- ITERATION 2 -------------------------

    i = 1

    logs[1] = "d2/"

Check:

    logs[i] != "../"   -> true
    logs[i] != "./"    -> true

Therefore:

    s.push("d2/");

Stack:

    Bottom [d1/, d2/] Top

Stack size:

    2

We are now inside d2, which is inside d1.

------------------------- ITERATION 3 -------------------------

    i = 2

    logs[2] = "../"

First condition:

    logs[i] != "../" && logs[i] != "./"

The first comparison is false.

Therefore, the first if condition fails.

Now check else if:

    !s.empty() && logs[i] == "../"

    !s.empty()       -> true
    logs[i] == "../" -> true

Both conditions are true.

Therefore:

    s.pop();

The top element d2 is removed.

Stack:

    Bottom [d1/] Top

Stack size:

    1

We have moved back to d1.

------------------------- ITERATION 4 -------------------------

    i = 3

    logs[3] = "d21/"

It is neither "../" nor "./".

Therefore:

    s.push("d21/");

Stack:

    Bottom [d1/, d21/] Top

Stack size:

    2

We are now inside d21.

------------------------- ITERATION 5 -------------------------

    i = 4

    logs[4] = "./"

First condition:

    logs[i] != "../" -> true
    logs[i] != "./"  -> false

Because both conditions are not true, the first if block is skipped.

The else if condition also fails because:

    logs[i] == "../" -> false

No operation is performed.

Stack remains:

    Bottom [d1/, d21/] Top

Stack size:

    2

------------------------- FINAL RESULT -------------------------

    return s.size();

    return 2;

Output:

    2

The crawler is currently two directories below the root.

===============================================================================
7. DRY RUN - PROTECTING THE ROOT DIRECTORY
===============================================================================

This is an especially important edge case.

Input:

    logs = ["../", "../", "d1/", "../", "../"]

Initially:

    Stack = []

------------------------- ITERATION 1 -------------------------

    logs[0] = "../"

The Stack is empty.

Therefore:

    !s.empty() = false

The pop operation is skipped.

Stack:

    []

We remain at root.

------------------------- ITERATION 2 -------------------------

    logs[1] = "../"

Again:

    !s.empty() = false

Nothing happens.

Stack:

    []

We are still at root.

------------------------- ITERATION 3 -------------------------

    logs[2] = "d1/"

This is a child-folder operation.

Push:

    s.push("d1/");

Stack:

    [d1/]

------------------------- ITERATION 4 -------------------------

    logs[3] = "../"

The Stack is not empty.

Pop:

    s.pop();

Stack:

    []

We return to root.

------------------------- ITERATION 5 -------------------------

    logs[4] = "../"

The Stack is empty.

Nothing happens.

Final Stack:

    []

Final answer:

    0

This demonstrates why the condition:

    !s.empty()

is essential.

Without it, calling pop() on an empty Stack would cause undefined behavior.

===============================================================================
8. WHY RETURN s.size() INSTEAD OF COUNTING OPERATIONS?
===============================================================================

This is an important design decision in your solution.

We could solve this problem using an integer variable:

    int depth = 0;

Whenever we enter a child folder:

    depth ++;

Whenever we move to the parent folder:

    if (depth > 0) {
        depth --;
    }

For "./":

    Do nothing.

Finally:

    return depth;

That approach works because we only need the current depth, not the
actual folder names.

However, your solution uses:

    stack<string> s;

This stores the complete folder path.

For example:

    Stack = [d1/, d2/, d3/]

It tells us:

    - Which folder we are in.
    - Which folder is its parent.
    - What the current path looks like.

The final answer is simply:

    s.size();

IMPORTANT OBSERVATION:

    A Stack is useful when we need to maintain the actual path.

    A simple integer counter is sufficient when we only need the depth.

Both approaches are correct.

Your Stack solution is a useful demonstration of the LIFO pattern.

===============================================================================
9. CORRECTNESS REASONING
===============================================================================

Why does this algorithm always return the correct number of operations?

We can establish an invariant.

INVARIANT:

    After processing any number of logs, the Stack contains exactly the
    sequence of folders from the root to the current directory.

Let's prove this.

BASE CASE:

Initially, we are at root.

The Stack is empty.

There are no folders between root and the current location.

Therefore, the Stack correctly represents the path.

INDUCTIVE STEP:

Assume the Stack correctly represents our current path.

Now consider the next operation.

CASE 1: ENTER A CHILD FOLDER

    Operation = "x/"

We push the new folder onto the Stack.

The Stack now represents the old path followed by the new child folder.

Therefore, the invariant remains true.

CASE 2: MOVE TO PARENT

    Operation = "../"

If the Stack is not empty, we pop the current folder.

This removes the final folder from the path, leaving its parent path.

If the Stack is empty, we are already at root, so nothing changes.

Therefore, the invariant remains true.

CASE 3: STAY IN CURRENT FOLDER

    Operation = "./"

The path does not change.

The Stack remains unchanged.

Therefore, the invariant remains true.

After all logs have been processed, the Stack contains exactly the
folders between root and the current location.

The number of operations required to return to root is equal to the
number of those folders.

That number is:

    s.size()

Therefore, the algorithm is correct.

===============================================================================
10. TIME COMPLEXITY ANALYSIS
===============================================================================

Let:

    n = logs.size()

Our algorithm contains one main loop:

    for (int i = 0; i < n; i ++) {

We process every log exactly once.

Inside the loop, we perform one of the following:

    1. Compare strings.
    2. Push one string onto the Stack.
    3. Pop one element from the Stack.
    4. Do nothing.

For a standard Stack:

    push() -> O(1) amortized
    pop()  -> O(1)
    empty() -> O(1)
    size()  -> O(1)

The comparisons against "../" and "./" examine fixed-length strings.

The folder-entry operation can have a string whose length depends on
the input, so if we account for copying folder names, the total cost of
those pushes is proportional to the total length of the pushed strings.

Under the usual LeetCode complexity convention, Stack operations are
treated as O(1).

Therefore:

    TIME COMPLEXITY = O(n)

More precisely, including string-copying costs, it is O(n + L), where
L is the total length of the folder-name strings copied into the Stack.

===============================================================================
11. SPACE COMPLEXITY ANALYSIS
===============================================================================

We use:

    stack<string> s;

In the worst case, every log represents entering a child folder.

Example:

    logs = ["d1/", "d2/", "d3/", "d4/"]

The Stack stores all four folder entries.

Therefore, the maximum number of elements in the Stack is n.

Auxiliary space:

    O(n) stack elements.

If we account for the lengths of the stored folder names, the space is
proportional to the total size of the folder-name strings currently
stored.

Under the standard complexity convention:

    SPACE COMPLEXITY = O(n)

The input vector is not modified.

===============================================================================
12. EDGE CASES
===============================================================================

CASE 1: EMPTY LOGS

    logs = []

    Stack = []

    Output = 0

No movement occurred.

CASE 2: ONLY CURRENT-DIRECTORY OPERATIONS

    logs = ["./", "./", "./"]

    Nothing changes.

    Output = 0

CASE 3: ONLY PARENT-DIRECTORY OPERATIONS

    logs = ["../", "../", "../"]

    We are already at root.

    Every operation does nothing.

    Output = 0

CASE 4: ENTER ONE FOLDER

    logs = ["d1/"]

    Stack = [d1/]

    Output = 1

CASE 5: ENTER MULTIPLE FOLDERS

    logs = ["d1/", "d2/", "d3/"]

    Stack = [d1/, d2/, d3/]

    Output = 3

CASE 6: ENTER AND RETURN TO ROOT

    logs = ["d1/", "d2/", "../", "../"]

    Final Stack = []

    Output = 0

CASE 7: MOVE ABOVE ROOT

    logs = ["../", "d1/", "../", "../"]

    First "../":
        Nothing happens.

    "d1/":
        Enter d1.

    Next "../":
        Return to root.

    Final "../":
        Nothing happens.

    Output = 0

CASE 8: MIXED OPERATIONS

    logs = ["d1/", "./", "d2/", "../", "d3/"]

    Final path:

        root -> d1 -> d3

    Output = 2

Your solution handles all these cases correctly.

===============================================================================
13. COMMON MISTAKES TO AVOID
===============================================================================

MISTAKE 1: POPPING WITHOUT CHECKING WHETHER THE STACK IS EMPTY

Incorrect:

    if (logs[i] == "../") {
        s.pop();
    }

Why is this dangerous?

If the Stack is empty, calling pop() is invalid.

Correct:

    else if (!s.empty() && logs[i] == "../") {
        s.pop();
    }

Always verify that the Stack contains an element before removing one.

MISTAKE 2: PUSHING "./" INTO THE STACK

Incorrect:

    s.push(logs[i]);

for every log.

Why is this wrong?

Because "./" does not represent a new folder.

It means stay in the current folder.

Correct:

    if (logs[i] != "../" && logs[i] != "./") {
        s.push(logs[i]);
    }

MISTAKE 3: PUSHING "../" INTO THE STACK

Why is this wrong?

Because "../" represents moving to the parent folder, not entering a
child folder.

It must remove the current folder from the Stack.

MISTAKE 4: RETURNING THE NUMBER OF CHILD-FOLDER OPERATIONS

Suppose:

    logs = ["d1/", "d2/", "../"]

The number of folder-entry operations is 2.

But the final depth is 1.

We must track the current path, not simply count how many times we entered
a folder.

MISTAKE 5: ALLOWING THE DEPTH TO BECOME NEGATIVE

We cannot move above root.

The empty Stack check prevents this situation.

MISTAKE 6: CONFUSING STACK SIZE WITH TOTAL NUMBER OF OPERATIONS

The answer is not:

    logs.size()

The answer is:

    s.size()

Because the Stack represents the final current path after processing
all operations.

===============================================================================
14. ALTERNATIVE APPROACH - INTEGER COUNTER
===============================================================================

We can also solve this problem without a Stack.

We only need the current depth, so an integer is sufficient.

Example implementation:

    class Solution {
    public:
        int minOperations(vector<string>& logs) {
            int depth = 0;

            for (int i = 0; i < logs.size(); i ++) {

                if (logs[i] == "../") {
                    if (depth > 0) {
                        depth --;
                    }
                }

                else if (logs[i] != "./") {
                    depth ++;
                }
            }

            return depth;
        }
    };

HOW DOES IT WORK?

Whenever we enter a child folder:

    depth ++;

Whenever we move to the parent folder:

    if (depth > 0) {
        depth --;
    }

Whenever we receive "./":

    Do nothing.

Finally:

    return depth;

COMPLEXITY:

    Time: O(n)

    Auxiliary space: O(1)

COMPARISON:

    Stack approach:
        Stores the complete path.
        Uses O(n) auxiliary space in the worst case.

    Integer approach:
        Stores only the current depth.
        Uses O(1) auxiliary space.

The integer approach is more space-efficient for this particular problem.

However, the Stack approach teaches a valuable pattern that is useful
in many other problems.

===============================================================================
15. WHEN SHOULD WE RECOGNIZE THIS STACK PATTERN?
===============================================================================

This problem demonstrates:

    STACK = CURRENT STATE + UNDO OPERATION

Whenever a problem involves:

    - Entering and leaving nested folders.
    - Tracking a sequence of nested states.
    - Reversing the most recent action.
    - Moving backward through a path.
    - Removing the most recently added element.

A Stack may be useful.

The key idea:

    push() when entering a new level.

    pop() when undoing the most recent level.

Related concepts and problems:

    1. Valid Parentheses (#20)

       Opening brackets are pushed onto a Stack.

       Matching closing brackets remove them.

    2. Remove Outermost Parentheses (#1021)

       Stack depth can help track nested parentheses.

    3. Backspace String Compare (#844)

       A Stack can simulate adding characters and removing the latest
       character when a backspace occurs.

    4. Asteroid Collision (#735)

       A Stack stores surviving asteroids and helps resolve collisions
       with previous elements.

    5. Online Stock Span (#901)

       A Stack maintains useful previous price information.

IMPORTANT:

    These problems use the Stack in different ways.

    The common idea is that the most recently stored relevant element
    is often the first one we need to process or remove.

===============================================================================
16. INTERVIEW EXPLANATION
===============================================================================

If an interviewer asks you to explain your solution, you can say:

"I use a Stack to represent the current folder path.

Whenever the crawler enters a child folder, I push that folder onto
the Stack.

Whenever it encounters '../', I pop the top folder, provided the Stack
is not empty. This simulates moving to the parent directory while
preventing movement above the root.

For './', I do nothing because the crawler stays in its current folder.

After processing all logs, the number of elements in the Stack represents
the current directory depth.

Therefore, I return the Stack size.

The algorithm processes every log once, giving O(n) time complexity
and O(n) auxiliary space complexity in the worst case."

===============================================================================
17. FINAL TAKEAWAYS
===============================================================================

1. A Stack follows LIFO: Last In, First Out.

2. A folder path can be represented using a Stack.

3. Entering a child folder means push().

4. Moving to the parent folder means pop().

5. Staying in the current folder means no operation.

6. Always check !s.empty() before calling pop().

7. The root directory is represented by an empty Stack.

8. The Stack size represents the current directory depth.

9. We do not need to count folder-entry operations separately.

10. A simple integer counter can solve this particular problem using
    O(1) auxiliary space.

11. The Stack approach is useful when we need to preserve the actual
    sequence of nested states.

12. The most important pattern:

        PUSH = Enter / Add a new level.

        POP  = Return / Undo the latest level.

===============================================================================
18. ORIGINAL ACCEPTED SOLUTION
===============================================================================

The following is your original solution from practice.

Its implementation and logic are preserved.

===============================================================================
*/

#include <iostream>
#include <vector>
#include <string>
#include <stack>

using namespace std;

class Solution {
public:
    int minOperations(vector<string>& logs) {
        stack<string> s;
        int n = logs.size();

        for (int i = 0; i < n; i ++) {
            if (logs[i] != "../" && logs[i] != "./") {
                s.push(logs[i]);
            }

            else if (!s.empty() && logs[i] == "../") {
                s.pop();
            }
        }

        return s.size();
    }
};

/*
===============================================================================
                         END OF DOCUMENTATION
===============================================================================
*/