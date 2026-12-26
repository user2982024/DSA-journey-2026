
/*
====================================================================
DSA DAY 31 — PROBLEM SOLVING RECORD
====================================================================

PROBLEM:
LeetCode #496 — Next Greater Element I

DIFFICULTY:
Easy

TOPIC:
Stack | Monotonic Stack | Hash Map | Next Greater Element Pattern

STATUS:
Successfully solved and understood.

====================================================================
1. PROBLEM STATEMENT
====================================================================

We are given two integer arrays:

    nums1
    nums2

nums1 is a subset of nums2.

For every element in nums1, we must find its NEXT GREATER
ELEMENT in nums2.

The next greater element of a number x is the first element
that appears to the RIGHT of x in nums2 and is strictly
GREATER than x.

If no greater element exists, return -1.

IMPORTANT:
We need to find the next greater element, NOT the maximum
element in the entire remaining array.

====================================================================
2. UNDERSTANDING THE PROBLEM
====================================================================

Example:

    nums1 = [4, 1, 2]
    nums2 = [1, 3, 4, 2]

Let's understand each element of nums1.

For 4:
    There is no element greater than 4 to its right.
    Answer = -1

For 1:
    The next element is 3.
    3 is greater than 1.
    Answer = 3

For 2:
    There is no element after 2.
    Answer = -1

Final Output:

    [-1, 3, -1]

IMPORTANT OBSERVATIONS:

1. nums1 contains elements from nums2.
2. We need to find the next greater element in nums2.
3. The answer must follow the original order of nums1.
4. We need an efficient way to remember the next greater
   element associated with each number.

====================================================================
3. INITIAL PROBLEM-SOLVING THOUGHT PROCESS
====================================================================

Initially, we understood the problem as follows:

For every element in nums1:

    1. Find that element in nums2.
    2. Start searching towards its right.
    3. Find the first element greater than it.
    4. If found, store that element.
    5. Otherwise, store -1.

A straightforward brute-force approach would repeatedly
search nums2 for every element in nums1.

This approach can take O(m * n) time, where:

    m = nums1.size()
    n = nums2.size()

We wanted to optimize this process.

====================================================================
4. OPTIMIZED APPROACH
====================================================================

We decided to combine:

    1. Stack
    2. Unordered Map

The stack helps us efficiently identify next greater elements.

The unordered_map stores the relationship:

    Element -> Next Greater Element

For example:

    nextGreater[1] = 3
    nextGreater[3] = 4
    nextGreater[4] = -1
    nextGreater[2] = -1

After constructing this mapping, we can directly retrieve
the answer for every element in nums1.

====================================================================
5. WHY DID WE USE A STACK?
====================================================================

We use a stack to maintain elements whose next greater
element has not yet been found.

We process nums2 from LEFT TO RIGHT.

The stack stores elements in decreasing order from bottom
to top.

Whenever a new element arrives:

    If the incoming element is greater than the stack's top,
    it becomes the next greater element for that stack top.

We continue popping while the incoming element is greater
than the stack's top.

IMPORTANT:

We use a WHILE loop rather than an IF condition.

WHY?

Because one incoming element can be the next greater
element for multiple previous elements.

Example:

    nums2 = [1, 3, 4, 2, 6]

When 6 arrives:

    6 > 2
    6 > 4

Both 2 and 4 have found their next greater element.

Therefore, we must keep popping until the stack is empty
or its top is greater than or equal to the incoming element.

====================================================================
6. STEP-BY-STEP DRY RUN
====================================================================

Consider:

    nums2 = [1, 3, 4, 2, 6]

Initially:

    stack = []
    nextGreater = {}

------------------------------------------------------------
ITERATION 1:
Current element = 1

Stack is empty.

Push 1.

    Stack = [1]

No mapping is created yet.

------------------------------------------------------------
ITERATION 2:
Current element = 3

Check:

    3 > stack.top()
    3 > 1

TRUE.

Therefore:

    nextGreater[1] = 3

Pop 1.

Push 3.

    Stack = [3]

Current mapping:

    1 -> 3

------------------------------------------------------------
ITERATION 3:
Current element = 4

Check:

    4 > 3

TRUE.

Therefore:

    nextGreater[3] = 4

Pop 3.

Push 4.

    Stack = [4]

Current mapping:

    1 -> 3
    3 -> 4

------------------------------------------------------------
ITERATION 4:
Current element = 2

Check:

    2 > 4

FALSE.

Therefore, 4 remains in the stack.

Push 2.

    Stack = [4, 2]

The stack is decreasing from bottom to top.

------------------------------------------------------------
ITERATION 5:
Current element = 6

Check:

    6 > 2

TRUE.

Therefore:

    nextGreater[2] = 6

Pop 2.

Now check again:

    6 > 4

TRUE.

Therefore:

    nextGreater[4] = 6

Pop 4.

Stack is now empty.

Push 6.

    Stack = [6]

Current mapping:

    1 -> 3
    3 -> 4
    4 -> 6
    2 -> 6

------------------------------------------------------------
AFTER PROCESSING THE ENTIRE ARRAY
------------------------------------------------------------

The remaining stack contains:

    [6]

There is no future element greater than 6.

Therefore:

    nextGreater[6] = -1

Final mapping:

    1 -> 3
    3 -> 4
    4 -> 6
    2 -> 6
    6 -> -1

====================================================================
7. HOW WE HANDLE REMAINING STACK ELEMENTS
====================================================================

After processing nums2, some elements might still remain
in the stack.

These elements never encountered a greater element to
their right.

Therefore, their next greater element is -1.

We handle this using:

    while (!s.empty()) {
        nextGreater[s.top()] = -1;
        s.pop();
    }

This is an important part of the algorithm.

====================================================================
8. BUILDING THE ANSWER
====================================================================

Once the next greater mapping is complete, we iterate
through nums1.

For each element:

    ans.push_back(nextGreater[nums1[i]]);

This retrieves the corresponding next greater element
in average O(1) time.

====================================================================
9. FINAL ACCEPTED IMPLEMENTATION
====================================================================

#include <vector>
#include <stack>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1,
                                   vector<int>& nums2) {

        unordered_map<int, int> nextGreater;
        stack<int> s;
        vector<int> ans;

        int m = nums1.size();
        int n = nums2.size();

        // Process nums2 from left to right.
        for (int j = 0; j < n; j++) {

            // Resolve all previous elements smaller than
            // the current element.
            while (!s.empty() && nums2[j] > s.top()) {

                nextGreater[s.top()] = nums2[j];

                s.pop();
            }

            // Current element is waiting for its
            // own next greater element.
            s.push(nums2[j]);
        }

        // Remaining elements have no next greater element.
        while (!s.empty()) {

            nextGreater[s.top()] = -1;

            s.pop();
        }

        // Construct the answer in nums1's original order.
        for (int i = 0; i < m; i++) {

            ans.push_back(nextGreater[nums1[i]]);
        }

        return ans;
    }
};

====================================================================
10. TIME COMPLEXITY ANALYSIS
====================================================================

Let:

    n = nums2.size()
    m = nums1.size()

FIRST LOOP:

    for (int j = 0; j < n; j++)

Every element is pushed into the stack exactly once.

Every element is popped at most once.

Although there is a nested while loop, the total number
of stack operations across the entire loop is O(n).

Therefore:

    O(n)

SECOND LOOP:

    Processes any remaining stack elements.

Each remaining element is popped exactly once.

Therefore:

    O(n)

THIRD LOOP:

    Retrieves the mapped answer for each nums1 element.

Average unordered_map lookup complexity is O(1).

There are m lookups.

Therefore:

    O(m)

TOTAL TIME COMPLEXITY:

    O(n) + O(n) + O(m)

    O(n + m)

IMPORTANT:

unordered_map provides average O(1) operations.
Its worst-case lookup complexity is not guaranteed
to be O(1).

====================================================================
11. SPACE COMPLEXITY ANALYSIS
====================================================================

STACK:

    At most n elements can be stored.

    O(n)

UNORDERED MAP:

    At most n key-value pairs can be stored.

    O(n)

ANSWER VECTOR:

    Contains m elements.

    O(m)

TOTAL AUXILIARY SPACE:

    O(n)

INCLUDING THE OUTPUT VECTOR:

    O(n + m)

====================================================================
12. IMPORTANT LESSONS LEARNED
====================================================================

1. A monotonic stack can efficiently solve Next Greater
   Element problems.

2. The WHILE loop is essential because one incoming
   element can resolve multiple previous elements.

3. The stack maintains unresolved elements.

4. The unordered_map stores the relationship between
   each element and its next greater element.

5. Remaining stack elements must receive -1.

6. We construct the mapping first and then use nums1
   to generate the final answer in the correct order.

7. A nested while loop does not automatically mean O(n^2).
   Here, each element enters and leaves the stack at most
   once, resulting in O(n) processing.

====================================================================
13. INTERVIEW TAKEAWAYS
====================================================================

IMPORTANT PATTERN:

    Next Greater Element + Monotonic Stack

WHEN SHOULD WE THINK ABOUT THIS PATTERN?

When a problem asks us to find:

    - Next greater element.
    - Next smaller element.
    - Previous greater element.
    - Previous smaller element.
    - Nearest element satisfying a comparison condition.

ASK YOURSELF:

    Can I maintain unresolved elements in a stack?

    Can an incoming element resolve multiple previous
    elements?

    Can I process each element only once?

If yes, a monotonic stack may provide an efficient solution.

====================================================================
14. FINAL REFLECTION
====================================================================

This problem introduced us to the monotonic stack pattern.

We learned how to:

    - Maintain decreasing order in a stack.
    - Resolve multiple previous elements.
    - Use a hash map to store next greater relationships.
    - Handle elements that never find a greater element.
    - Optimize repeated searching.

FINAL RESULT:

    Successfully solved LeetCode #496.

    Time Complexity: O(n + m) average
    Auxiliary Space: O(n)

====================================================================
END OF PROBLEM RECORD
====================================================================
*/
