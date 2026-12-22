/*
===============================================================================
                 LEETCODE 1021 - REMOVE OUTERMOST PARENTHESES
===============================================================================

Problem Number : 1021
Problem Name   : Remove Outermost Parentheses
Difficulty     : Easy
Topic          : Stack / String / Depth Tracking
Language       : C++
Problem Link   : https://leetcode.com/problems/remove-outermost-parentheses/

Status         : SOLVED - ACCEPTED

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

We are given a string 's' containing balanced parentheses.

Our task is to remove the outermost parentheses of every primitive
parentheses string and return the resulting string.

A primitive parentheses string is a non-empty balanced parentheses
string that cannot be divided into two non-empty balanced parentheses
strings.

Example 1:

Input:
s = "(()())(())"

The input consists of two primitive parentheses strings:

"(()())" and "(())"

Removing the outermost parentheses:

"(()())"  ->  "()()"
"(())"    ->  "()"

Combining the results:

Output:
"()()()"


Example 2:

Input:
s = "(()())(())(()(()))"

Primitive strings:

"(()())"
"(())"
"(()(()))"

After removing their outermost parentheses:

"()()"
"()"
"()(())"

Output:
"()()()()(())"


Example 3:

Input:
s = "()()"

Primitive strings:

"()"
"()"

After removing the outermost parentheses:

""
""

Output:
""


===============================================================================
2. INITIAL PROBLEM-SOLVING THOUGHT PROCESS
===============================================================================

Before writing code, we need to understand what information is necessary
to solve this problem.

We are dealing with nested parentheses.

Consider:

s = "(()())"

The first opening parenthesis and the last closing parenthesis represent
the outermost parentheses.

We need to remove these two characters while keeping everything inside.

The important question is:

HOW CAN WE IDENTIFY WHETHER A PARENTHESIS IS AN OUTERMOST PARENTHESIS
OR AN INNER PARENTHESIS WHILE TRAVERSING THE STRING?

We need some way to track the current nesting level.

This leads us to the concept of DEPTH TRACKING.


===============================================================================
3. UNDERSTANDING THE DEPTH CONCEPT
===============================================================================

We can use a simple integer variable to track the nesting depth of
parentheses.

Initially:

    int depth = 0;

We follow two basic rules:

1. Whenever we encounter an opening parenthesis '(',
   increase depth by one.

2. Whenever we encounter a closing parenthesis ')',
   decrease depth by one.

Consider:

s = "(()())"

Let's track the depth:

Character       Operation              Depth
------------------------------------------------
   '('          Increase                  1
   '('          Increase                  2
   ')'          Decrease                  1
   '('          Increase                  2
   ')'          Decrease                  1
   ')'          Decrease                  0
------------------------------------------------

Notice that depth tells us the current nesting level.

Initially, depth is zero.

When we encounter the first opening parenthesis, depth changes
from 0 to 1.

When we encounter the last closing parenthesis, depth changes
from 1 to 0.

These are the two outermost parentheses.

All other parentheses are inside them.

THIS IS THE KEY OBSERVATION BEHIND OUR SOLUTION.


===============================================================================
4. IDENTIFYING OUTERMOST AND INNER PARENTHESES
===============================================================================

Now we need to determine which parentheses should be added to our
answer and which should be skipped.

We have two different situations.


------------------------------
A. OPENING PARENTHESIS '('
------------------------------

Whenever we encounter an opening parenthesis, we first check
the current depth.


SITUATION 1: DEPTH IS ZERO

    depth = 0
    character = '('

This is the beginning of a primitive parentheses string.

It is an outermost opening parenthesis.

Therefore, we skip it.

After checking, we increase depth:

    depth++;


SITUATION 2: DEPTH IS GREATER THAN ZERO

    depth = 1
    character = '('

This is an inner opening parenthesis.

Therefore, we include it in our answer.

Then we increase depth.

The logic is:

    if (s[i] == '(') {

        if (depth > 0) {
            ans.push_back(s[i]);
        }

        depth++;
    }


IMPORTANT OBSERVATION:

For an opening parenthesis, we check the current depth BEFORE
incrementing it.

Why?

Because when depth is zero, the current opening parenthesis is
the outermost opening parenthesis and must be removed.


------------------------------
B. CLOSING PARENTHESIS ')'
------------------------------

Now let's understand the closing parenthesis.

Whenever we encounter ')', we must decrease depth first.


SITUATION 1: DEPTH CHANGES FROM 2 TO 1

This is an inner closing parenthesis.

We must keep it.


SITUATION 2: DEPTH CHANGES FROM 1 TO 0

This is the outermost closing parenthesis.

We must skip it.

Therefore, our logic becomes:

    else if (s[i] == ')') {

        depth--;

        if (depth > 0) {
            ans.push_back(s[i]);
        }
    }


IMPORTANT OBSERVATION:

For a closing parenthesis, we decrease depth BEFORE checking
whether it should be included in the answer.

Why?

Because we need to identify whether the current closing parenthesis
returns us to depth zero.

If it does, it is the outermost closing parenthesis.


===============================================================================
5. THE MOST IMPORTANT OBSERVATION: OPERATION ORDERING
===============================================================================

This is the most important part of the entire problem.

Opening and closing parentheses require different operation orders.


FOR OPENING PARENTHESES:

    1. Check the current depth.
    2. Add the parenthesis if depth > 0.
    3. Increment depth.


FOR CLOSING PARENTHESES:

    1. Decrement depth.
    2. Check the updated depth.
    3. Add the parenthesis if depth > 0.


WHY ARE THE ORDERS DIFFERENT?

Because we need to check the appropriate state of depth for each
character.

For opening parentheses, we need the depth BEFORE entering the new level.

For closing parentheses, we need the depth AFTER leaving the current level.

This allows us to distinguish outermost parentheses from inner parentheses.


===============================================================================
6. COMPLETE DRY RUN
===============================================================================

Let's perform a complete dry run using:

    s = "(()())(())"

Initially:

    string ans = "";
    int depth = 0;

We traverse the input string from left to right.


Index   Character   Depth Before   Operation             Depth After   Answer
--------------------------------------------------------------------------------
  0        '('           0         Skip, increment           1          ""
  1        '('           1         Add, increment            2          "("
  2        ')'           2         Decrement, add             1          "()"
  3        '('           1         Add, increment            2          "()("
  4        ')'           2         Decrement, add             1          "()()"
  5        ')'           1         Decrement, skip             0          "()()"
  6        '('           0         Skip, increment           1          "()()"
  7        '('           1         Add, increment            2          "()()("
  8        ')'           2         Decrement, add             1          "()()()"
  9        ')'           1         Decrement, skip             0          "()()()"
--------------------------------------------------------------------------------

Final answer:

    "()()()"


NOTICE:

Our depth returns to zero after processing each primitive parentheses
string.

This confirms that the outermost opening and closing parentheses
are successfully excluded.


===============================================================================
7. WHY DID WE CHOOSE AN INTEGER INSTEAD OF A STACK?
===============================================================================

This problem belongs to the Stack category, but our final solution
does not require an explicit stack.

WHY?

Because we only need to know the current nesting depth.

We don't need to remember the individual opening parentheses.

A simple integer is sufficient to track how deeply nested we
currently are.

For example:

    int depth = 0;

This variable provides all the information necessary to identify
the outermost parentheses.


DATA STRUCTURE COMPARISON:

1. Stack:
   Not required because individual brackets do not need to be stored.

2. Map:
   Not required because no key-value relationship is needed.

3. Pair:
   Not required because no paired data structure is needed.

4. Integer:
   Required to track the current nesting depth.

5. String:
   Required to store the resulting answer.


IMPORTANT DSA LESSON:

A problem may be categorized under a particular data structure,
but that does not mean we must always use that data structure.

We should choose the simplest data structure that provides the
information our algorithm needs.


===============================================================================
8. COMPLETE C++ IMPLEMENTATION
===============================================================================

class Solution {
public:
    string removeOuterParentheses(string s) {

        string ans = "";

        int depth = 0;

        int n = s.length();

        for (int i = 0; i < n; i++) {

            if (s[i] == '(') {

                if (depth > 0) {
                    ans.push_back(s[i]);
                }

                depth++;
            }

            else if (s[i] == ')') {

                depth--;

                if (depth > 0) {
                    ans.push_back(s[i]);
                }
            }
        }

        return ans;
    }
};


===============================================================================
9. UNDERSTANDING EVERY PART OF THE CODE
===============================================================================


A. ANSWER STRING

    string ans = "";

This string stores all the parentheses that should remain after
removing the outermost parentheses.

Initially, it is empty.


B. DEPTH VARIABLE

    int depth = 0;

This variable tracks the current nesting level.

It increases when we encounter '(' and decreases when we encounter ')'.


C. INPUT LENGTH

    int n = s.length();

This stores the length of the input string.

It allows us to traverse the complete string.


D. TRAVERSAL LOOP

    for (int i = 0; i < n; i++)

We traverse the input string once, from left to right.


E. OPENING PARENTHESIS CONDITION

    if (s[i] == '(') {

        if (depth > 0) {
            ans.push_back(s[i]);
        }

        depth++;
    }

If the current character is an opening parenthesis:

- Check the current depth.
- If depth is greater than zero, it is an inner opening parenthesis.
- Add it to the answer.
- Otherwise, skip it because it is an outermost opening parenthesis.
- Increase depth.


F. CLOSING PARENTHESIS CONDITION

    else if (s[i] == ')') {

        depth--;

        if (depth > 0) {
            ans.push_back(s[i]);
        }
    }

If the current character is a closing parenthesis:

- First decrease depth.
- If the updated depth is greater than zero, it is an inner closing
  parenthesis, so add it to the answer.
- Otherwise, skip it because it is an outermost closing parenthesis.


G. RETURN STATEMENT

    return ans;

After processing the complete input string, return the resulting answer.


===============================================================================
10. TIME COMPLEXITY ANALYSIS
===============================================================================

Let n represent the length of the input string.

Our algorithm traverses the input string exactly once.

    for (int i = 0; i < n; i++)

This loop executes n times.

Inside the loop, we perform:

- Character comparisons.
- Integer increments and decrements.
- Conditional checks.
- String append operations.

Appending a character to a C++ string takes amortized O(1) time.

Therefore, processing all n characters takes O(n) time.

FINAL TIME COMPLEXITY:

    O(n)


WHY ISN'T IT O(n^2)?

Because we don't have a nested loop.

We process each input character once, and we don't repeatedly
traverse the input string.


===============================================================================
11. SPACE COMPLEXITY ANALYSIS
===============================================================================

We use two integer variables:

    int depth;
    int n;

These require O(1) auxiliary space.

However, we also maintain:

    string ans;

In the worst case, the answer string can contain almost all
the characters of the input string.

Therefore, the output string requires O(n) space.


FINAL SPACE COMPLEXITY:

Auxiliary space excluding output:

    O(1)

Output space:

    O(n)

Total space including output:

    O(n)


===============================================================================
12. EDGE CASES
===============================================================================


CASE 1: ONLY ONE PRIMITIVE PAIR

Input:

    s = "()"

The outermost opening and closing parentheses are removed.

Output:

    ""


CASE 2: MULTIPLE PRIMITIVE PAIRS

Input:

    s = "()()()"

Every primitive pair is removed.

Output:

    ""


CASE 3: NESTED PARENTHESES

Input:

    s = "((()))"

Only the outermost pair is removed.

Output:

    "(())"


CASE 4: MULTIPLE NESTED PRIMITIVE STRINGS

Input:

    s = "(()())(())"

Output:

    "()()()"


CASE 5: MORE COMPLEX NESTING

Input:

    s = "(()(()))"

Remove the first and last parentheses.

Output:

    "()(())"


===============================================================================
13. COMMON MISTAKES AND LESSONS LEARNED
===============================================================================


MISTAKE 1: INCREMENTING DEPTH BEFORE CHECKING AN OPENING PARENTHESIS

If we increment depth first, the initial depth of zero becomes one.

Then we lose the simple ability to identify the outermost opening
parenthesis using the original depth.

Correct order:

    Check -> Add if needed -> Increment


MISTAKE 2: CHECKING CLOSING PARENTHESES BEFORE DECREMENTING

For the final closing parenthesis of a primitive string, the current
depth is one.

If we check before decrementing, we might incorrectly include the
outermost closing parenthesis.

Correct order:

    Decrement -> Check -> Add if needed


MISTAKE 3: THINKING WE ALWAYS NEED A STACK

Although this is a stack-related problem, the nesting depth can be
tracked using an integer.

We should not use a more complicated data structure when a simpler
one is sufficient.


===============================================================================
14. KEY DSA LESSONS
===============================================================================

This problem teaches several important concepts:

1. DEPTH TRACKING:
   Using an integer to track nested structures.

2. STRING TRAVERSAL:
   Processing characters sequentially.

3. CONDITIONAL PROCESSING:
   Deciding whether a character should be included or skipped.

4. OPERATION ORDERING:
   Understanding why the order of operations matters.

5. ALGORITHM DESIGN:
   Finding the minimum information needed to solve a problem.

6. COMPLEXITY ANALYSIS:
   Understanding linear time and space complexity.


===============================================================================
15. INTERVIEW EXPLANATION
===============================================================================

If an interviewer asks you to explain your approach, you can say:

"I will traverse the input string while maintaining an integer
variable called depth, initially set to zero.

Whenever I encounter an opening parenthesis, I first check whether
the current depth is greater than zero. If it is, the parenthesis
is an inner opening parenthesis, so I add it to my answer.
Then I increment the depth.

Whenever I encounter a closing parenthesis, I first decrement
the depth. If the updated depth is greater than zero, it means
the current closing parenthesis is an inner closing parenthesis,
so I add it to the answer. Otherwise, it is an outermost closing
parenthesis, so I skip it.

After traversing the complete string, I return the answer.

This approach takes O(n) time and O(n) total space, including
the output string."


===============================================================================
16. FINAL REVISION NOTES
===============================================================================

Problem:
    LeetCode #1021 - Remove Outermost Parentheses

Core Concept:
    Depth Tracking

Variables:
    depth - Tracks nesting level.
    ans   - Stores the resulting string.
    n     - Stores input length.

Opening Parenthesis Logic:

    if (s[i] == '(') {

        if (depth > 0) {
            ans.push_back(s[i]);
        }

        depth++;
    }


Closing Parenthesis Logic:

    else if (s[i] == ')') {

        depth--;

        if (depth > 0) {
            ans.push_back(s[i]);
        }
    }


Time Complexity:
    O(n)

Auxiliary Space Complexity:
    O(1)

Total Space Complexity:
    O(n)


FINAL TAKEAWAY:

The most important lesson from this problem is that we can identify
outermost parentheses by tracking the nesting depth.

We don't need to explicitly store opening parentheses in a stack
because the current depth provides all the information we need.

Understanding the problem and discovering the correct observations
is more important than memorizing the final code.


===============================================================================
                    END OF PROBLEM DOCUMENTATION
===============================================================================
*/