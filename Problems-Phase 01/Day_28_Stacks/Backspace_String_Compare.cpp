
/*
======================================================================

                  LEETCODE #844
                BACKSPACE STRING COMPARE

======================================================================

Problem Link:
https://leetcode.com/problems/backspace-string-compare/

Difficulty: Easy

Primary Topic:
    Stack

Related Concepts:
    - String Processing
    - Stack (LIFO)
    - Simulation
    - Two Strings
    - Character Comparison
    - STL Stack
    - Conditional Statements

Language:
    C++

======================================================================
1. PROBLEM STATEMENT
======================================================================

You are given two strings s and t.

Both strings contain lowercase English letters and
the special character '#'.

The '#' character represents a backspace operation.

Whenever a '#' is encountered:

    - Remove the previous character if one exists.
    - If there is no previous character, do nothing.

After processing all characters in both strings,
compare the resulting strings.

Return:

    true  -> If both processed strings are equal.

    false -> If both processed strings are different.

IMPORTANT:

A backspace operation on an empty string does nothing.

======================================================================
2. EXAMPLES
======================================================================

----------------------------------------------------------------------
EXAMPLE 1
----------------------------------------------------------------------

Input:

    s = "ab#c"
    t = "ad#c"

Process string s:

    "ab#c"

    a -> Insert a
    b -> Insert b
    # -> Remove b
    c -> Insert c

Final string:

    "ac"

Process string t:

    "ad#c"

    a -> Insert a
    d -> Insert d
    # -> Remove d
    c -> Insert c

Final string:

    "ac"

Comparison:

    "ac" == "ac"

Output:

    true

----------------------------------------------------------------------
EXAMPLE 2
----------------------------------------------------------------------

Input:

    s = "ab##"
    t = "c#d#"

Process string s:

    a -> Insert a
    b -> Insert b
    # -> Remove b
    # -> Remove a

Final string:

    ""

Process string t:

    c -> Insert c
    # -> Remove c
    d -> Insert d
    # -> Remove d

Final string:

    ""

Comparison:

    "" == ""

Output:

    true

----------------------------------------------------------------------
EXAMPLE 3
----------------------------------------------------------------------

Input:

    s = "a#c"
    t = "b"

Process string s:

    a -> Insert a
    # -> Remove a
    c -> Insert c

Final string:

    "c"

Process string t:

    b -> Insert b

Final string:

    "b"

Comparison:

    "c" != "b"

Output:

    false

======================================================================
3. UNDERSTANDING THE PROBLEM
======================================================================

The main objective is to process two strings independently
and determine whether their final contents are identical.

The special character '#' represents a backspace.

For example:

    "abc#"

After processing:

    "ab"

The character 'c' is removed because '#' deletes
the immediately preceding character.

Another example:

    "a##"

Processing:

    a -> Insert a
    # -> Remove a
    # -> Nothing happens because the string is empty.

Final result:

    ""

The important observation is that backspace always
affects the most recently inserted character.

This behavior is suitable for a STACK.

A stack follows:

    LIFO = Last In, First Out.

The most recently inserted character is present
at the top of the stack.

Therefore, when '#' appears, we can simply remove
the top character.

======================================================================
4. WHY DO WE USE TWO STACKS?
======================================================================

We need to process two different strings:

    s
    t

We create two independent stacks:

    stack<char> s1;
    stack<char> s2;

Stack s1 stores the processed characters of string s.

Stack s2 stores the processed characters of string t.

We process each string independently.

Why?

Because the lengths and positions of backspace
operations in both strings can be different.

Processing them independently makes the implementation
simpler and avoids unnecessary index synchronization.

After processing both strings, we compare their stacks.

If their contents are identical, return true.

Otherwise, return false.

======================================================================
5. APPROACH: STACK SIMULATION
======================================================================

We perform three major steps.

STEP 1:

    Process string s and build stack s1.

STEP 2:

    Process string t and build stack s2.

STEP 3:

    Compare both stacks.

Let's understand each step.

----------------------------------------------------------------------
STEP 1: PROCESSING THE FIRST STRING
----------------------------------------------------------------------

We traverse string s from left to right.

For every character, we consider three possible cases.

CASE 1:

    Stack is empty AND current character is not '#'.

Condition:

    if (s1.empty() && s[i] != '#')

Action:

    s1.push(s[i]);

Explanation:

If the stack is empty and the current character
is a normal character, there is nothing to remove.

Therefore, insert the character.

CASE 2:

    Stack is not empty AND current character is '#'.

Condition:

    else if (!s1.empty() && s[i] == '#')

Action:

    s1.pop();

Explanation:

A backspace is encountered.

Since the stack is not empty, remove the most
recently inserted character.

CASE 3:

    Stack is not empty AND current character is not '#'.

Condition:

    else if (!s1.empty() && s[i] != '#')

Action:

    s1.push(s[i]);

Explanation:

The current character is a normal character.

Therefore, insert it into the stack.

IMPORTANT: IMPLICIT FOURTH CASE

    Stack is empty AND current character is '#'.

In this situation, none of the three conditions
will execute.

This is intentional.

Why?

Because a backspace on an empty string should do nothing.

----------------------------------------------------------------------
STEP 2: PROCESSING THE SECOND STRING
----------------------------------------------------------------------

We follow exactly the same procedure for string t.

We use a separate stack:

    stack<char> s2;

The three cases are:

CASE 1:

    If s2 is empty and t[j] is not '#',
    push the current character.

CASE 2:

    If s2 is not empty and t[j] is '#',
    pop the top character.

CASE 3:

    If s2 is not empty and t[j] is not '#',
    push the current character.

The fourth case is also handled implicitly:

    Empty stack + '#'

Nothing happens.

After processing both strings:

    s1 contains the final processed version of s.

    s2 contains the final processed version of t.

----------------------------------------------------------------------
STEP 3: COMPARING BOTH STACKS
----------------------------------------------------------------------

Now we need to check whether both stacks contain
the same characters in the same order.

FIRST CHECK: COMPARE STACK SIZES

Condition:

    if (s1.size() != s2.size())

If their sizes are different, the strings cannot be equal.

Therefore:

    return false;

If their sizes are equal, we proceed to the next step.

SECOND CHECK: COMPARE STACK ELEMENTS

We use:

    while (!s1.empty() && !s2.empty())

Inside the loop:

    if (s1.top() != s2.top())

If the top characters are different, return false.

Otherwise:

    s1.pop();
    s2.pop();

We remove the matching characters and continue
comparing the remaining elements.

If both stacks become empty without finding
a mismatch, their contents are identical.

Therefore:

    return true;

IMPORTANT:

We compare the stacks from top to bottom.

This is valid because both stacks were constructed
by processing their respective strings in the same
left-to-right order.

======================================================================
6. COMPLETE C++ IMPLEMENTATION
======================================================================

*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    bool backspaceCompare(string s, string t) {

        // Creating two independent stacks.

        stack<char> s1;
        stack<char> s2;

        // Storing the lengths of both strings.

        int n1 = s.length();
        int n2 = t.length();

        // ------------------------------------------------------
        // STEP 1: PROCESS THE FIRST STRING
        // ------------------------------------------------------

        for (int i = 0; i < n1; i++) {

            // CASE 1:
            // Stack is empty and current character is normal.

            if (s1.empty() && s[i] != '#') {

                // Insert the current character.

                s1.push(s[i]);
            }

            // CASE 2:
            // Stack is not empty and current character is '#'.

            else if (!s1.empty() && s[i] == '#') {

                // Backspace operation:
                // Remove the most recently inserted character.

                s1.pop();
            }

            // CASE 3:
            // Stack is not empty and current character is normal.

            else if (!s1.empty() && s[i] != '#') {

                // Insert the current character.

                s1.push(s[i]);
            }

            // CASE 4:
            // If the stack is empty and current character is '#',
            // none of the conditions execute.
            //
            // This correctly ignores backspace on an empty string.
        }

        // ------------------------------------------------------
        // STEP 2: PROCESS THE SECOND STRING
        // ------------------------------------------------------

        for (int j = 0; j < n2; j++) {

            // CASE 1:
            // Stack is empty and current character is normal.

            if (s2.empty() && t[j] != '#') {

                // Insert the current character.

                s2.push(t[j]);
            }

            // CASE 2:
            // Stack is not empty and current character is '#'.

            else if (!s2.empty() && t[j] == '#') {

                // Remove the most recently inserted character.

                s2.pop();
            }

            // CASE 3:
            // Stack is not empty and current character is normal.

            else if (!s2.empty() && t[j] != '#') {

                // Insert the current character.

                s2.push(t[j]);
            }

            // CASE 4:
            // Empty stack + '#':
            // No operation is required.
        }

        // ------------------------------------------------------
        // STEP 3: COMPARE BOTH STACKS
        // ------------------------------------------------------

        // First, compare their sizes.

        if (s1.size() != s2.size()) {

            // Different sizes mean different final strings.

            return false;
        }

        else {

            // Both stacks have the same number of characters.

            // Compare their elements from top to bottom.

            while (!s1.empty() && !s2.empty()) {

                // If the current top elements are different,
                // the final strings are not equal.

                if (s1.top() != s2.top()) {

                    return false;
                }

                else {

                    // Both characters match.
                    // Remove them and compare the next pair.

                    s1.pop();
                    s2.pop();
                }
            }

            // No mismatch was found.
            // Both stacks contained identical characters.

            return true;
        }
    }
};


/*
======================================================================
7. DETAILED DRY RUN
======================================================================

Consider:

    s = "ab#c"

    t = "ad#c"

We will process both strings independently.

----------------------------------------------------------------------
PART A: PROCESSING STRING S
----------------------------------------------------------------------

Input:

    s = "ab#c"

Initially:

    s1 = []

ITERATION 1:

Current character:

    'a'

Stack is empty and current character is not '#'.

Action:

    s1.push('a');

Stack:

    [a]

ITERATION 2:

Current character:

    'b'

Stack is not empty and current character is not '#'.

Action:

    s1.push('b');

Stack:

    [a, b]

ITERATION 3:

Current character:

    '#'

Stack is not empty and current character is '#'.

Action:

    s1.pop();

Stack:

    [a]

The character 'b' is removed.

ITERATION 4:

Current character:

    'c'

Stack is not empty and current character is not '#'.

Action:

    s1.push('c');

Stack:

    [a, c]

END OF FIRST STRING.

Final stack:

    s1 = [a, c]

The final processed string is:

    "ac"

----------------------------------------------------------------------
PART B: PROCESSING STRING T
----------------------------------------------------------------------

Input:

    t = "ad#c"

Initially:

    s2 = []

ITERATION 1:

Current character:

    'a'

Stack is empty and character is normal.

Action:

    s2.push('a');

Stack:

    [a]

ITERATION 2:

Current character:

    'd'

Stack is not empty and character is normal.

Action:

    s2.push('d');

Stack:

    [a, d]

ITERATION 3:

Current character:

    '#'

Stack is not empty and character is '#'.

Action:

    s2.pop();

Stack:

    [a]

The character 'd' is removed.

ITERATION 4:

Current character:

    'c'

Stack is not empty and character is normal.

Action:

    s2.push('c');

Stack:

    [a, c]

END OF SECOND STRING.

Final stack:

    s2 = [a, c]

The final processed string is:

    "ac"

----------------------------------------------------------------------
PART C: COMPARING BOTH STACKS
----------------------------------------------------------------------

Now:

    s1 = [a, c]

    s2 = [a, c]

First, compare their sizes:

    s1.size() = 2

    s2.size() = 2

Sizes are equal.

Now compare the top elements.

FIRST COMPARISON:

    s1.top() = 'c'

    s2.top() = 'c'

Both are equal.

Pop both:

    s1 = [a]

    s2 = [a]

SECOND COMPARISON:

    s1.top() = 'a'

    s2.top() = 'a'

Both are equal.

Pop both:

    s1 = []

    s2 = []

Both stacks are empty.

No mismatch was found.

Final answer:

    true

======================================================================
8. ANOTHER IMPORTANT DRY RUN: EMPTY STACK BACKSPACES
======================================================================

Consider:

    s = "###a##"

Initially:

    s1 = []

Process the first '#':

    Stack is empty.
    Nothing happens.

Process the second '#':

    Stack is empty.
    Nothing happens.

Process the third '#':

    Stack is empty.
    Nothing happens.

Process 'a':

    Stack is empty and character is normal.
    Push 'a'.

Stack:

    [a]

Process the next '#':

    Stack is not empty.
    Pop 'a'.

Stack:

    []

Process the final '#':

    Stack is empty.
    Nothing happens.

Final result:

    ""

This demonstrates why checking whether the stack is empty
before popping is important.

======================================================================
9. TIME COMPLEXITY ANALYSIS
======================================================================

Let:

    n = Length of string s.

    m = Length of string t.

We perform three major operations.

----------------------------------------------------------------------
OPERATION 1: PROCESSING STRING S
----------------------------------------------------------------------

We traverse string s exactly once.

The loop executes n times.

Every iteration performs at most one stack insertion
or removal.

Stack operations:

    push()  -> O(1)

    pop()   -> O(1)

    empty() -> O(1)

Therefore:

    O(n)

----------------------------------------------------------------------
OPERATION 2: PROCESSING STRING T
----------------------------------------------------------------------

We traverse string t exactly once.

The loop executes m times.

Every iteration performs at most one stack insertion
or removal.

Therefore:

    O(m)

----------------------------------------------------------------------
OPERATION 3: COMPARING BOTH STACKS
----------------------------------------------------------------------

First, we compare their sizes.

    s1.size() != s2.size()

This operation takes O(1).

If sizes are equal, we compare the stack elements.

In the worst case, both stacks contain the same number
of characters.

We pop each matching pair exactly once.

The maximum number of comparisons is:

    min(n, m)

Therefore:

    O(min(n, m))

----------------------------------------------------------------------
TOTAL TIME COMPLEXITY
----------------------------------------------------------------------

Processing string s:

    O(n)

Processing string t:

    O(m)

Comparing both stacks:

    O(min(n, m))

Total:

    O(n + m + min(n, m))

Since:

    min(n, m) <= n + m

The total complexity simplifies to:

FINAL TIME COMPLEXITY:

    O(n + m)

======================================================================
10. SPACE COMPLEXITY ANALYSIS
======================================================================

We create two stacks.

----------------------------------------------------------------------
STACK 1
----------------------------------------------------------------------

    stack<char> s1;

In the worst case, all characters of string s
can remain in the stack.

Space:

    O(n)

----------------------------------------------------------------------
STACK 2
----------------------------------------------------------------------

    stack<char> s2;

In the worst case, all characters of string t
can remain in the stack.

Space:

    O(m)

----------------------------------------------------------------------
TOTAL AUXILIARY SPACE COMPLEXITY
----------------------------------------------------------------------

Stack s1:

    O(n)

Stack s2:

    O(m)

Total:

    O(n + m)

FINAL AUXILIARY SPACE COMPLEXITY:

    O(n + m)

======================================================================
11. IMPORTANT EDGE CASES
======================================================================

CASE 1: BOTH STRINGS ARE EMPTY

Input:

    s = ""
    t = ""

Output:

    true

Explanation:

Both stacks remain empty.

Their sizes are equal.

Both represent the same final string.

------------------------------------------------------------

CASE 2: BACKSPACE ON AN EMPTY STRING

Input:

    s = "###"
    t = ""

Output:

    true

Explanation:

Every backspace is ignored because there is no
character available to remove.

Both final strings are empty.

------------------------------------------------------------

CASE 3: DIFFERENT FINAL LENGTHS

Input:

    s = "ab#"
    t = "abc"

Final strings:

    s = "a"

    t = "abc"

Output:

    false

Explanation:

The stack sizes are different.

------------------------------------------------------------

CASE 4: SAME LENGTH BUT DIFFERENT CHARACTERS

Input:

    s = "a#c"
    t = "b"

Final strings:

    s = "c"

    t = "b"

Output:

    false

Explanation:

Both stacks contain one character, but their
top elements are different.

------------------------------------------------------------

CASE 5: MULTIPLE BACKSPACES

Input:

    s = "ab##"
    t = "cd##"

Final strings:

    ""
    ""

Output:

    true

======================================================================
12. IMPORTANT C++ CONCEPTS USED
======================================================================

1. STACK DECLARATION

    stack<char> s1;
    stack<char> s2;

Creates two independent stacks of characters.

2. EMPTY CHECK

    s1.empty();

Checks whether the stack contains any elements.

3. PUSH

    s1.push(s[i]);

Inserts a character into the stack.

4. TOP

    s1.top();

Returns the top character without removing it.

5. POP

    s1.pop();

Removes the top character.

IMPORTANT:

pop() does not return the removed character.

6. SIZE

    s1.size();

Returns the number of elements currently stored
in the stack.

7. STRING LENGTH

    s.length();

Returns the number of characters in the string.

8. CHARACTER COMPARISON

    s[i] == '#'

Checks whether the current character represents
the backspace operation.

Remember:

    '#' -> Character literal.

    "#"  -> String literal.

======================================================================
13. COMMON MISTAKES TO AVOID
======================================================================

MISTAKE 1:

Calling pop() on an empty stack.

This causes undefined behavior.

Always check:

    if (!s1.empty()) {
        s1.pop();
    }

MISTAKE 2:

Accessing top() without checking whether the stack
is empty.

Always ensure that the stack contains an element.

MISTAKE 3:

Processing both strings in one synchronized loop
without checking their individual bounds.

The strings can have different lengths.

Processing them independently avoids this problem.

MISTAKE 4:

Forgetting that a backspace on an empty string
does nothing.

MISTAKE 5:

Comparing only stack sizes.

Two stacks can have equal sizes but contain
different characters.

Always compare the actual elements.

======================================================================
14. INTERVIEW TAKEAWAYS
======================================================================

1. Stack is useful when the most recently inserted
   element needs to be removed.

2. The backspace operation naturally maps to stack.pop().

3. Each string can be processed independently.

4. A backspace on an empty stack must be ignored.

5. Equal stack sizes do not guarantee equal contents.

6. Compare all remaining characters to establish
   whether both processed strings are equal.

7. Processing two strings of lengths n and m separately
   takes O(n + m) time.

8. Using two stacks requires O(n + m) auxiliary space.

9. Independent processing often makes an algorithm
   easier to understand, debug and maintain.

======================================================================
15. FINAL SOLUTION SUMMARY
======================================================================

LeetCode Problem:

    #844 - Backspace String Compare

Difficulty:

    Easy

Data Structure:

    Two stacks of characters.

Approach:

    Independent Stack Simulation.

Number of Input Strings:

    Two.

Main Operation:

    '#' removes the most recently inserted character
    if the stack is not empty.

Comparison:

    Compare stack sizes first, then compare elements
    from top to bottom.

Time Complexity:

    O(n + m)

Auxiliary Space Complexity:

    O(n + m)

Important Concepts Learned:

    - Stack and LIFO
    - Backspace simulation
    - Independent string processing
    - Empty-stack handling
    - Stack comparison
    - String traversal
    - Time and space complexity

======================================================================

                      END OF SOLUTION

======================================================================
*/
