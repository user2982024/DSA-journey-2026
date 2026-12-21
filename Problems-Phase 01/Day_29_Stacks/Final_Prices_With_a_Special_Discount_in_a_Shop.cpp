```cpp
/*
===============================================================================
       LEETCODE 1475 - FINAL PRICES WITH A SPECIAL DISCOUNT IN A SHOP
===============================================================================

Problem Link:
https://leetcode.com/problems/final-prices-with-a-special-discount-in-a-shop/

Difficulty: Easy
Topics: Array, Stack, Monotonic Stack
Language: C++

-------------------------------------------------------------------------------
1. PROBLEM STATEMENT
-------------------------------------------------------------------------------

You are given an integer array prices where prices[i] represents the price
of the ith item in a shop.

There is a special discount for items in the shop.

If you buy the ith item, you will receive a discount equivalent to the
price of the first item j that satisfies:

    j > i

    prices[j] <= prices[i]

In other words, the discount is the price of the first item to the RIGHT
of the current item whose price is less than or equal to the current price.

If no such item exists, you do not receive any discount.

Return an array answer where:

    answer[i] = prices[i] - prices[j]

If no discount is available:

    answer[i] = prices[i]


-------------------------------------------------------------------------------
2. EXAMPLES
-------------------------------------------------------------------------------

Example 1:

Input:

    prices = [8, 4, 6, 2, 3]

Output:

    [4, 2, 4, 2, 3]


Explanation:

For item at index 0:

    Current price = 8

    First price to the right that is <= 8 is 4.

    Final price = 8 - 4 = 4


For item at index 1:

    Current price = 4

    First price to the right that is <= 4 is 2.

    Final price = 4 - 2 = 2


For item at index 2:

    Current price = 6

    First price to the right that is <= 6 is 2.

    Final price = 6 - 2 = 4


For item at index 3:

    Current price = 2

    The next price is 3.

    Since 3 is greater than 2, no discount is available.

    Final price = 2


For item at index 4:

    There is no item to its right.

    Final price = 3


Final Answer:

    [4, 2, 4, 2, 3]


Example 2:

Input:

    prices = [1, 2, 3, 4, 5]

Output:

    [1, 2, 3, 4, 5]


Explanation:

Every item to the right has a greater price than the current item.

Therefore, no item receives a discount.


Example 3:

Input:

    prices = [10, 1, 1, 6]

Output:

    [9, 0, 1, 6]


Explanation:

Index 0:

    10 - 1 = 9

Index 1:

    The first price to the right that is <= 1 is 1.

    1 - 1 = 0

Index 2:

    The next price is 6, which is greater than 1.

    No discount.

Index 3:

    No item exists to the right.

    No discount.


-------------------------------------------------------------------------------
3. UNDERSTANDING THE PROBLEM
-------------------------------------------------------------------------------

The main objective is to find the FIRST element to the right of every
element that is smaller than or equal to the current element.

This is important:

We are not looking for the smallest element to the right.

We are looking for the FIRST element to the right that satisfies:

    prices[j] <= prices[i]


For example:

    prices = [8, 6, 4, 2, 3]

For the element 8:

    Elements to the right = [6, 4, 2, 3]

    The first element satisfying the condition is 6.

    Discount = 6

    Final price = 8 - 6 = 2


For the element 6:

    Elements to the right = [4, 2, 3]

    The first element satisfying the condition is 4.

    Final price = 6 - 4 = 2


For the element 4:

    Elements to the right = [2, 3]

    The first element satisfying the condition is 2.

    Final price = 4 - 2 = 2


For the element 2:

    Elements to the right = [3]

    3 is greater than 2.

    No discount.


For the element 3:

    No elements exist to its right.

    No discount.


Final Answer:

    [2, 2, 2, 2, 3]


-------------------------------------------------------------------------------
4. BRUTE FORCE APPROACH
-------------------------------------------------------------------------------

Before understanding the stack solution, let's understand the straightforward
approach.

For every element:

1. Traverse all elements to its right.
2. Find the first element that is smaller than or equal to the current element.
3. Subtract that element from the current price.
4. If no such element exists, keep the original price.

PSEUDOCODE:

    for (int i = 0; i < n; i++) {

        answer[i] = prices[i];

        for (int j = i + 1; j < n; j++) {

            if (prices[j] <= prices[i]) {

                answer[i] = prices[i] - prices[j];

                break;
            }
        }
    }


TIME COMPLEXITY:

    O(n^2)

In the worst case, for each element, we may have to traverse almost
the entire remaining array.

SPACE COMPLEXITY:

    O(n) for the answer array.

This approach is easy to understand but can be optimized.

We can solve the problem in O(n) time using a MONOTONIC STACK.


-------------------------------------------------------------------------------
5. WHAT IS A MONOTONIC STACK?
-------------------------------------------------------------------------------

A monotonic stack is a stack in which elements are maintained in a
specific increasing or decreasing order.

There are two common types:

1. Monotonic Increasing Stack
2. Monotonic Decreasing Stack


MONOTONIC INCREASING STACK:

Elements are maintained in increasing order from bottom to top.

Example:

    Bottom -> [2, 4, 6, 8] <- Top


MONOTONIC DECREASING STACK:

Elements are maintained in decreasing order from bottom to top.

Example:

    Bottom -> [8, 6, 4, 2] <- Top


In this problem, we process the array from RIGHT TO LEFT.

We maintain a stack that helps us find the first smaller-or-equal element
to the right of the current element.

We remove elements from the stack that cannot be useful as a discount
candidate for the current element.

IMPORTANT:

We push the ORIGINAL prices into the stack, not the discounted prices.

The stack represents candidate prices from the original input array.


-------------------------------------------------------------------------------
6. WHY DO WE TRAVERSE FROM RIGHT TO LEFT?
-------------------------------------------------------------------------------

The problem asks us to find an element to the RIGHT of every current element.

If we traverse from left to right, we would need to maintain unresolved
elements and later determine which current element provides their discount.

Instead, we can traverse from right to left.

This gives us an advantage:

When we reach index i, all elements to its right have already been processed.

The stack contains useful candidates from the right side.

Therefore, we can determine the discount for the current element immediately.

Example:

    prices = [8, 4, 6, 2, 3]

Traversal order:

    3 -> 2 -> 6 -> 4 -> 8

At each position, the stack helps us find the nearest valid discount.


-------------------------------------------------------------------------------
7. APPROACH - RIGHT-TO-LEFT MONOTONIC STACK
-------------------------------------------------------------------------------

We use two data structures:

    stack<int> s;

    vector<int> ans;


The stack stores candidate prices.

The answer vector stores the final discounted prices.

We also calculate:

    int n = prices.size();


Now traverse the array from right to left:

    for (int i = n - 1; i >= 0; i--)


For every current price, there are three main situations.


CASE 1: STACK IS EMPTY

Condition:

    if (s.empty())

If the stack is empty, no valid discount candidate exists among the
previously processed elements.

Therefore:

1. Push the current original price into the stack.
2. Add the original price to the answer.

Code:

    if (s.empty()) {
        s.push(prices[i]);
        ans.push_back(s.top());
    }


CASE 2: STACK TOP IS GREATER THAN THE CURRENT PRICE

Condition:

    else if (s.top() > prices[i])


The top element is greater than the current price.

It cannot be a valid discount because the discount must be less than
or equal to the current price.

But there may be another useful candidate below it.

Therefore, we remove all elements that are greater than the current price.

Code:

    while (!s.empty() && !(s.top() <= prices[i])) {
        s.pop();
    }


The condition:

    !(s.top() <= prices[i])

is logically equivalent to:

    s.top() > prices[i]


After removing all greater elements, two possibilities exist.


SUBCASE 2A: STACK BECOMES EMPTY

If all candidates were greater than the current price, no discount
candidate remains.

Therefore:

1. Push the current price.
2. Add the original price to the answer.

Code:

    if (s.empty()) {
        s.push(prices[i]);
        ans.push_back(s.top());
    }


SUBCASE 2B: STACK IS NOT EMPTY

If the stack is not empty, its top is now smaller than or equal to
the current price.

Therefore, it is a valid discount candidate.

Calculate:

    prices[i] - s.top()

Add this discounted price to the answer.

Then push the current ORIGINAL price into the stack.

Code:

    else {
        ans.push_back(prices[i] - s.top());
        s.push(prices[i]);
    }


CASE 3: STACK TOP IS LESS THAN OR EQUAL TO THE CURRENT PRICE

Condition:

    else if (s.top() <= prices[i])


In this situation, the stack's top is already a valid discount candidate.

We do not need to remove anything.

Calculate:

    prices[i] - s.top()

Add the discounted price to the answer.

Then push the current original price.

Code:

    else if (s.top() <= prices[i]) {
        ans.push_back(prices[i] - s.top());
        s.push(prices[i]);
    }


FINAL PROCESSING:

Because we process the input from right to left, the answer elements
are inserted into the answer vector in reverse order.

Therefore, reverse the answer:

    reverse(ans.begin(), ans.end());

Finally:

    return ans;


-------------------------------------------------------------------------------
8. COMPLETE C++ IMPLEMENTATION
-------------------------------------------------------------------------------

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> finalPrices(vector<int>& prices) {
        stack<int> s;
        vector<int> ans;
        int n = prices.size();

        for (int i = n - 1; i >= 0; i --) {
            if (s.empty()) {
                s.push(prices[i]);
                ans.push_back(s.top());
            }

            else if (s.top() > prices[i]) {
                while (!s.empty() && !(s.top() <= prices[i])) {
                    s.pop();
                }

                if (s.empty()) {
                    s.push(prices[i]);
                    ans.push_back(s.top());
                }

                else {
                    ans.push_back(prices[i] - s.top());
                    s.push(prices[i]);
                }
            }

            else if (s.top() <= prices[i]) {
                ans.push_back(prices[i] - s.top());
                s.push(prices[i]);
            }
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};


-------------------------------------------------------------------------------
9. DETAILED DRY RUN - EXAMPLE 1
-------------------------------------------------------------------------------

Input:

    prices = [8, 4, 6, 2, 3]

Initially:

    Stack = []

    Answer = []


ITERATION 1:

    i = 4

    Current price = prices[4] = 3

    Stack is empty.

    Therefore, no discount candidate exists.

    Push 3 into the stack.

    Add 3 to the answer.

    Stack:  [3]

    Answer: [3]


ITERATION 2:

    i = 3

    Current price = prices[3] = 2

    Stack top = 3

    Compare:

        3 > 2

    The top element cannot be a valid discount.

    Execute the while loop:

        3 > 2

    Pop 3.

    Stack becomes empty.

    No valid discount candidate exists.

    Push 2 into the stack.

    Add 2 to the answer.

    Stack:  [2]

    Answer: [3, 2]


ITERATION 3:

    i = 2

    Current price = prices[2] = 6

    Stack top = 2

    Compare:

        2 <= 6

    The top element is a valid discount candidate.

    Calculate:

        6 - 2 = 4

    Add 4 to the answer.

    Push the original price 6 into the stack.

    Stack:  [2, 6]

    Answer: [3, 2, 4]


ITERATION 4:

    i = 1

    Current price = prices[1] = 4

    Stack top = 6

    Compare:

        6 > 4

    The top element cannot be a valid discount candidate.

    Execute the while loop:

        6 > 4

    Pop 6.

    Stack becomes:

        [2]

    Now check the new top:

        2 <= 4

    A valid discount candidate exists.

    Calculate:

        4 - 2 = 2

    Add 2 to the answer.

    Push the original price 4.

    Stack:  [2, 4]

    Answer: [3, 2, 4, 2]


ITERATION 5:

    i = 0

    Current price = prices[0] = 8

    Stack top = 4

    Compare:

        4 <= 8

    The top element is already a valid discount candidate.

    Calculate:

        8 - 4 = 4

    Add 4 to the answer.

    Push the original price 8.

    Stack:  [2, 4, 8]

    Answer: [3, 2, 4, 2, 4]


FINAL STACK:

    [2, 4, 8]


ANSWER BEFORE REVERSING:

    [3, 2, 4, 2, 4]


REVERSE THE ANSWER:

    [4, 2, 4, 2, 3]


FINAL OUTPUT:

    [4, 2, 4, 2, 3]


-------------------------------------------------------------------------------
10. DRY RUN TABLE
-------------------------------------------------------------------------------

Input:

    prices = [8, 4, 6, 2, 3]


    Index   Price   Stack Operation       Answer       Stack

      4       3     Empty: push 3           3           [3]

      3       2     Pop 3, push 2           2           [2]

      2       6     Discount = 2            4           [2, 6]

      1       4     Pop 6, discount = 2     2           [2, 4]

      0       8     Discount = 4            4           [2, 4, 8]


Answer before reversing:

    [3, 2, 4, 2, 4]


Answer after reversing:

    [4, 2, 4, 2, 3]


-------------------------------------------------------------------------------
11. WHY DO WE PUSH THE ORIGINAL PRICE?
-------------------------------------------------------------------------------

This is one of the most important concepts in this problem.

After calculating a discounted price, we must push the ORIGINAL price
into the stack.

For example:

    prices = [8, 4, 6, 2, 3]

At index 2:

    Current price = 6

    Discount = 2

    Final price = 6 - 2 = 4

We add 4 to the answer.

But we push:

    6

NOT:

    4


Why?

Because the stack is used to find discount candidates from the ORIGINAL
prices array.

The discount for another item must be based on the original price of
the item to its right, not its already discounted final price.

If we pushed the discounted price, we would change the meaning of the
problem and could calculate incorrect discounts.

Therefore:

    Answer stores discounted prices.

    Stack stores original candidate prices.


-------------------------------------------------------------------------------
12. WHY DO WE REMOVE ELEMENTS GREATER THAN THE CURRENT PRICE?
-------------------------------------------------------------------------------

Consider:

    prices = [8, 4, 6, 2, 3]

When processing price 4:

The stack is:

    [2, 6]

The top is 6.

But:

    6 > 4

Therefore, 6 cannot provide a discount to 4.

We remove it.

Now the stack becomes:

    [2]

The new top is 2.

Since:

    2 <= 4

It is a valid discount candidate.

We use 2 as the discount.

Important:

The element 6 was removed because it could not be a valid discount
for the current price or any future element to the left that is
smaller than or equal to the current price.

This is why removing such elements is safe.

-------------------------------------------------------------------------------
13. WHY DOES THIS ALGORITHM TAKE O(n) TIME?
-------------------------------------------------------------------------------

At first glance, the algorithm contains a nested loop:

    for (int i = n - 1; i >= 0; i --) {

        while (!s.empty() && ...) {
            s.pop();
        }

    }

A common question is:

Doesn't this mean O(n^2)?

No.

We use AMORTIZED ANALYSIS to understand the actual complexity.

Consider the operations:

1. Every original price is pushed onto the stack exactly once.

2. Every price can be popped from the stack at most once.

3. Once an element is popped, it never returns to the stack.

Therefore:

    Maximum number of push operations = n

    Maximum number of pop operations = n

Total stack operations:

    O(n) + O(n) = O(n)


The outer loop also processes n elements:

    O(n)


Reversing the answer takes:

    O(n)


TOTAL TIME COMPLEXITY:

    O(n)


-------------------------------------------------------------------------------
14. SPACE COMPLEXITY ANALYSIS
-------------------------------------------------------------------------------

We use two additional data structures.

A. STACK

In the worst case, every element can remain in the stack.

For example:

    prices = [1, 2, 3, 4, 5]

The stack may contain all n elements.

    O(n)


B. ANSWER VECTOR

The answer contains exactly n final prices.

    O(n)


TOTAL AUXILIARY SPACE:

    O(n) + O(n) = O(n)


FINAL SPACE COMPLEXITY:

    O(n)


Note:

The input array is not counted as auxiliary space.

The stack and answer vector are additional memory used by our algorithm.


-------------------------------------------------------------------------------
15. IMPORTANT EDGE CASES
-------------------------------------------------------------------------------

CASE 1: SINGLE ELEMENT

Input:

    prices = [10]

Output:

    [10]

Explanation:

There is no element to the right, so no discount exists.


CASE 2: STRICTLY INCREASING ARRAY

Input:

    prices = [1, 2, 3, 4, 5]

Output:

    [1, 2, 3, 4, 5]

Explanation:

Every element to the right is greater than the current element.

No discounts are available.


CASE 3: STRICTLY DECREASING ARRAY

Input:

    prices = [5, 4, 3, 2, 1]

Output:

    [1, 1, 1, 1, 1]

Explanation:

Every element except the last receives a discount from the immediately
following smaller element.

For example:

    5 - 4 = 1

    4 - 3 = 1

    3 - 2 = 1

    2 - 1 = 1


CASE 4: ALL ELEMENTS ARE EQUAL

Input:

    prices = [5, 5, 5, 5]

Output:

    [0, 0, 0, 5]

Explanation:

Each element except the last receives a discount of 5 from the next
element.

    5 - 5 = 0


CASE 5: NO DISCOUNT FOR THE FIRST ELEMENT

Input:

    prices = [1, 5, 6, 7]

Output:

    [1, 5, 6, 7]

Explanation:

There is no element to the right of 1 that is less than or equal to 1.

No discount is available for any element.


CASE 6: DISCOUNT IS NOT THE SMALLEST ELEMENT

Input:

    prices = [8, 6, 4, 2, 3]

Output:

    [2, 2, 2, 2, 3]

Explanation:

For price 8, the first valid discount is 6, not 2.

The algorithm must select the FIRST valid element to the right.


-------------------------------------------------------------------------------
16. COMMON MISTAKES TO AVOID
-------------------------------------------------------------------------------

1. USING THE SMALLEST ELEMENT INSTEAD OF THE FIRST VALID ELEMENT

The problem requires the first element to the right that is <= the current
price.

It does not require the minimum element to the right.

2. PUSHING THE DISCOUNTED PRICE

Always push the original price into the stack.

3. FORGETTING TO REMOVE INVALID CANDIDATES

If the stack top is greater than the current price, it cannot be used
as a discount.

Remove invalid candidates until a valid candidate is found or the stack
becomes empty.

4. USING THE WRONG COMPARISON

The problem says:

    prices[j] <= prices[i]

Therefore, equality is also a valid discount.

Use:

    s.top() <= prices[i]

Not just:

    s.top() < prices[i]

5. FORGETTING TO REVERSE THE ANSWER

Because we traverse from right to left, answer elements are inserted
in reverse order.

Reverse the vector before returning it.

6. THINKING THE WHILE LOOP MAKES THE SOLUTION O(n^2)

Each element can be pushed and popped at most once.

The overall complexity remains O(n).


-------------------------------------------------------------------------------
17. POSSIBLE OPTIMIZATION / CLEANER IMPLEMENTATION
-------------------------------------------------------------------------------

Your original implementation is correct and uses O(n) time and O(n) space.

However, the conditions can be simplified.

We do not need separate branches for:

    s.empty()

    s.top() > prices[i]

    s.top() <= prices[i]


We can first remove every invalid candidate.

Then check whether the stack contains a valid discount.

A cleaner equivalent implementation is:

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> finalPrices(vector<int>& prices) {
        stack<int> st;
        vector<int> ans;

        for (int i = prices.size() - 1; i >= 0; i--) {

            while (!st.empty() && st.top() > prices[i]) {
                st.pop();
            }

            if (st.empty()) {
                ans.push_back(prices[i]);
            }
            else {
                ans.push_back(prices[i] - st.top());
            }

            st.push(prices[i]);
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};

Complexity:

    Time:  O(n)
    Space: O(n)


WHY IS THIS EQUIVALENT?

Your original code first checks whether the stack is empty.

If it is not empty, it either:

1. Removes elements greater than the current price and then checks
   whether a valid candidate remains.

OR

2. Directly uses the top if it is already <= the current price.

The cleaner implementation performs these same operations in a single
sequence:

1. Remove all elements greater than the current price.
2. If the stack is empty, no discount exists.
3. Otherwise, the top is the first valid discount candidate.
4. Push the original current price.

Both implementations follow the same algorithm.


-------------------------------------------------------------------------------
18. INTERVIEW QUESTIONS AND ANSWERS
-------------------------------------------------------------------------------

Q1. Why do we traverse the array from right to left?

ANSWER:

Because we need to find the first valid element to the right of each
current element.

By processing from right to left, the stack already contains useful
candidates from the right side.

This allows us to calculate the discount immediately.


Q2. What does the stack store?

ANSWER:

The stack stores original prices that can serve as discount candidates
for elements to their left.


Q3. Why do we pop elements greater than the current price?

ANSWER:

Because an element greater than the current price cannot satisfy the
discount condition.

It is therefore an invalid candidate and can safely be removed.


Q4. Why do we use <= instead of <?

ANSWER:

Because the problem allows a discount when the next item's price is
equal to the current item's price.

For example:

    5 - 5 = 0


Q5. Why do we push the original price instead of the discounted price?

ANSWER:

Because future discount calculations must use the original prices of
the items, not their already discounted values.


Q6. Why do we reverse the answer?

ANSWER:

Because the array is processed from right to left, so results are
initially inserted into the answer vector in reverse order.


Q7. Why is the time complexity O(n), even with a nested while loop?

ANSWER:

Every element is pushed at most once and popped at most once.

Therefore, the total number of stack operations across the entire
algorithm is O(n).


Q8. What pattern does this problem demonstrate?

ANSWER:

The Monotonic Stack pattern, specifically finding the next smaller
or equal element to the right.


-------------------------------------------------------------------------------
19. FINAL SUMMARY
-------------------------------------------------------------------------------

Problem:
    LeetCode 1475 - Final Prices With a Special Discount in a Shop

Difficulty:
    Easy

Topics:
    Arrays
    Stack
    Monotonic Stack

Approach:
    Traverse the array from right to left using a stack.

Main Objective:
    Find the first element to the right that is smaller than or equal
    to the current element.

Main Logic:

    1. Remove stack elements greater than the current price.

    2. If the stack becomes empty:
       No discount exists.

    3. Otherwise:
       The stack top is the discount.

    4. Calculate the final price.

    5. Push the original current price into the stack.

    6. Reverse the answer before returning it.

Time Complexity:
    O(n)

Space Complexity:
    O(n)

MOST IMPORTANT LEARNING:

    Every element is pushed and popped at most once.

    This is why a solution containing a nested while loop can still
    achieve O(n) time complexity.

===============================================================================
                         END OF SOLUTION
===============================================================================
*/
```
