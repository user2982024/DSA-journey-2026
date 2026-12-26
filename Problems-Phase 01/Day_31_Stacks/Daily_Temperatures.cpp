
/*
===============================================================================
                    DSA DAY 31 — LEETCODE #739
                         DAILY TEMPERATURES
===============================================================================

Problem:
--------
Given an array of daily temperatures, return an array answer such that:

answer[i] = the number of days you have to wait after day i to get a
            warmer temperature.

If there is no future day with a warmer temperature, answer[i] = 0.

Example:
--------
Input:
temperatures = [73,74,75,71,69,72,76,73]

Output:
[1,1,4,2,1,1,0,0]

Explanation:
- Day 0: 74 is warmer than 73. Wait 1 day.
- Day 1: 75 is warmer than 74. Wait 1 day.
- Day 2: 76 is warmer than 75. Wait 4 days.
- Day 3: 72 is warmer than 71. Wait 2 days.
- Day 4: 72 is warmer than 69. Wait 1 day.
- Day 5: 76 is warmer than 72. Wait 1 day.
- Day 6: No warmer future temperature. Answer = 0.
- Day 7: No warmer future temperature. Answer = 0.


===============================================================================
1. UNDERSTANDING THE PROBLEM
===============================================================================

The task is to find the NEXT GREATER ELEMENT for every temperature.

However, the question does not simply ask us to find the next greater
temperature. It asks us to calculate the DISTANCE between the current day
and the day when a warmer temperature occurs.

For example:

temperatures = [73, 74, 75]

For temperature 73:
- The next warmer temperature is 74.
- Its index is 1.
- Current index is 0.
- Waiting days = 1 - 0 = 1.

For temperature 74:
- The next warmer temperature is 75.
- Its index is 2.
- Current index is 1.
- Waiting days = 2 - 1 = 1.

For temperature 75:
- There is no warmer temperature.
- Answer = 0.

This means we need to preserve the INDEX of each temperature.


===============================================================================
2. OUR INITIAL THINKING
===============================================================================

Our first thought was to search for a warmer temperature after each day.

A straightforward approach would be:

1. Start from the current day.
2. Move forward through the array.
3. Find the first temperature greater than the current temperature.
4. Calculate the difference between the two indices.
5. If no warmer temperature exists, store 0.

The problem with this approach:

- We may repeatedly scan the same elements.
- Nested loops can produce O(n^2) time complexity.
- We need a more efficient approach.

We therefore explored the MONOTONIC STACK pattern.


===============================================================================
3. THE IMPORTANT BREAKTHROUGH — WHY STORE INDICES?
===============================================================================

A stack can store either:

1. Actual temperatures.
2. Indices of temperatures.

Initially, it may seem natural to store temperatures.

But consider:

temperatures = [73, 74, 75, 71, 72]

When we encounter 72, we discover that it is warmer than 71.

We must calculate:

Current index - Previous index

Without the previous index, we cannot directly calculate the waiting days.

Therefore, we store indices instead of actual temperature values.

To compare temperatures using stored indices:

temperatures[i] > temperatures[s.top()]

Here:

- i represents the current index.
- s.top() represents a previously unresolved index.
- temperatures[s.top()] gives us the previous temperature.

IMPORTANT:
The stack stores indices, but we use those indices to access the
corresponding temperatures in the original array.


===============================================================================
4. THE MONOTONIC STACK CONCEPT
===============================================================================

We use a MONOTONIC DECREASING STACK.

The stack contains indices of temperatures that have not yet found
a warmer temperature.

As we process the array from left to right:

1. Take the current temperature.
2. Compare it with the temperature at the index on top of the stack.
3. If the current temperature is greater:
   - We have found the next warmer day for that previous index.
   - Calculate the number of days.
   - Store the answer.
   - Remove that index from the stack.
4. Continue resolving previous indices while the condition remains true.
5. Push the current index into the stack.

Why use WHILE instead of IF?

Because one new temperature can be warmer than several previous
unresolved temperatures.

Example:

temperatures = [73, 71, 69, 72]

At index 3, temperature 72 arrives.

Stack before processing 72:

[0, 1, 2]

Corresponding temperatures:

[73, 71, 69]

Now:

72 > 69
- Resolve index 2.
- Waiting days = 3 - 2 = 1.
- Pop index 2.

72 > 71
- Resolve index 1.
- Waiting days = 3 - 1 = 2.
- Pop index 1.

72 > 73 is false.
- Stop resolving.

Finally, push index 3.

This is why we MUST use a while loop.


===============================================================================
5. INITIALIZATION
===============================================================================

stack<int> s;

We create a stack of integers.

IMPORTANT:
The stack stores indices, not temperatures.

int n = temperatures.size();

We store the total number of temperatures.

vector<int> ans(n, 0);

We initialize the answer array with zeros.

Why initialize with zero?

Because if a temperature never gets a warmer future temperature,
its answer must remain 0.

We do not need to manually assign zero to unresolved indices later.

int val = 0;

A temporary variable used to calculate the waiting days.

We could also calculate the difference directly inside the assignment.


===============================================================================
6. ITERATING THROUGH THE ARRAY
===============================================================================

for (int i = 0; i < n; i++)

We process every temperature from left to right.

At each iteration:

- i is the current day.
- temperatures[i] is the current temperature.
- The stack contains previously encountered unresolved indices.


===============================================================================
7. THE MOST IMPORTANT CONDITION
===============================================================================

while (!s.empty() && temperatures[i] > temperatures[s.top()])

Let's understand both conditions.

CONDITION 1:
!s.empty()

We must ensure the stack is not empty before accessing s.top().

CONDITION 2:
temperatures[i] > temperatures[s.top()]

The current temperature must be strictly greater than the temperature
at the index stored at the top of the stack.

If both conditions are true, the current day is the next warmer day
for the index stored at the top.

Why strictly greater?

Because the problem asks for a WARMER temperature.

An equal temperature is not warmer.


===============================================================================
8. CALCULATING THE WAITING DAYS
===============================================================================

val = i - s.top();

Suppose:

Current index = 5
Previous unresolved index = 3

Then:

Waiting days = 5 - 3 = 2

Next:

ans[s.top()] = val;

We store the calculated waiting days at the previous index.

IMPORTANT:
We update the answer of the PREVIOUS index, not the current index.

Why?

Because the current temperature is resolving the previous temperature's
next warmer day.


===============================================================================
9. REMOVING THE RESOLVED INDEX
===============================================================================

s.pop();

After finding the next warmer day for the index at the top,
we remove it from the stack.

That index has now been resolved.

We continue the while loop because the current temperature might also
resolve additional indices.


===============================================================================
10. PUSHING THE CURRENT INDEX
===============================================================================

s.push(i);

After resolving all previous temperatures that are smaller than
the current temperature, we push the current index.

Why?

Because this temperature might need a warmer temperature in the future.

It becomes another unresolved index.

IMPORTANT:
We push the current index AFTER resolving the previous indices.


===============================================================================
11. COMPLETE DRY RUN
===============================================================================

Input:

temperatures = [73, 74, 75, 71, 69, 72, 76, 73]

Initially:

ans = [0, 0, 0, 0, 0, 0, 0, 0]

Stack = []

--------------------------------------------------
INDEX 0 — TEMPERATURE 73
--------------------------------------------------

Stack is empty.

No previous temperature to resolve.

Push index 0.

Stack = [0]

ans = [0, 0, 0, 0, 0, 0, 0, 0]


--------------------------------------------------
INDEX 1 — TEMPERATURE 74
--------------------------------------------------

Compare:

74 > temperatures[0]
74 > 73

TRUE.

Resolve index 0:

ans[0] = 1 - 0 = 1

Pop index 0.

Stack = []

Push index 1.

Stack = [1]

ans = [1, 0, 0, 0, 0, 0, 0, 0]


--------------------------------------------------
INDEX 2 — TEMPERATURE 75
--------------------------------------------------

Compare:

75 > temperatures[1]
75 > 74

TRUE.

Resolve index 1:

ans[1] = 2 - 1 = 1

Pop index 1.

Push index 2.

Stack = [2]

ans = [1, 1, 0, 0, 0, 0, 0, 0]


--------------------------------------------------
INDEX 3 — TEMPERATURE 71
--------------------------------------------------

Compare:

71 > temperatures[2]
71 > 75

FALSE.

Push index 3.

Stack = [2, 3]

ans = [1, 1, 0, 0, 0, 0, 0, 0]


--------------------------------------------------
INDEX 4 — TEMPERATURE 69
--------------------------------------------------

Compare:

69 > temperatures[3]
69 > 71

FALSE.

Push index 4.

Stack = [2, 3, 4]

ans = [1, 1, 0, 0, 0, 0, 0, 0]


--------------------------------------------------
INDEX 5 — TEMPERATURE 72
--------------------------------------------------

This is an important iteration.

Compare:

72 > temperatures[4]
72 > 69

TRUE.

Resolve index 4:

ans[4] = 5 - 4 = 1

Pop index 4.

Stack = [2, 3]

Continue the while loop.

Compare:

72 > temperatures[3]
72 > 71

TRUE.

Resolve index 3:

ans[3] = 5 - 3 = 2

Pop index 3.

Stack = [2]

Continue the while loop.

Compare:

72 > temperatures[2]
72 > 75

FALSE.

Stop the while loop.

Push index 5.

Stack = [2, 5]

ans = [1, 1, 0, 2, 1, 0, 0, 0]

IMPORTANT OBSERVATION:

One temperature (72) resolved TWO previous temperatures (69 and 71).

This demonstrates why the while loop is necessary.


--------------------------------------------------
INDEX 6 — TEMPERATURE 76
--------------------------------------------------

Compare:

76 > temperatures[5]
76 > 72

TRUE.

Resolve index 5:

ans[5] = 6 - 5 = 1

Pop index 5.

Stack = [2]

Continue the while loop.

Compare:

76 > temperatures[2]
76 > 75

TRUE.

Resolve index 2:

ans[2] = 6 - 2 = 4

Pop index 2.

Stack = []

Push index 6.

Stack = [6]

ans = [1, 1, 4, 2, 1, 1, 0, 0]


--------------------------------------------------
INDEX 7 — TEMPERATURE 73
--------------------------------------------------

Compare:

73 > temperatures[6]
73 > 76

FALSE.

Push index 7.

Stack = [6, 7]

Final answer:

[1, 1, 4, 2, 1, 1, 0, 0]


===============================================================================
12. WHY DO WE NOT EMPTY THE STACK AT THE END?
===============================================================================

This is an important detail.

In some monotonic stack problems, we process the remaining stack
after the main loop.

Here, we do not need to do that.

Why?

Because our answer vector was initialized with zeros:

vector<int> ans(n, 0);

Any index that remains in the stack never found a warmer future
temperature.

Its answer correctly remains zero.

For example:

temperatures = [80, 70, 60]

At the end, the stack contains all three indices.

None of them found a warmer future temperature.

The answer remains:

[0, 0, 0]

Therefore, no additional stack processing is required.


===============================================================================
13. FINAL ACCEPTED SOLUTION
===============================================================================

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        stack<int> s;
        int n = temperatures.size();
        vector<int> ans(n, 0);
        int val = 0;

        for (int i = 0; i < n; i ++) {
            while (!s.empty() && temperatures[i] > temperatures[s.top()]) {
                val = i - s.top();
                ans[s.top()] = val;
                s.pop();
            }

            s.push(i);
        }

        return ans;
    }
};


===============================================================================
14. TIME COMPLEXITY ANALYSIS
===============================================================================

Time Complexity: O(n)

Why?

We process every element once.

PUSH:
Every index is pushed into the stack exactly once.

POP:
Every index can be popped at most once.

Although we have a while loop inside a for loop, the total number
of pop operations across the entire algorithm cannot exceed n.

Therefore:

- At most n pushes.
- At most n pops.
- n iterations.

Total time complexity = O(n).


Space Complexity: O(n)

The stack can contain up to n indices in the worst case.

For example:

temperatures = [90, 80, 70, 60, 50]

No warmer temperature arrives, so all indices remain in the stack.

The answer vector also uses O(n) space.

Therefore:

- Auxiliary stack space = O(n).
- Output vector space = O(n).
- Total additional storage including output = O(n).


===============================================================================
15. MISTAKES AND IMPORTANT LESSONS
===============================================================================

LESSON 1 — STORE INDICES, NOT JUST TEMPERATURES

We need the distance between two days.

Therefore, we must preserve positional information.

LESSON 2 — USE WHILE, NOT IF

One current temperature can resolve multiple previous temperatures.

LESSON 3 — UPDATE THE PREVIOUS INDEX

When a warmer temperature arrives, update:

ans[s.top()]

Not:

ans[i]

LESSON 4 — POP AFTER RESOLVING

Once an index has found its next warmer temperature, it no longer
needs to remain in the stack.

LESSON 5 — PUSH THE CURRENT INDEX

The current temperature may need a warmer temperature in the future.

LESSON 6 — REMAINING INDICES GET ZERO

The answer vector is already initialized with zero.

We do not need to process the remaining stack.


===============================================================================
16. INTERVIEW TAKEAWAYS
===============================================================================

This problem teaches an important monotonic stack pattern.

Recognize monotonic stack when a problem asks for:

- Next greater element.
- Next smaller element.
- Previous greater element.
- Previous smaller element.
- Waiting distance until a greater value appears.
- Finding the first qualifying future element.

A useful interview question:

"Why is this O(n) even though there is a while loop inside a for loop?"

Answer:

Every index enters the stack once and leaves the stack at most once.
Therefore, the total number of stack operations is linear.

Another important question:

"Why do we store indices rather than temperatures?"

Answer:

Because we need to calculate the number of days between the current
temperature and the previous unresolved temperature.


===============================================================================
17. DAY 31 LEARNING SUMMARY
===============================================================================

Problem:
LeetCode #739 — Daily Temperatures

Difficulty:
Medium

Pattern:
Monotonic Decreasing Stack

Data Structure:
Stack of indices

Time Complexity:
O(n)

Space Complexity:
O(n)

Key Concept:
The current temperature resolves all previous unresolved temperatures
that are strictly smaller than it.

Most Important Breakthrough:
We do not need to search forward separately for every temperature.
We maintain unresolved indices and resolve them whenever a warmer
temperature arrives.

FINAL LESSON:

Every element is pushed once and popped at most once.

That is the reason this monotonic stack solution achieves O(n)
time complexity instead of O(n^2).


===============================================================================
                         END OF LEARNING RECORD
===============================================================================
*/
