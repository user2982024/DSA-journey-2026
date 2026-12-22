/*
===============================================================================
                    LEETCODE 2390: REMOVING STARS FROM A STRING
===============================================================================

TOPIC: STACK
DIFFICULTY: MEDIUM
LANGUAGE: C++

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

You are given a string s containing lowercase English letters and stars '*'.

In one operation:
    - Choose a star '*'.
    - Remove the closest non-star character to its left.
    - Remove the star itself.

Continue performing this operation until there are no stars remaining.

Return the resulting string.

IMPORTANT:
    - The input is guaranteed to be valid.
    - Every star has at least one non-star character to its left.
    - When multiple operations are possible, the final result is unique.

-------------------------------------------------------------------------------
EXAMPLE 1:
-------------------------------------------------------------------------------

Input:
    s = "leet**cod*e"

Output:
    "lecoe"

Explanation:

    Initial string:  leet**cod*e

    First star:
        Remove the closest character to its left ('t').

    Second star:
        Remove the closest remaining character to its left ('e').

    Third star:
        Remove the closest remaining character to its left ('d').

    Final string:
        "lecoe"


-------------------------------------------------------------------------------
EXAMPLE 2:
-------------------------------------------------------------------------------

Input:
    s = "erase*****"

Output:
    ""

Explanation:

    Each star removes the closest remaining character to its left.

    Eventually, all characters are removed.


===============================================================================
2. UNDERSTANDING THE PROBLEM
===============================================================================

The most important part of this problem is understanding:

    A star removes the closest available character to its LEFT.

For example:

    s = "abc*d"

When we encounter '*', the closest character to its left is 'c'.

Therefore:

    "abc*d"  -->  "abd"

Notice that the star itself is also removed.

We need a way to remember the characters that we have encountered and
efficiently remove the most recently encountered character whenever we
encounter a star.

This is exactly where a STACK becomes useful.


===============================================================================
3. WHY DO WE USE A STACK?
===============================================================================

A stack follows the LIFO principle:

    LIFO = Last In, First Out

This means that the last element inserted into the stack is the first
element removed.

Consider:

    s = "abc*"

Processing:

    Read 'a':
        Push 'a'.

    Read 'b':
        Push 'b'.

    Read 'c':
        Push 'c'.

    Read '*':
        Pop the stack.

The stack removes 'c', because it was the last character inserted.

This is exactly what the problem requires!

Therefore:

    Normal character --> Push into stack.
    Star '*'          --> Pop from stack.

The stack naturally maintains the characters that remain after processing
the input from left to right.


===============================================================================
4. OUR APPROACH: EXPLICIT STACK
===============================================================================

We use two variables:

    1. stack<char> st;
       Stores the characters that survive the operations.

    2. string ans = "";
       Stores the final answer.

STEP-BY-STEP ALGORITHM:

STEP 1:
    Create an empty character stack.

STEP 2:
    Traverse the input string from left to right.

STEP 3:
    For every character:

        CASE 1: STACK IS EMPTY

            If the stack is empty, push the current character.

            This is safe under the problem constraints because a star
            cannot appear without an available character to remove.

        CASE 2: CURRENT CHARACTER IS '*'

            Pop the top character from the stack.

            The star itself is never pushed into the stack.

        CASE 3: CURRENT CHARACTER IS A NORMAL CHARACTER

            Push it into the stack.

STEP 4:
    After processing the entire string, the stack contains all surviving
    characters, but in stack order.

STEP 5:
    Extract all characters from the stack using top() and pop().

    Append each extracted character to ans.

STEP 6:
    Reverse ans because stack extraction gives us the characters in
    reverse order.

STEP 7:
    Return ans.


===============================================================================
5. DRY RUN OF OUR APPROACH
===============================================================================

Input:

    s = "leet**cod*e"

Initially:

    stack = empty
    ans = ""

-------------------------------------------------------------------------------
ITERATION 1:
-------------------------------------------------------------------------------

Current character: 'l'

Stack is empty.

Push 'l'.

Stack:
    l

-------------------------------------------------------------------------------
ITERATION 2:
-------------------------------------------------------------------------------

Current character: 'e'

Stack is not empty.
Current character is not '*'.

Push 'e'.

Stack:
    l e

-------------------------------------------------------------------------------
ITERATION 3:
-------------------------------------------------------------------------------

Current character: 'e'

Push 'e'.

Stack:
    l e e

-------------------------------------------------------------------------------
ITERATION 4:
-------------------------------------------------------------------------------

Current character: 't'

Push 't'.

Stack:
    l e e t

-------------------------------------------------------------------------------
ITERATION 5:
-------------------------------------------------------------------------------

Current character: '*'

Current character is a star.

Pop the top element 't'.

Stack:
    l e e

-------------------------------------------------------------------------------
ITERATION 6:
-------------------------------------------------------------------------------

Current character: '*'

Again, we encounter a star.

Pop the top element 'e'.

Stack:
    l e

-------------------------------------------------------------------------------
ITERATION 7:
-------------------------------------------------------------------------------

Current character: 'c'

Push 'c'.

Stack:
    l e c

-------------------------------------------------------------------------------
ITERATION 8:
-------------------------------------------------------------------------------

Current character: 'o'

Push 'o'.

Stack:
    l e c o

-------------------------------------------------------------------------------
ITERATION 9:
-------------------------------------------------------------------------------

Current character: 'd'

Push 'd'.

Stack:
    l e c o d

-------------------------------------------------------------------------------
ITERATION 10:
-------------------------------------------------------------------------------

Current character: '*'

Pop the top element 'd'.

Stack:
    l e c o

-------------------------------------------------------------------------------
ITERATION 11:
-------------------------------------------------------------------------------

Current character: 'e'

Push 'e'.

Stack:
    l e c o e

-------------------------------------------------------------------------------
FINAL STACK:
-------------------------------------------------------------------------------

Bottom --> l e c o e <-- Top

The remaining characters are:

    "lecoe"

However, when we extract elements using top() and pop(), we get:

    e
    o
    c
    e
    l

Therefore:

    ans = "ecole"

This is reversed compared to the required answer.

After:

    reverse(ans.begin(), ans.end());

We get:

    ans = "lecoe"

Final output:

    "lecoe"


===============================================================================
6. COMPLETE C++ IMPLEMENTATION
===============================================================================

class Solution {
public:
    string removeStars(string s) {
        stack<char> st;
        string ans = "";
        int n = s.length();

        for (int i = 0; i < n; i ++) {
            if (st.empty()) {
                st.push(s[i]);
            }

            else if (s[i] == '*') {
                st.pop();
            }

            else {
                st.push(s[i]);
            }
        }

        while (!st.empty()) {
            ans.push_back(st.top());
            st.pop();
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};


===============================================================================
7. EXPLANATION OF EACH PART OF THE CODE
===============================================================================

1. stack<char> st;

    Creates a stack that stores characters.

    We use it to maintain the characters that survive the operations.

2. string ans = "";

    Creates an empty string to store our final answer.

3. int n = s.length();

    Stores the length of the input string.

4. for (int i = 0; i < n; i ++)

    Traverses the input string from left to right.

5. if (st.empty())

    Checks whether the stack is empty.

    If it is empty, we push the current character.

    Why is this valid?

    Because the problem guarantees that every star has an available
    non-star character to its left.

    Therefore, a star cannot be encountered when there is nothing
    available to remove.

6. else if (s[i] == '*')

    Checks whether the current character is a star.

    If it is, we remove the top element from the stack:

        st.pop();

    We do not push the star into the stack.

7. else

    If the current character is not a star, we push it:

        st.push(s[i]);

8. while (!st.empty())

    Once the input string has been completely processed, we extract
    the remaining characters from the stack.

9. ans.push_back(st.top());

    Adds the current top character to our answer string.

10. st.pop();

    Removes that character from the stack.

11. reverse(ans.begin(), ans.end());

    Reverses the answer because stack extraction produces characters
    in the opposite order.

12. return ans;

    Returns the final resulting string.


===============================================================================
8. WHY DO WE NEED TO REVERSE THE ANSWER?
===============================================================================

This is an important stack concept.

A stack gives us access to the most recently inserted element first.

Suppose the final stack contains:

    Bottom: a b c d :Top

When we extract elements:

    First:  d
    Second: c
    Third:  b
    Fourth: a

Therefore, the extracted string becomes:

    "dcba"

But our required answer is:

    "abcd"

So we reverse the extracted string:

    reverse(ans.begin(), ans.end());

Result:

    "abcd"

This is why reversal is necessary in our explicit stack implementation.


===============================================================================
9. YOUR ALTERNATIVE APPROACH: STRING AS A STACK
===============================================================================

You also discovered another approach:

    Instead of creating stack<char>, we can directly use a string.

Your alternative implementation:

class Solution {
public:
    string removeStars(string s) {
        string ans = "";
        int n = s.length();

        for (int i = 0; i < n; i ++) {
            if (s[i] == '*') {
                ans.pop_back();
            }

            else {
                ans.push_back(s[i]);
            }
        }

        return ans;
    }
};

-------------------------------------------------------------------------------
HOW DOES THIS WORK?
-------------------------------------------------------------------------------

A string supports two operations:

    push_back()
        Adds a character to the end of the string.

    pop_back()
        Removes the last character from the string.

These operations allow us to use a string like a stack.

For example:

    Input: "abc*d"

Initially:

    ans = ""

Read 'a':

    ans.push_back('a');

    ans = "a"

Read 'b':

    ans.push_back('b');

    ans = "ab"

Read 'c':

    ans.push_back('c');

    ans = "abc"

Read '*':

    ans.pop_back();

    ans = "ab"

Read 'd':

    ans.push_back('d');

    ans = "abd"

Final answer:

    "abd"

Notice something important:

    We do not need an additional stack.
    We do not need to extract characters.
    We do not need to reverse the answer.

Why?

Because the string itself maintains the surviving characters in their
correct order.

The last character of ans represents the top of our logical stack.


===============================================================================
10. COMPARISON: EXPLICIT STACK VS STRING AS A STACK
===============================================================================

APPROACH 1: EXPLICIT STACK

    stack<char> st;

    - Uses a separate stack data structure.
    - Pushes normal characters.
    - Pops when a star is encountered.
    - Extracts the remaining characters.
    - Requires reversing the extracted answer.
    - Helps us practise and understand the Stack data structure.

APPROACH 2: STRING AS A STACK

    string ans = "";

    - Uses the answer string as a stack.
    - push_back() inserts a character.
    - pop_back() removes the most recent character.
    - Maintains the correct order automatically.
    - Does not require a separate stack.
    - Does not require a final reversal.

IMPORTANT:

Both approaches are correct under the problem constraints.

The second approach is more compact and uses less auxiliary storage
because it does not need a separate stack and a second output string.

However, since we are currently learning STACKS, using the explicit
stack implementation is valuable practice.


===============================================================================
11. TIME AND SPACE COMPLEXITY
===============================================================================

APPROACH 1: EXPLICIT STACK

TIME COMPLEXITY:

    O(n)

Why?

    1. We traverse the input string once: O(n).
    2. Each character is pushed or popped at most once: O(n).
    3. We extract the remaining stack elements: O(n).
    4. We reverse the answer string: O(n).

    Total:

        O(n) + O(n) + O(n) + O(n) = O(n)

SPACE COMPLEXITY:

    O(n)

Why?

    The stack can store up to n characters.

    The answer string can also store up to n characters.

    Therefore, the total auxiliary storage is O(n).

    If we count the output string separately, the auxiliary stack
    itself uses O(n) space.


APPROACH 2: STRING AS A STACK

TIME COMPLEXITY:

    O(n)

Why?

    We traverse the input string once.

    Each character is either:
        - Added using push_back().
        - Removed using pop_back().

    Both operations are amortized O(1).

    Therefore, total time complexity is O(n).

SPACE COMPLEXITY:

    O(n)

Why?

    The answer string can contain up to n characters.

    There is no separate stack.


===============================================================================
12. IMPORTANT EDGE CASES
===============================================================================

CASE 1: NO STARS

    Input:
        "abc"

    Output:
        "abc"

    Explanation:
        Every character is pushed into the stack.
        No character is removed.


CASE 2: ALL CHARACTERS ARE REMOVED

    Input:
        "erase*****"

    Output:
        ""

    Explanation:
        Every star removes one available character.


CASE 3: STAR AT THE END

    Input:
        "abc*"

    Output:
        "ab"

    Explanation:
        The star removes 'c'.


CASE 4: MULTIPLE CONSECUTIVE STARS

    Input:
        "abcd***"

    Output:
        "a"

    Explanation:
        The stars remove:
            First star  --> d
            Second star --> c
            Third star  --> b


CASE 5: STAR BETWEEN CHARACTERS

    Input:
        "a*b*c"

    Output:
        "c"

    Explanation:
        First star removes 'a'.
        Second star removes 'b'.
        'c' remains.


===============================================================================
13. IMPORTANT LESSONS FROM THIS PROBLEM
===============================================================================

1. STACK FOLLOWS LIFO.

    The last inserted element is removed first.

2. STACK IS USEFUL WHEN WE NEED TO REMOVE THE MOST RECENT ELEMENT.

    This problem requires removing the closest available character
    to the left.

3. WE DO NOT PUSH STARS INTO THE STACK.

    A star is an instruction to remove an element, not a character
    that should remain in the result.

4. WE CAN USE A STRING AS A STACK.

    push_back() behaves like push().
    pop_back() behaves like pop().

5. STACK EXTRACTION REVERSES THE ORDER.

    If we extract elements using top() and pop(), we need to reverse
    the resulting string to restore the original order.

6. ALWAYS UNDERSTAND THE PROBLEM CONSTRAINTS.

    The problem guarantees that every star has an available character
    to remove.

    This is why popping is safe in both implementations.


===============================================================================
14. HOW TO EXPLAIN THIS SOLUTION IN AN INTERVIEW
===============================================================================

"I would solve this problem using a stack because every star removes
the closest available character to its left.

A stack follows the Last In, First Out principle, which perfectly
matches this requirement.

I traverse the string from left to right.

Whenever I encounter a normal character, I push it onto the stack.

Whenever I encounter a star, I pop the top character from the stack.

After processing the entire string, the stack contains only the
characters that should remain.

I extract those characters into a result string and reverse it
because stack extraction gives them in reverse order.

The overall time complexity is O(n), and the space complexity is O(n)."


===============================================================================
15. FINAL REVISION NOTES
===============================================================================

PROBLEM:
    LeetCode 2390 - Removing Stars From a String

CORE CONCEPT:
    Stack / LIFO

MAIN LOGIC:

    Normal character --> Push
    Star '*'          --> Pop

FINAL STEPS:

    Extract stack elements.
    Reverse the extracted string.
    Return the answer.

TIME COMPLEXITY:
    O(n)

SPACE COMPLEXITY:
    O(n)

ALTERNATIVE:
    Use a string as a stack with push_back() and pop_back().

MOST IMPORTANT INSIGHT:

    Whenever a problem asks us to remove the most recent available
    element, think about whether a STACK can solve it.

===============================================================================
                         END OF DOCUMENT
===============================================================================
*/