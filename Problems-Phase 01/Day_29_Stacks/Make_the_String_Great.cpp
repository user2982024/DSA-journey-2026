/*
===============================================================================
                    LEETCODE 1544 - MAKE THE STRING GREAT
===============================================================================

Problem Link:
https://leetcode.com/problems/make-the-string-great/

Difficulty: Easy
Topic: Stack, Strings, Character Manipulation
Language: C++

-------------------------------------------------------------------------------
1. PROBLEM STATEMENT
-------------------------------------------------------------------------------

Given a string s of lowercase and uppercase English letters.

A string is considered GOOD if it does not contain two adjacent characters
where:

1. Both characters represent the same English letter.
2. One character is lowercase and the other is uppercase.

In other words, two adjacent characters are considered a bad pair if they
represent the same letter but have opposite cases.

You can repeatedly select a bad pair and remove both characters.

Return the resulting string after repeatedly removing all bad pairs.

It is guaranteed that the answer is unique.

-------------------------------------------------------------------------------
2. EXAMPLES
-------------------------------------------------------------------------------

Example 1:

Input:
s = "leEeetcode"

Output:
"leetcode"

Explanation:

The characters 'e' and 'E' form a bad pair because they represent the
same letter but have opposite cases.

After removing this pair, the string becomes:

"leetcode"

There are no more bad adjacent pairs.


Example 2:

Input:
s = "abBA"

Output:
""

Explanation:

Step 1:
"abBA"

The characters 'b' and 'B' form a bad pair.

Remove them:

"aA"

Step 2:
The characters 'a' and 'A' now form a bad pair.

Remove them:

""

The resulting string is empty.


Example 3:

Input:
s = "s"

Output:
"s"

Explanation:

There is only one character, so no bad pair exists.

The original string is already GOOD.


-------------------------------------------------------------------------------
3. UNDERSTANDING THE PROBLEM
-------------------------------------------------------------------------------

The main objective is to repeatedly remove adjacent characters that represent
the same English letter but have opposite cases.

Consider:

    "aA"

Both characters represent the same letter, but:

    'a' = lowercase
    'A' = uppercase

Therefore, both characters must be removed.

However:

    "aa"

Both characters are lowercase, so they must remain.

Similarly:

    "AA"

Both characters are uppercase, so they must remain.

And:

    "ab"

These characters represent different letters, so they must also remain.

The important observation is that removing a pair can create a new adjacent
pair that was not adjacent before.

For example:

    "abBA"

Initially, 'b' and 'B' are adjacent and form a bad pair.

After removing them:

    "aA"

Now 'a' and 'A' become adjacent and form another bad pair.

This cascading removal makes a STACK an appropriate data structure.

-------------------------------------------------------------------------------
4. WHY DO WE USE A STACK?
-------------------------------------------------------------------------------

A stack follows the LIFO principle:

    Last In, First Out.

The most recently inserted element is the first element removed.

In this problem, we process the string from left to right.

For every character:

1. If the stack is empty, push the current character.
2. If the current character is identical to the stack's top character,
   push it because identical characters are not a bad pair.
3. If the current character represents the same letter as the stack's top
   character but has the opposite case, remove the top character.
4. Otherwise, push the current character.

Why does this work?

The top of the stack represents the most recently processed character that
has not been removed.

Therefore, it is the only previously processed character that can form a
new bad adjacent pair with the current character.

When a bad pair is removed, the character below the removed character becomes
the new top.

This allows the algorithm to detect cascading removals automatically.

-------------------------------------------------------------------------------
5. APPROACH - STACK
-------------------------------------------------------------------------------

We use:

    stack<char> st;

To store characters that remain after processing the input.

We also use:

    string ans;

To construct the final resulting string.

ALGORITHM:

Step 1:
Initialize an empty character stack.

Step 2:
Traverse the input string from index 0 to n - 1.

Step 3:
For each character s[i]:

    CASE 1: STACK IS EMPTY

    If the stack is empty, push the current character.

        if (st.empty()) {
            st.push(s[i]);
        }


    CASE 2: BOTH CHARACTERS ARE IDENTICAL

    If the top character and current character are identical, push the
    current character.

    Identical characters have the same case, so they do not form a bad pair.

        else if (st.top() == s[i]) {
            st.push(s[i]);
        }


    CASE 3: SAME LETTER, OPPOSITE CASE

    Use tolower() to compare the characters without considering their cases.

        else if (tolower(st.top()) == tolower(s[i])) {
            st.pop();
        }

    If this condition is true, the two characters represent the same
    English letter.

    Since the identical-character case was already handled, these two
    characters must have opposite cases.

    Therefore, remove the top character.

    The current character is also discarded because both characters
    form a bad pair.


    CASE 4: DIFFERENT LETTERS

    If none of the previous conditions match, push the current character.

        else {
            st.push(s[i]);
        }


Step 4:
After processing the complete input string, all remaining characters in
the stack represent the final GOOD string, but they are stored in reverse
order when extracted using pop().

Step 5:
Extract all characters from the stack into the answer string.

        while (!st.empty()) {
            ans.push_back(st.top());
            st.pop();
        }

Step 6:
Reverse the answer string to restore the original left-to-right order.

        reverse(ans.begin(), ans.end());

Step 7:
Return the resulting string.

        return ans;


-------------------------------------------------------------------------------
6. COMPLETE C++ IMPLEMENTATION
-------------------------------------------------------------------------------

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string makeGood(string s) {
        stack<char> st;
        string ans = "";
        int n = s.length();

        for (int i = 0; i < n; i ++) {
            if (st.empty()) {
                st.push(s[i]);
            }

            else if (st.top() == s[i]) {
                st.push(s[i]);
            }

            else if (tolower(st.top()) == tolower(s[i])) {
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


-------------------------------------------------------------------------------
7. DETAILED DRY RUN - EXAMPLE 1
-------------------------------------------------------------------------------

Input:

    s = "leEeetcode"

Initially:

    Stack = []
    Answer = ""

We process every character from left to right.

ITERATION 1:

    Current character = 'l'

    Stack is empty.

    Push 'l'.

    Stack: [l]


ITERATION 2:

    Current character = 'e'

    Stack top = 'l'

    Compare:

        'l' != 'e'

    They represent different letters.

    Push 'e'.

    Stack: [l, e]


ITERATION 3:

    Current character = 'E'

    Stack top = 'e'

    Compare:

        tolower('e') == tolower('E')

        'e' == 'e'

    Both characters represent the same letter but have opposite cases.

    Pop 'e'.

    Current 'E' is also discarded.

    Stack: [l]


ITERATION 4:

    Current character = 'e'

    Stack top = 'l'

    Different letters.

    Push 'e'.

    Stack: [l, e]


ITERATION 5:

    Current character = 'e'

    Stack top = 'e'

    Both characters are identical.

    Push 'e'.

    Stack: [l, e, e]


ITERATION 6:

    Current character = 't'

    Stack top = 'e'

    Different letters.

    Push 't'.

    Stack: [l, e, e, t]


ITERATION 7:

    Current character = 'c'

    Stack top = 't'

    Different letters.

    Push 'c'.

    Stack: [l, e, e, t, c]


ITERATION 8:

    Current character = 'o'

    Stack top = 'c'

    Different letters.

    Push 'o'.

    Stack: [l, e, e, t, c, o]


ITERATION 9:

    Current character = 'd'

    Stack top = 'o'

    Different letters.

    Push 'd'.

    Stack: [l, e, e, t, c, o, d]


ITERATION 10:

    Current character = 'e'

    Stack top = 'd'

    Different letters.

    Push 'e'.

    Stack: [l, e, e, t, c, o, d, e]


FINAL STACK:

    [l, e, e, t, c, o, d, e]

Now extract the stack using pop().

The extraction order is:

    "edocteel"

This is reversed because a stack follows LIFO.

Reverse the string:

    "leetcode"

FINAL OUTPUT:

    "leetcode"


-------------------------------------------------------------------------------
8. DETAILED DRY RUN - EXAMPLE 2
-------------------------------------------------------------------------------

Input:

    s = "abBA"

This example demonstrates cascading removals.

Initially:

    Stack = []


ITERATION 1:

    Current character = 'a'

    Stack is empty.

    Push 'a'.

    Stack: [a]


ITERATION 2:

    Current character = 'b'

    Stack top = 'a'

    Different letters.

    Push 'b'.

    Stack: [a, b]


ITERATION 3:

    Current character = 'B'

    Stack top = 'b'

    Compare:

        tolower('b') == tolower('B')

    Same letter, opposite case.

    Pop 'b'.

    Stack: [a]


ITERATION 4:

    Current character = 'A'

    Stack top = 'a'

    Compare:

        tolower('a') == tolower('A')

    Same letter, opposite case.

    Pop 'a'.

    Stack: []


FINAL RESULT:

    ""

Both pairs are removed, and the resulting string is empty.


-------------------------------------------------------------------------------
9. STEP-BY-STEP STACK VISUALIZATION
-------------------------------------------------------------------------------

Example:

    s = "abBA"

    Character       Operation             Stack

       a            Push a                [a]

       b            Push b                [a, b]

       B            Pop b                 [a]

       A            Pop a                 []

    Final Answer = ""


-------------------------------------------------------------------------------
10. TIME COMPLEXITY ANALYSIS
-------------------------------------------------------------------------------

Let n be the length of the input string.

A. TRAVERSING THE INPUT STRING

We iterate through the string once.

    for (int i = 0; i < n; i ++)

This takes:

    O(n)


B. STACK OPERATIONS

For every character, we perform a constant number of stack operations.

The possible operations are:

    push()
    pop()
    top()
    empty()

Each of these operations takes O(1) time.

An important observation:

Every character can be pushed onto the stack at most once.

Every character that gets removed can be popped at most once.

Therefore, across the entire algorithm, the total number of push and pop
operations is O(n).

Even though the stack operations are inside a loop, their total cost is
linear.

    O(n)


C. CONSTRUCTING THE ANSWER

We extract the remaining characters from the stack.

At most n characters can remain.

Therefore:

    O(n)


D. REVERSING THE ANSWER

The reverse() function processes the resulting string.

In the worst case, the answer contains n characters.

Therefore:

    O(n)


TOTAL TIME COMPLEXITY:

    O(n) + O(n) + O(n) + O(n)

    = O(n)


FINAL TIME COMPLEXITY:

    O(n)


-------------------------------------------------------------------------------
11. SPACE COMPLEXITY ANALYSIS
-------------------------------------------------------------------------------

We use a stack to store the characters that have not been removed.

In the worst case, no bad pair exists.

For example:

    s = "abcdef"

Every character is pushed onto the stack.

Therefore, the stack can contain n characters.

    Stack Space = O(n)


We also use an answer string.

In the worst case, the resulting string contains all n characters.

    Answer Space = O(n)


TOTAL AUXILIARY SPACE:

    O(n) + O(n) = O(n)


FINAL SPACE COMPLEXITY:

    O(n)

Note:
The input string is not counted as auxiliary space.

The answer string and stack both require additional memory.


-------------------------------------------------------------------------------
12. EDGE CASES
-------------------------------------------------------------------------------

CASE 1: EMPTY STRING

Input:

    s = ""

Output:

    ""

Explanation:

The loop does not execute, the stack remains empty, and the answer is empty.


CASE 2: SINGLE CHARACTER

Input:

    s = "a"

Output:

    "a"

Explanation:

There is no adjacent character to form a bad pair.


CASE 3: IDENTICAL LOWERCASE CHARACTERS

Input:

    s = "aa"

Output:

    "aa"

Explanation:

Both characters have the same case and must remain.


CASE 4: IDENTICAL UPPERCASE CHARACTERS

Input:

    s = "AA"

Output:

    "AA"

Explanation:

Both characters are uppercase, so they do not form a bad pair.


CASE 5: OPPOSITE CASES

Input:

    s = "aA"

Output:

    ""

Explanation:

Both characters represent the same letter but have opposite cases.


CASE 6: DIFFERENT LETTERS

Input:

    s = "ab"

Output:

    "ab"

Explanation:

The characters represent different letters.


CASE 7: CASCADING REMOVALS

Input:

    s = "abBA"

Output:

    ""

Explanation:

First, 'b' and 'B' are removed.

Then, 'a' and 'A' become adjacent and are also removed.


CASE 8: NO BAD PAIRS

Input:

    s = "abcdef"

Output:

    "abcdef"

Explanation:

No adjacent characters represent the same letter with opposite cases.


-------------------------------------------------------------------------------
13. IMPORTANT C++ CONCEPTS USED
-------------------------------------------------------------------------------

A. STACK

Header:

    #include <stack>

Declaration:

    stack<char> st;

A stack stores elements according to the LIFO principle.

Important operations:

    st.push(value);    // Inserts an element
    st.pop();          // Removes the top element
    st.top();          // Returns the top element
    st.empty();        // Checks whether the stack is empty
    st.size();         // Returns the number of elements

Important:

    pop() does not return the removed element.

    Always check whether the stack is empty before accessing top() or
    calling pop().


B. TOSTRING? NO - TOLOWER()

Header:

    #include <cctype>

Function:

    tolower(character)

It converts an uppercase English letter to its lowercase equivalent.

Examples:

    tolower('A') = 'a'
    tolower('B') = 'b'
    tolower('Z') = 'z'
    tolower('a') = 'a'

In this problem:

    tolower(st.top()) == tolower(s[i])

This allows us to compare two letters without considering their cases.

For this problem's English-letter input, this comparison is sufficient
because the previous condition already handles identical characters.

A more general C++ usage with potentially negative signed-char values is:

    tolower(static_cast<unsigned char>(ch))


C. PUSH_BACK()

Function:

    ans.push_back(character);

Adds a character to the end of a string.

Example:

    string ans;

    ans.push_back('a');
    ans.push_back('b');

    // ans = "ab"


D. REVERSE()

Function:

    reverse(ans.begin(), ans.end());

Reverses the elements of a string in place.

Example:

    string ans = "abc";

    reverse(ans.begin(), ans.end());

    // ans = "cba"

Important:

    reverse() modifies the original string.

    It does not return the reversed string.


E. STRING LENGTH

Function:

    s.length();

Returns the number of characters in the string.

Example:

    string s = "hello";

    int n = s.length();

    // n = 5


-------------------------------------------------------------------------------
14. COMMON MISTAKES TO AVOID
-------------------------------------------------------------------------------

1. REMOVING IDENTICAL CHARACTERS

Incorrect logic:

    if (tolower(st.top()) == tolower(s[i])) {
        st.pop();
    }

This alone would also remove identical characters such as 'a' and 'a'.

Our implementation avoids this by checking:

    else if (st.top() == s[i])

before checking the case-insensitive comparison.


2. FORGETTING TO DISCARD THE CURRENT CHARACTER

When a bad pair is detected, we only pop the previous character.

We must also avoid pushing the current character.

Correct:

    else if (tolower(st.top()) == tolower(s[i])) {
        st.pop();
    }


3. ACCESSING AN EMPTY STACK

Calling:

    st.top();

on an empty stack is invalid.

Always ensure the stack is nonempty before accessing its top.


4. FORGETTING TO REVERSE THE ANSWER

Extracting characters through pop() gives them in reverse order.

Therefore, reverse the constructed answer before returning it.


5. THINKING THAT THE ALGORITHM NEEDS MULTIPLE PASSES

A common approach might repeatedly scan the string to remove bad pairs.

However, a stack handles cascading removals during a single left-to-right
pass.

There is no need to repeatedly process the entire string.


-------------------------------------------------------------------------------
15. WHY THE STACK SOLUTION IS EFFICIENT
-------------------------------------------------------------------------------

The stack solution is efficient because it processes every character once.

Consider:

    "abBA"

After removing 'b' and 'B', the stack immediately exposes 'a'.

When the next character 'A' arrives, the algorithm compares it with 'a'
and removes that pair.

This means we do not need to move characters around or repeatedly scan
the string.

Each character is pushed at most once and popped at most once.

Therefore:

    Time Complexity  = O(n)
    Space Complexity = O(n)


-------------------------------------------------------------------------------
16. INTERVIEW TAKEAWAYS
-------------------------------------------------------------------------------

Important concepts demonstrated by this problem:

1. Understanding when a stack is useful for adjacent-element processing.

2. Using the stack's top element to compare the current character with
   the most recently retained character.

3. Handling cascading removals naturally through stack operations.

4. Using tolower() to compare English letters without considering case.

5. Understanding why pop() removes an element but does not return it.

6. Constructing a string from a stack and reversing it to restore the
   original order.

7. Recognizing that a nested or conditional stack operation can still
   result in O(n) total time because each element is pushed and popped
   at most once.

8. Explaining the difference between identical characters and characters
   with opposite cases.


-------------------------------------------------------------------------------
17. FINAL SUMMARY
-------------------------------------------------------------------------------

Problem:
    LeetCode 1544 - Make The String Great

Approach:
    Stack

Data Structure:
    stack<char>

Main Logic:
    Compare the current character with the top of the stack.

    If both are identical:
        Push the current character.

    If both represent the same letter but have opposite cases:
        Pop the stack's top and discard the current character.

    Otherwise:
        Push the current character.

Final Processing:
    Extract the stack into a string and reverse it.

Time Complexity:
    O(n)

Space Complexity:
    O(n)

Key Learning:
    A stack can efficiently handle cascading adjacent-character removals
    in a single traversal.

===============================================================================
                         END OF SOLUTION
===============================================================================
*/