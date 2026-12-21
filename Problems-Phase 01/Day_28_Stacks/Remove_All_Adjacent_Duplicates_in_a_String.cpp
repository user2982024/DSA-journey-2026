
/*
======================================================================

             LEETCODE #1047
       REMOVE ALL ADJACENT DUPLICATES IN STRING

======================================================================

Problem Link:
https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/

Difficulty: Easy

Primary Topic:
    Stack

Related Concepts:
    - String Processing
    - LIFO (Last In, First Out)
    - Adjacent Element Removal
    - Simulation
    - STL Stack
    - Amortized Analysis

Language:
    C++

======================================================================
1. PROBLEM STATEMENT
======================================================================

You are given a string s consisting of lowercase English letters.

You need to repeatedly remove two adjacent characters if they
are equal.

Continue performing this operation until no adjacent equal
characters remain.

Return the final string.

IMPORTANT:

After removing an adjacent pair, the characters that were
previously separated by that pair may become adjacent.

Therefore, we must continue checking for newly formed
adjacent duplicates.

----------------------------------------------------------------------
EXAMPLE 1
----------------------------------------------------------------------

Input:

    s = "abbaca"

Output:

    "ca"

Explanation:

Initially:

    abbaca

Remove the adjacent pair "bb":

    aaca

Now another adjacent duplicate pair "aa" is formed.

Remove "aa":

    ca

No more adjacent duplicates exist.

Final Answer:

    "ca"

----------------------------------------------------------------------
EXAMPLE 2
----------------------------------------------------------------------

Input:

    s = "azxxzy"

Output:

    "ay"

Explanation:

Initially:

    azxxzy

Remove "xx":

    azzy

Now "zz" becomes adjacent.

Remove "zz":

    ay

Final Answer:

    "ay"

----------------------------------------------------------------------
EXAMPLE 3
----------------------------------------------------------------------

Input:

    s = "aaaa"

Output:

    ""

Explanation:

Remove the first adjacent pair:

    aa

Remove the remaining adjacent pair:

    ""

Final Answer:

    ""

======================================================================
2. UNDERSTANDING THE PROBLEM
======================================================================

The main task is to remove adjacent duplicate characters.

The important observation is that removing a pair may
create another adjacent duplicate pair.

For example:

    "abbaca"

After removing "bb":

    "aaca"

Now the two 'a' characters become adjacent.

We must remove them as well.

A simple approach would be to repeatedly traverse the string
and remove adjacent duplicates.

However, repeatedly traversing and modifying the string
can be inefficient.

We need a data structure that can efficiently:

1. Store previously processed characters.
2. Access the most recently stored character.
3. Remove that character when a duplicate is found.

A STACK is suitable for this problem.

======================================================================
3. WHY DO WE USE A STACK?
======================================================================

A stack follows the LIFO principle.

LIFO means:

    Last In, First Out.

The most recently inserted element is the first element
we can access or remove.

In this problem, we only need to compare the incoming
character with the most recently processed character.

The top of the stack gives us exactly that character.

For every character in the input string:

CASE 1:

    Stack is empty.

    Push the current character.

CASE 2:

    Stack is not empty and the top character is different
    from the current character.

    Push the current character.

CASE 3:

    Stack is not empty and the top character is equal
    to the current character.

    Remove the top character.

    Do not push the current character.

Why?

Because both characters form an adjacent duplicate pair,
so both must be removed.

======================================================================
4. APPROACH: STACK SIMULATION
======================================================================

We process the input string from left to right.

We maintain a stack of characters.

Initially:

    stack<char> st;

The stack is empty.

For each character s[i], we perform the following steps.

----------------------------------------------------------------------
STEP 1: CHECK WHETHER THE STACK IS EMPTY
----------------------------------------------------------------------

Condition:

    if (st.empty())

If the stack is empty, there is no previously processed
character available for comparison.

Therefore, push the current character:

    st.push(s[i]);

----------------------------------------------------------------------
STEP 2: CHECK WHETHER THE TOP CHARACTER IS DIFFERENT
----------------------------------------------------------------------

Condition:

    else if (st.top() != s[i])

If the stack is not empty and its top character is
different from the current character, there is no
adjacent duplicate pair.

Therefore, push the current character:

    st.push(s[i]);

----------------------------------------------------------------------
STEP 3: REMOVE AN ADJACENT DUPLICATE PAIR
----------------------------------------------------------------------

Condition:

    else

This means:

    st.top() == s[i]

The current character and the character at the top
of the stack are equal.

They form an adjacent duplicate pair.

Therefore:

    st.pop();

We remove the previous character from the stack.

We do not push the current character because it
must also be removed.

IMPORTANT:

This is the most important part of the algorithm.

By removing the previous character, we automatically
allow the next incoming character to be compared with
the newly exposed top of the stack.

This is how the stack handles newly formed adjacent
duplicate pairs without restarting the traversal.

======================================================================
5. COMPLETE C++ IMPLEMENTATION
======================================================================

*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    string removeDuplicates(string s) {

        // Creating a stack to store valid characters.

        stack<char> st;

        // String to store the final answer.

        string ans = "";

        // Length of the input string.

        int n = s.length();

        // Traverse the input string from left to right.

        for (int i = 0; i < n; i++) {

            // --------------------------------------------------
            // CASE 1: STACK IS EMPTY
            // --------------------------------------------------

            if (st.empty()) {

                // No previous character exists for comparison.
                // Push the current character.

                st.push(s[i]);
            }

            // --------------------------------------------------
            // CASE 2: TOP CHARACTER IS DIFFERENT
            // --------------------------------------------------

            else if (st.top() != s[i]) {

                // No adjacent duplicate pair is formed.
                // Push the current character.

                st.push(s[i]);
            }

            // --------------------------------------------------
            // CASE 3: TOP CHARACTER IS EQUAL
            // --------------------------------------------------

            else {

                // An adjacent duplicate pair is found.

                // Remove the previous matching character.
                // The current character is also discarded.

                st.pop();
            }
        }

        // ------------------------------------------------------
        // BUILD THE FINAL ANSWER STRING
        // ------------------------------------------------------

        // Extract all remaining characters from the stack.

        while (!st.empty()) {

            // Append the top character to the answer.

            ans += st.top();

            // Remove the processed character.

            st.pop();
        }

        // ------------------------------------------------------
        // REVERSE THE ANSWER
        // ------------------------------------------------------

        // Stack follows LIFO.
        // Therefore, characters are extracted in reverse order.

        // Reverse the answer to restore the original order.

        reverse(ans.begin(), ans.end());

        // Return the final processed string.

        return ans;
    }
};


/*
======================================================================
6. DETAILED DRY RUN
======================================================================

Consider:

    s = "abbaca"

Initially:

    Stack = []

    ans = ""

We process each character from left to right.

----------------------------------------------------------------------
ITERATION 1
----------------------------------------------------------------------

Current character:

    'a'

Stack is empty.

Condition:

    st.empty() == true

Action:

    st.push('a');

Stack:

    [a]

----------------------------------------------------------------------
ITERATION 2
----------------------------------------------------------------------

Current character:

    'b'

Stack:

    [a]

Top character:

    'a'

Comparison:

    'a' != 'b'

Condition:

    st.top() != s[i]

Action:

    st.push('b');

Stack:

    [a, b]

----------------------------------------------------------------------
ITERATION 3
----------------------------------------------------------------------

Current character:

    'b'

Stack:

    [a, b]

Top character:

    'b'

Comparison:

    'b' == 'b'

A duplicate pair is found.

Action:

    st.pop();

Stack:

    [a]

IMPORTANT:

Both 'b' characters are removed.

The current 'b' is not pushed.

----------------------------------------------------------------------
ITERATION 4
----------------------------------------------------------------------

Current character:

    'a'

Stack:

    [a]

Top character:

    'a'

Comparison:

    'a' == 'a'

Another duplicate pair is found.

Action:

    st.pop();

Stack:

    []

Both 'a' characters are removed.

Notice how removing "bb" made the two 'a' characters
adjacent, allowing us to remove them as well.

----------------------------------------------------------------------
ITERATION 5
----------------------------------------------------------------------

Current character:

    'c'

Stack is empty.

Action:

    st.push('c');

Stack:

    [c]

----------------------------------------------------------------------
ITERATION 6
----------------------------------------------------------------------

Current character:

    'a'

Stack:

    [c]

Top character:

    'c'

Comparison:

    'c' != 'a'

Action:

    st.push('a');

Stack:

    [c, a]

----------------------------------------------------------------------
END OF STRING TRAVERSAL
----------------------------------------------------------------------

All characters have been processed.

Final stack:

    [c, a]

Remember:

The bottom element is 'c'.

The top element is 'a'.

----------------------------------------------------------------------
BUILDING THE ANSWER STRING
----------------------------------------------------------------------

Initially:

    ans = ""

First extraction:

    ans += 'a'

    ans = "a"

Second extraction:

    ans += 'c'

    ans = "ac"

The stack is now empty.

However, the answer is currently in reverse order.

Therefore:

    reverse(ans.begin(), ans.end());

Final answer:

    "ca"

EXPECTED OUTPUT:

    "ca"

======================================================================
7. VISUALIZATION OF STACK OPERATIONS
======================================================================

Input:

    "abbaca"

Character       Operation          Stack (bottom -> top)
---------------------------------------------------------

   a            Push a             [a]

   b            Push b             [a, b]

   b            Pop b              [a]

   a            Pop a              []

   c            Push c             [c]

   a            Push a             [c, a]

---------------------------------------------------------

Final stack:

    [c, a]

Extracting characters from top to bottom:

    a -> c

Temporary answer:

    "ac"

After reversing:

    "ca"

Final output:

    "ca"

======================================================================
8. WHY DOES THIS APPROACH WORK?
======================================================================

The stack maintains the characters that have survived
all duplicate removals encountered so far.

For every new character:

1. If there is no previous surviving character,
   the current character is pushed.

2. If the current character differs from the top,
   both characters can remain in the result.

3. If the current character equals the top,
   both characters must be removed.

After removing a duplicate pair, the newly exposed
stack top becomes the most recent surviving character.

Therefore, when the next character is processed,
it is automatically compared against the correct
previous surviving character.

This is why we do not need to restart the traversal
after removing a duplicate pair.

The algorithm processes each input character exactly once.

======================================================================
9. TIME COMPLEXITY ANALYSIS
======================================================================

Let:

    n = Length of the input string s.

We perform three main operations.

----------------------------------------------------------------------
OPERATION 1: TRAVERSING THE INPUT STRING
----------------------------------------------------------------------

We traverse the input string using:

    for (int i = 0; i < n; i++)

The loop executes exactly n times.

Inside each iteration, we perform at most one stack
push or pop operation.

The following stack operations take O(1) time:

    st.empty()
    st.top()
    st.push()
    st.pop()

Therefore:

    O(n)

----------------------------------------------------------------------
OPERATION 2: EXTRACTING CHARACTERS FROM THE STACK
----------------------------------------------------------------------

We use:

    while (!st.empty())

In the worst case, no duplicates are found.

The stack can contain all n characters.

Therefore, we may perform n pop operations.

Appending characters to a string using push_back()
is amortized O(1) per character.

Thus, building the answer takes:

    O(n)

----------------------------------------------------------------------
OPERATION 3: REVERSING THE ANSWER STRING
----------------------------------------------------------------------

We use:

    reverse(ans.begin(), ans.end());

The answer can contain at most n characters.

Reversing it requires at most approximately n/2 swaps.

Therefore:

    O(n)

----------------------------------------------------------------------
TOTAL TIME COMPLEXITY
----------------------------------------------------------------------

Input traversal:

    O(n)

Stack extraction:

    O(n)

String reversal:

    O(n)

Total:

    O(n) + O(n) + O(n)

    = O(3n)

Ignoring constant factors:

FINAL TIME COMPLEXITY:

    O(n)

======================================================================
10. SPACE COMPLEXITY ANALYSIS
======================================================================

We use two main data structures.

----------------------------------------------------------------------
1. STACK
----------------------------------------------------------------------

    stack<char> st;

In the worst case, the input string contains no adjacent
duplicates.

Therefore, the stack can contain all n characters.

Space required:

    O(n)

----------------------------------------------------------------------
2. ANSWER STRING
----------------------------------------------------------------------

    string ans = "";

We extract the remaining stack characters into this string.

In the worst case, it can contain n characters.

Space required:

    O(n)

----------------------------------------------------------------------
TOTAL AUXILIARY SPACE COMPLEXITY
----------------------------------------------------------------------

Stack:

    O(n)

Answer string:

    O(n)

Total:

    O(n) + O(n)

    = O(2n)

Ignoring constant factors:

FINAL AUXILIARY SPACE COMPLEXITY:

    O(n)

======================================================================
11. IMPORTANT EDGE CASES
======================================================================

CASE 1: EMPTY STRING

Input:

    s = ""

Output:

    ""

Explanation:

The loop does not execute.

The stack remains empty.

The answer remains empty.

------------------------------------------------------------

CASE 2: SINGLE CHARACTER

Input:

    s = "a"

Output:

    "a"

Explanation:

The stack is empty, so 'a' is pushed.

No duplicate pair exists.

------------------------------------------------------------

CASE 3: ALL CHARACTERS ARE IDENTICAL

Input:

    s = "aaaa"

Output:

    ""

Explanation:

Each incoming 'a' matches the current stack top.

Every pair is removed.

------------------------------------------------------------

CASE 4: NO ADJACENT DUPLICATES

Input:

    s = "abcd"

Output:

    "abcd"

Explanation:

Every incoming character differs from the stack top.

All characters remain in the stack.

------------------------------------------------------------

CASE 5: DUPLICATES CREATE NEW DUPLICATES

Input:

    s = "azxxzy"

Output:

    "ay"

Explanation:

Remove "xx".

Then remove "zz".

The remaining string is "ay".

======================================================================
12. IMPORTANT C++ CONCEPTS USED
======================================================================

1. STACK DECLARATION

    stack<char> st;

Creates a stack that stores characters.

2. CHECKING WHETHER A STACK IS EMPTY

    st.empty();

Returns true if the stack contains no elements.

3. ACCESSING THE TOP ELEMENT

    st.top();

Returns the character at the top of the stack.

IMPORTANT:

Always ensure that the stack is not empty before
calling top().

4. INSERTING AN ELEMENT

    st.push(s[i]);

Adds a character to the top of the stack.

5. REMOVING AN ELEMENT

    st.pop();

Removes the top element.

IMPORTANT:

pop() does not return the removed character.

6. APPENDING A CHARACTER TO A STRING

    ans += st.top();

OR:

    ans.push_back(st.top());

Both append a character to the end of the string.

7. REVERSING A STRING

    reverse(ans.begin(), ans.end());

The reverse() algorithm modifies the original string
in place.

It returns void.

Therefore, write:

    reverse(ans.begin(), ans.end());

    return ans;

Do not write:

    return reverse(ans.begin(), ans.end());

======================================================================
13. COMMON MISTAKES TO AVOID
======================================================================

MISTAKE 1:

Using st.top() without checking whether the stack is empty.

This can result in undefined behavior.

CORRECT APPROACH:

    if (!st.empty()) {
        // Safe to access st.top()
    }

------------------------------------------------------------

MISTAKE 2:

Pushing the current character after finding a duplicate.

If:

    st.top() == s[i]

We must remove the existing top and discard the
current character.

We should not push the current character.

------------------------------------------------------------

MISTAKE 3:

Forgetting to reverse the answer.

Characters are extracted from a stack in LIFO order.

Therefore, they appear in reverse order.

Always reverse the extracted answer before returning it.

------------------------------------------------------------

MISTAKE 4:

Trying to return reverse() directly.

reverse() modifies the existing string and returns void.

CORRECT:

    reverse(ans.begin(), ans.end());

    return ans;

======================================================================
14. INTERVIEW TAKEAWAYS
======================================================================

1. A stack is useful when the current element needs
   to be compared with the most recently surviving element.

2. The LIFO property helps us efficiently remove
   adjacent duplicate pairs.

3. Removing one duplicate pair may expose another
   duplicate pair.

4. We do not need to restart the string traversal.
   The stack automatically handles newly adjacent pairs.

5. Each character is pushed at most once and popped
   at most once.

6. A nested loop is not necessary for this problem.

7. The overall time complexity is O(n), even though
   we may perform many pop operations.

8. Stack extraction reverses the order of characters,
   so we reverse the final answer.

9. The stack contains only the characters that survive
   the duplicate-removal process.

======================================================================
15. FINAL SOLUTION SUMMARY
======================================================================

LeetCode Problem:

    #1047 - Remove All Adjacent Duplicates in String

Difficulty:

    Easy

Data Structure:

    stack<char>

Approach:

    Stack Simulation

Traversal Direction:

    Left to Right

Main Operation:

    Compare the current character with the stack top.

If Equal:

    Pop the stack top and discard the current character.

If Different:

    Push the current character.

Time Complexity:

    O(n)

Auxiliary Space Complexity:

    O(n)

Important Concepts Learned:

    - Stack and LIFO
    - Adjacent duplicate removal
    - Newly formed adjacent duplicates
    - String manipulation
    - reverse()
    - Stack traversal
    - Time and space complexity

======================================================================

                    END OF SOLUTION

======================================================================
*/
