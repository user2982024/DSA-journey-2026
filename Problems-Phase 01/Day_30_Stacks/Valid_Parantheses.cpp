/*
===============================================================================
                    LEETCODE 20 - VALID PARENTHESES
===============================================================================

Problem Number : 20
Problem Name   : Valid Parentheses
Difficulty     : Easy
Topic          : Stack / String
Language       : C++
Problem Link   : https://leetcode.com/problems/valid-parentheses/

Status         : SOLVED - ACCEPTED

===============================================================================
1. PROBLEM UNDERSTANDING
===============================================================================

We are given a string s containing three types of parentheses:

    1. Round parentheses:  ( )
    2. Curly parentheses:  { }
    3. Square parentheses: [ ]

Our task is to determine whether the given string contains valid
and correctly matched parentheses.

A string is considered valid if:

1. Every opening bracket has a corresponding closing bracket
   of the same type.

2. Every opening bracket is closed by its corresponding closing bracket.

3. The brackets are closed in the correct order.

Examples:

Example 1:

Input:
    s = "()"

Output:
    true

Explanation:
    The opening round bracket is correctly closed by the closing
    round bracket.


Example 2:

Input:
    s = "()[]{}"

Output:
    true

Explanation:
    All three types of parentheses are correctly matched.


Example 3:

Input:
    s = "(]"

Output:
    false

Explanation:
    The opening round bracket does not match the closing square bracket.


Example 4:

Input:
    s = "([])"

Output:
    true

Explanation:
    The square brackets are correctly nested inside the round brackets.


Example 5:

Input:
    s = "([)]"

Output:
    false

Explanation:
    Although the number of opening and closing brackets is equal,
    their order is incorrect.

    The square bracket is opened after the round bracket, so it must
    be closed before the round bracket.

    However, the round bracket is closed first.

    Therefore, the string is invalid.


===============================================================================
2. INITIAL PROBLEM-SOLVING THOUGHT PROCESS
===============================================================================

Initially, we need to understand what information is necessary
to determine whether the parentheses are valid.

We have three different types of opening and closing brackets.

My first thought was to use three different depth variables:

    int roundDepth = 0;
    int squareDepth = 0;
    int curlyDepth = 0;

The idea was:

- Increase the corresponding depth whenever an opening bracket appears.
- Decrease the corresponding depth whenever its closing bracket appears.
- At the end, check whether all three depths are zero.

For example:

    s = "()[]{}"

All three depths would return to zero.

This approach can detect some invalid strings, but it has an important
limitation.

Let's understand why.


===============================================================================
3. WHY THE THREE-COUNTER APPROACH FAILS
===============================================================================

Consider:

    s = "([)]"

Let's track our three depth variables.

Character       Round Depth       Square Depth
------------------------------------------------
   '('                1                 0
   '['                1                 1
   ')'                0                 1
   ']'                0                 0
------------------------------------------------

At the end:

    roundDepth = 0
    squareDepth = 0
    curlyDepth = 0

A counter-based algorithm might conclude that the string is valid.

But the actual answer is FALSE.

WHY?

Because the closing round bracket ')' appears while the square
bracket '[' is still waiting to be closed.

The three counters remember HOW MANY opening brackets are waiting
to be closed.

However, they do not remember WHICH opening bracket appeared most
recently.

This is the fundamental limitation of the counter approach.


===============================================================================
4. DISCOVERING THE NEED FOR A STACK
===============================================================================

To solve this problem, we need to remember the most recently
encountered opening bracket.

This leads us to the STACK data structure.

A stack follows the LIFO principle:

    LAST IN, FIRST OUT

The last element inserted into the stack is the first element removed.

This is exactly what we need for valid parentheses.

Consider:

    s = "([])"

Let's process the string.

STEP 1:

Character:

    '('

The stack is empty.

Push '(' into the stack.

Stack:

    (


STEP 2:

Character:

    '['

Push '[' into the stack.

Stack:

    [
    (
    
The square bracket is now at the top.


STEP 3:

Character:

    ']'

The current closing bracket is ']'.

The top element of the stack is '['.

They match!

Therefore, pop the top element.

Stack:

    (


STEP 4:

Character:

    ')'

The current closing bracket is ')'.

The top element of the stack is '('.

They match!

Therefore, pop the top element.

Stack:

    EMPTY


At the end, the stack is empty.

Therefore, the string is valid.


IMPORTANT OBSERVATION:

Whenever we encounter an opening bracket, we push it into the stack.

Whenever we encounter a closing bracket, we check whether it matches
the most recently encountered opening bracket.

If it matches, we pop the opening bracket.

If it does not match, the string is invalid.


===============================================================================
5. DEVELOPING THE ALGORITHM STEP BY STEP
===============================================================================

We divide the problem into two main categories:

    1. Opening brackets
    2. Closing brackets


------------------------------
A. WHEN AN OPENING BRACKET ARRIVES
------------------------------

The opening brackets are:

    '('
    '{'
    '['

Whenever we encounter any of these characters, we push it into
the stack.

For example:

    if (s[i] == '(' || s[i] == '{' || s[i] == '[') {
        st.push(s[i]);
    }

WHY?

Because we need to remember every opening bracket until its
corresponding closing bracket arrives.


------------------------------
B. WHEN A CLOSING BRACKET ARRIVES
------------------------------

The closing brackets are:

    ')'
    '}'
    ']'

Whenever we encounter a closing bracket, we need to perform
two important checks.


CHECK 1: IS THE STACK EMPTY?

If the stack is empty, there is no opening bracket available
to match the incoming closing bracket.

For example:

    s = ")("

The first character is a closing bracket.

There is no opening bracket before it.

Therefore, the string is immediately invalid.

Conceptually:

    if (st.empty()) {
        return false;
    }


CHECK 2: DOES THE TOP ELEMENT MATCH THE CLOSING BRACKET?

We need to check whether the top element is the corresponding
opening bracket.

The three valid matching combinations are:

    '('  ->  ')'
    '{'  ->  '}'
    '['  ->  ']'

For example:

    if (st.top() == '(' && s[i] == ')')

This checks whether the top opening bracket matches the incoming
closing bracket.

We need to handle all three combinations.


===============================================================================
6. DERIVING THE MATCHING CONDITION
===============================================================================

There are three possible matching pairs.

PAIR 1:

    '(' and ')'

Condition:

    st.top() == '(' && s[i] == ')'


PAIR 2:

    '{' and '}'

Condition:

    st.top() == '{' && s[i] == '}'


PAIR 3:

    '[' and ']'

Condition:

    st.top() == '[' && s[i] == ']'


We combine all three conditions using the logical OR operator:

    ||

This means that if ANY ONE of these three matching conditions
is true, the incoming closing bracket matches the stack top.

Complete matching condition:

    if ((st.top() == '(' && s[i] == ')') ||
        (st.top() == '{' && s[i] == '}') ||
        (st.top() == '[' && s[i] == ']'))

If the condition is true, we pop the top element.

Otherwise, the string is invalid.


===============================================================================
7. UNDERSTANDING THE THREE POSSIBLE SITUATIONS
===============================================================================

Whenever a closing bracket arrives, three situations are possible.


SITUATION 1: STACK IS EMPTY

Example:

    s = ")"

There is no opening bracket available.

Return false immediately.


SITUATION 2: STACK TOP MATCHES THE CLOSING BRACKET

Example:

    s = "([])"

When ']' arrives, the stack top is '['.

They match.

Therefore:

    st.pop();

The opening bracket is removed from the stack.


SITUATION 3: STACK TOP DOES NOT MATCH THE CLOSING BRACKET

Example:

    s = "([)"

When ')' arrives, the stack top is '['.

They do not match.

Therefore, return false immediately.


===============================================================================
8. WHY DO WE CHECK WHETHER THE STACK IS EMPTY FIRST?
===============================================================================

Before calling:

    st.top();

We must make sure the stack is not empty.

Calling top() on an empty stack causes undefined behavior.

Similarly, calling pop() on an empty stack is also invalid.

Therefore, the correct order is:

    1. Check whether the stack is empty.
    2. If empty, return false.
    3. Otherwise, access the top element.
    4. Check whether it matches.
    5. Pop if it matches.

This is an important C++ programming lesson when working with stacks.


===============================================================================
9. COMPLETE DRY RUN
===============================================================================

Let's perform a complete dry run using:

    s = "([])"

Initially:

    stack<char> st;

The stack is empty.


STEP 1:

Current character:

    '('

Stack is empty.

Push '('.

Stack:

    (


STEP 2:

Current character:

    '['

Stack is not empty.

The incoming character is an opening bracket.

It does not match any closing-bracket condition.

Push '['.

Stack:

    [
    (


STEP 3:

Current character:

    ']'

Stack is not empty.

Check whether the top element matches the incoming bracket.

    st.top() == '['
    s[i] == ']'

They match.

Execute:

    st.pop();

Stack:

    (


STEP 4:

Current character:

    ')'

Stack is not empty.

Check:

    st.top() == '('
    s[i] == ')'

They match.

Execute:

    st.pop();

Stack:

    EMPTY


STEP 5:

The complete string has been processed.

Check:

    st.empty()

It returns true.

Therefore:

    return true;


FINAL OUTPUT:

    true


===============================================================================
10. COMPLETE DRY RUN OF AN INVALID STRING
===============================================================================

Consider:

    s = "([)]"

Initially:

    stack<char> st;


STEP 1:

Character:

    '('

Push '('.

Stack:

    (


STEP 2:

Character:

    '['

Push '['.

Stack:

    [
    (


STEP 3:

Character:

    ')'

Stack top:

    '['

Incoming closing bracket:

    ')'

Check the matching combinations.

    '[' does not match ')'.

Therefore:

    return false;

The algorithm immediately identifies that the string is invalid.

This demonstrates why remembering the most recently opened bracket
is necessary.


===============================================================================
11. OUR ORIGINAL IMPLEMENTATION APPROACH
===============================================================================

We designed our algorithm using the following logic:

1. If the stack is empty, push the incoming character.

2. Otherwise, if the incoming character is a closing bracket and
   it does not match the stack top, return false.

3. Otherwise, if the incoming character is a closing bracket and
   it matches the stack top, pop the stack.

4. Otherwise, push the incoming character.

5. After processing the entire string, check whether the stack
   is empty.

6. If the stack is empty, return true.

7. Otherwise, return false.


IMPORTANT OBSERVATION ABOUT OUR IMPLEMENTATION:

In our implementation, we allow a closing bracket to enter an empty
stack.

For example:

    s = ")"

The closing bracket is pushed into the stack.

It remains unmatched, so the stack is not empty at the end.

Therefore, the algorithm returns false.

This is a valid alternative to immediately rejecting a closing
bracket when the stack is empty.

The algorithm detects the invalidity through the final empty-stack
condition.


===============================================================================
12. COMPLETE C++ IMPLEMENTATION - OUR ACCEPTED SOLUTION
===============================================================================

class Solution {
public:
    bool isValid(string s) {

        stack<char> st;

        int n = s.length();

        for (int i = 0; i < n; i++) {

            if (st.empty()) {

                st.push(s[i]);
            }

            else if ((s[i] == ')' && st.top() != '(') ||
                     (s[i] == ']' && st.top() != '[') ||
                     (s[i] == '}' && st.top() != '{')) {

                return false;
            }

            else if ((s[i] == ')' && st.top() == '(') ||
                     (s[i] == ']' && st.top() == '[') ||
                     (s[i] == '}' && st.top() == '{')) {

                st.pop();
            }

            else {

                st.push(s[i]);
            }
        }

        if (st.empty()) {
            return true;
        }

        else {
            return false;
        }
    }
};


===============================================================================
13. UNDERSTANDING EVERY PART OF OUR CODE
===============================================================================


A. STACK DECLARATION

    stack<char> st;

We create a stack of characters.

This stack stores opening brackets that have not yet been matched.

We use char because each parenthesis is a single character.


B. INPUT LENGTH

    int n = s.length();

We store the length of the input string.

This allows us to traverse the string using an indexed for loop.


C. TRAVERSAL LOOP

    for (int i = 0; i < n; i++)

We traverse the entire string from left to right.

Each character is processed exactly once.


D. EMPTY STACK CONDITION

    if (st.empty()) {
        st.push(s[i]);
    }

If the stack is empty, we push the incoming character.

This includes the possibility of an unmatched closing bracket.

Such a bracket remains in the stack and causes the final validation
to fail unless it is somehow matched.

Under this problem's matching rules, a closing bracket cannot
match an opening bracket that comes after it.


E. MISMATCH CONDITION

    else if ((s[i] == ')' && st.top() != '(') ||
             (s[i] == ']' && st.top() != '[') ||
             (s[i] == '}' && st.top() != '{')) {

        return false;
    }

This condition checks whether the incoming closing bracket
does not match the stack top.

If any mismatch occurs, we immediately return false.

There is no reason to continue processing because the string
is already invalid.


F. MATCHING CONDITION

    else if ((s[i] == ')' && st.top() == '(') ||
             (s[i] == ']' && st.top() == '[') ||
             (s[i] == '}' && st.top() == '{')) {

        st.pop();
    }

This condition checks whether the incoming closing bracket
matches the opening bracket at the top of the stack.

If they match, we pop the opening bracket.

This means that the pair has been successfully matched.


G. ELSE CONDITION

    else {
        st.push(s[i]);
    }

If none of the previous conditions is satisfied, the incoming
character is an opening bracket.

Therefore, we push it into the stack.

This allows us to remember it until its corresponding closing
bracket appears.


H. FINAL STACK CHECK

    if (st.empty()) {
        return true;
    }

    else {
        return false;
    }

After processing the entire string, we check whether the stack
is empty.

If it is empty, every opening bracket has been successfully matched.

If it is not empty, one or more opening brackets remain unmatched.

Therefore:

    Empty stack     -> Valid
    Non-empty stack -> Invalid


I. SIMPLER RETURN STATEMENT

The final condition can also be written as:

    return st.empty();

This works because the empty() function already returns a Boolean.

Our original if-else version is also perfectly valid and readable.


===============================================================================
14. TIME COMPLEXITY ANALYSIS
===============================================================================

Let n represent the length of the input string.

We traverse the input string exactly once:

    for (int i = 0; i < n; i++)

This loop executes n times.

Inside the loop, we perform:

- Stack empty checks.
- Character comparisons.
- Stack push operations.
- Stack pop operations.
- Conditional checks.

The important point is that every character is pushed onto the stack
at most once and popped at most once.

Therefore, the total number of stack operations is proportional to n.

Each stack operation takes O(1) time.

Thus, the total time complexity is:

    O(n)


===============================================================================
15. SPACE COMPLEXITY ANALYSIS
===============================================================================

We use:

    stack<char> st;

In the worst case, the input may contain only opening brackets.

For example:

    s = "((((((("

In this situation, every character is pushed into the stack.

Therefore, the stack can contain n elements.

The stack requires O(n) space.

We also use:

    int n;

This requires O(1) space.

There is no additional output string or another data structure.

Therefore, the auxiliary space complexity is:

    O(n)


FINAL COMPLEXITIES:

    Time Complexity  : O(n)
    Space Complexity : O(n)


===============================================================================
16. EDGE CASES
===============================================================================


CASE 1: EMPTY STRING

Input:

    s = ""

The stack remains empty.

Output:

    true


CASE 2: SINGLE VALID PAIR

Input:

    s = "()"

The opening and closing brackets match.

Output:

    true


CASE 3: SINGLE UNMATCHED CLOSING BRACKET

Input:

    s = ")"

The closing bracket is pushed into the empty stack.

It remains unmatched.

Output:

    false


CASE 4: SINGLE UNMATCHED OPENING BRACKET

Input:

    s = "("

The opening bracket remains in the stack.

Output:

    false


CASE 5: WRONG BRACKET TYPE

Input:

    s = "(]"

The opening round bracket does not match the closing square bracket.

Output:

    false


CASE 6: CORRECTLY NESTED BRACKETS

Input:

    s = "([])"

All brackets are matched in the correct order.

Output:

    true


CASE 7: INCORRECT NESTING ORDER

Input:

    s = "([)]"

The square bracket is not closed before the round bracket.

Output:

    false


CASE 8: MULTIPLE VALID PAIRS

Input:

    s = "()[]{}"

All pairs are independently matched.

Output:

    true


CASE 9: EXTRA CLOSING BRACKET

Input:

    s = "(()))"

An extra closing bracket remains unmatched.

Output:

    false


CASE 10: MULTIPLE UNCLOSED OPENING BRACKETS

Input:

    s = "((["

The stack remains non-empty after processing the string.

Output:

    false


===============================================================================
17. COMMON MISTAKES AND IMPORTANT LESSONS
===============================================================================


MISTAKE 1: USING THREE SEPARATE DEPTH VARIABLES

Three counters can track the number of unmatched brackets of each
type, but they cannot track their exact order.

Example:

    "([)]"

All counters can return to zero even though the string is invalid.

LESSON:

When order matters, a stack may be necessary.


MISTAKE 2: CHECKING ONLY THE NUMBER OF OPENING AND CLOSING BRACKETS

Equal numbers of opening and closing brackets do not guarantee
valid parentheses.

Example:

    "([)]"

The counts are equal, but the order is incorrect.

LESSON:

Correct matching order is just as important as matching counts.


MISTAKE 3: ACCESSING TOP OF AN EMPTY STACK

Calling:

    st.top();

when the stack is empty causes undefined behavior.

Similarly:

    st.pop();

on an empty stack is invalid.

LESSON:

Always ensure the stack contains an element before accessing
its top or removing it.


MISTAKE 4: RETURNING TRUE IMMEDIATELY WHEN THE STACK BECOMES EMPTY

The stack may become empty in the middle of the input.

However, more characters may still remain.

LESSON:

Continue processing the entire string.

Only determine the final result after all characters have been
processed, unless an invalid condition is detected earlier.


MISTAKE 5: IGNORING THE TOP ELEMENT

A closing bracket must match the most recently encountered
unmatched opening bracket.

It is not enough to find a matching opening bracket somewhere
inside the stack.

LESSON:

Always compare the incoming closing bracket with the stack top.


===============================================================================
18. IMPORTANT DSA CONCEPTS LEARNED
===============================================================================

This problem strengthened several important concepts.


1. STACK DATA STRUCTURE

We learned how to use:

    stack<char> st;

2. PUSH OPERATION

    st.push(s[i]);

Adds an element to the top of the stack.

3. TOP OPERATION

    st.top();

Accesses the most recently inserted element.

4. POP OPERATION

    st.pop();

Removes the top element.

5. EMPTY OPERATION

    st.empty();

Checks whether the stack contains any elements.

6. LIFO PRINCIPLE

Last In, First Out.

The most recently inserted opening bracket must be matched first.

7. CONDITIONAL MATCHING

We learned how to compare different opening and closing bracket types.

8. EARLY TERMINATION

When a mismatch is detected, we immediately return false instead
of processing unnecessary remaining characters.

9. EDGE-CASE HANDLING

We learned to consider empty stacks, unmatched brackets,
wrong bracket types, and incorrect nesting order.


===============================================================================
19. INTERVIEW EXPLANATION
===============================================================================

If an interviewer asks you to explain your approach, you can say:

"I will use a stack because we need to maintain the order of
opening parentheses.

The stack follows the Last In, First Out principle, which is
exactly what this problem requires.

I will traverse the string from left to right.

Whenever I encounter an opening bracket, I push it into the stack.

Whenever I encounter a closing bracket, I check whether the stack
is empty. If it is empty, there is no opening bracket available
to match it, so the string is invalid.

Otherwise, I compare the incoming closing bracket with the top
element of the stack.

If they match, I pop the top element.

If they do not match, I immediately return false.

After processing the entire string, I check whether the stack
is empty.

If it is empty, all opening brackets have been successfully
matched, and the string is valid.

Otherwise, the string is invalid.

The time complexity is O(n), and the space complexity is O(n)."


===============================================================================
20. FINAL REVISION NOTES
===============================================================================

PROBLEM:

    LeetCode #20 - Valid Parentheses

CORE CONCEPT:

    Stack / LIFO

DATA STRUCTURE:

    stack<char>

OPENING BRACKETS:

    '('
    '{'
    '['

CLOSING BRACKETS:

    ')'
    '}'
    ']'

MATCHING PAIRS:

    '(' -> ')'
    '{' -> '}'
    '[' -> ']'

MAIN OPERATIONS:

    push()
    top()
    pop()
    empty()

ALGORITHM:

    1. Create an empty stack.
    2. Traverse the input string.
    3. Push opening brackets.
    4. For closing brackets, verify the stack top.
    5. Return false if a mismatch occurs.
    6. Pop when a matching pair is found.
    7. After traversal, check whether the stack is empty.

TIME COMPLEXITY:

    O(n)

SPACE COMPLEXITY:

    O(n)


===============================================================================
21. FINAL TAKEAWAY
===============================================================================

The most important lesson from this problem is understanding WHY
we need a stack.

A counter-based approach can track the number of opening and closing
brackets, but it cannot remember their exact order.

A stack solves this problem because it remembers the most recently
encountered unmatched opening bracket.

Whenever a closing bracket arrives, we compare it with the top
of the stack.

If they match, we remove the opening bracket.

If they do not match, the string is invalid.

At the end, an empty stack means that every opening bracket has
been successfully matched.

THE KEY INTERVIEW INSIGHT:

Whenever a problem requires matching the most recently encountered
unmatched opening element, think about the STACK data structure.


===============================================================================
                     END OF PROBLEM DOCUMENTATION
===============================================================================
*/