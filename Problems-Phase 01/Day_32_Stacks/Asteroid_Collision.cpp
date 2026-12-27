/*
===============================================================================
                    LEETCODE #735 — ASTEROID COLLISION
===============================================================================

Difficulty: Medium
Topic: Stack
Pattern: Simulation + Collision Handling + Stack
Language: C++

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

We are given an integer array called asteroids.

Each integer represents an asteroid:

    - The ABSOLUTE VALUE represents its SIZE.
    - A POSITIVE value means the asteroid is moving RIGHT.
    - A NEGATIVE value means the asteroid is moving LEFT.

All asteroids move at the same speed.

When two asteroids moving in opposite directions meet:

    1. The smaller asteroid explodes.
    2. If both have equal sizes, BOTH explode.
    3. Asteroids moving in the same direction never collide.

We need to return the state of the asteroids after all possible collisions.

The relative order of surviving asteroids must remain the same.

IMPORTANT OBSERVATION:

A collision is possible ONLY when:

    - An existing asteroid is moving RIGHT.
    - A new asteroid is moving LEFT.

In terms of signs:

    Previous asteroid > 0
    Current asteroid  < 0

Why?

Because the previous asteroid is moving towards the right,
while the current asteroid is moving towards the left.

They are moving towards each other.

Other combinations cannot collide:

    Positive + Positive = Moving in the same direction.
    Negative + Negative = Moving in the same direction.
    Negative + Positive = Moving away from each other.

This observation is the foundation of our solution.


===============================================================================
2. UNDERSTANDING THE PROBLEM WITH AN EXAMPLE
===============================================================================

Example:

    Input:

        asteroids = [5, 10, -5]

    Explanation:

        5 and 10 are moving right.
        -5 is moving left.

        10 and -5 collide.

        Their sizes are:

            abs(10) = 10
            abs(-5) = 5

        Since 10 is larger, -5 explodes.

        The asteroid 5 does not collide with anything.

    Output:

        [5, 10]


Another example:

    Input:

        asteroids = [8, -8]

    Explanation:

        Both asteroids move towards each other.

        Their sizes are equal:

            abs(8) = 8
            abs(-8) = 8

        Both explode.

    Output:

        []


Another example:

    Input:

        asteroids = [10, 2, -5]

    Explanation:

        First, 2 and -5 collide.

        Since 5 > 2, asteroid 2 explodes.

        Now -5 must be checked against 10.

        10 and -5 collide.

        Since 10 > 5, asteroid -5 explodes.

        10 survives.

    Output:

        [10]


This third example is particularly important.

It demonstrates why a single comparison is insufficient.

An incoming asteroid might destroy multiple previous asteroids before:

    - It gets destroyed.
    - It destroys an asteroid of equal size.
    - Or it survives all collisions.


===============================================================================
3. WHY DID WE CHOOSE A STACK?
===============================================================================

Think about processing the asteroids from LEFT TO RIGHT.

When we encounter a new asteroid, the only previously processed asteroid
that could immediately collide with it is the most recent surviving asteroid.

That is exactly the behaviour of a STACK.

A stack follows:

    LIFO = Last In, First Out

We use:

    stack<int> s;

The stack stores the asteroids that have survived so far.

For every new asteroid:

    1. Inspect the top of the stack.
    2. Determine whether a collision is possible.
    3. Resolve the collision.
    4. If the current asteroid survives, push it.
    5. Continue until all asteroids have been processed.

WHY DOES THE TOP MATTER?

Because the most recent surviving asteroid is the nearest relevant
previous asteroid in the original sequence.

If the current asteroid destroys it, we must check the next asteroid
behind it.

This is why a while loop is necessary.

The stack allows us to remove destroyed asteroids efficiently.


===============================================================================
4. IMPORTANT VARIABLES AND DATA STRUCTURES
===============================================================================

A) stack<int> s;

This stack stores the surviving asteroids.

For example:

    s = [5, 10]

Conceptually:

    Bottom: 5
    Top:    10

The top asteroid is the most recently processed survivor.

We use:

    s.top()  -> Access the top asteroid.
    s.pop()  -> Remove the top asteroid.
    s.push() -> Insert a surviving asteroid.
    s.empty()-> Check whether the stack is empty.


B) vector<int> ans;

This vector stores the final answer.

After processing every asteroid, we transfer the surviving asteroids
from the stack into this vector.

Since a stack returns elements in reverse order, we reverse the vector
before returning it.


C) int n = asteroids.size();

Stores the total number of asteroids.

We use it to iterate through the input array.


D) bool alive = true;

THIS IS ONE OF THE MOST IMPORTANT VARIABLES IN YOUR IMPLEMENTATION.

It represents whether the CURRENT asteroid is still alive.

Initially:

    alive = true;

Because every new asteroid is alive when it enters the collision process.

It can become false in three situations:

    1. The current asteroid is smaller than the stack's top.
    2. The current asteroid has the same size as the stack's top.
    3. The current asteroid destroys some previous asteroids,
       but then encounters a larger asteroid.

If alive becomes false:

    The current asteroid must NOT be pushed into the stack.

This is why we later write:

    if (alive) {
        s.push(asteroids[i]);
    }


===============================================================================
5. COMPLETE APPROACH — STEP BY STEP
===============================================================================

Our solution has three major stages.

STAGE 1: PROCESS EVERY ASTEROID

    for (int i = 0; i < n; i ++)

We visit every asteroid from left to right.

At the beginning of every iteration:

    bool alive = true;

We assume the current asteroid survives unless a collision proves
otherwise.


STAGE 2: CHECK WHETHER A COLLISION IS POSSIBLE

    if (!s.empty() && s.top() > 0 && asteroids[i] < 0)

Let's understand all three conditions.

Condition 1:

    !s.empty()

We must have a previous surviving asteroid to collide with.

If the stack is empty, there is nothing to collide with.

Condition 2:

    s.top() > 0

The previous asteroid must be moving RIGHT.

Condition 3:

    asteroids[i] < 0

The current asteroid must be moving LEFT.

Only when all three conditions are true can a collision occur.

This condition is the heart of the entire problem.


STAGE 3: RESOLVE THE COLLISION

There are three possible size relationships.

CASE 1: BOTH ASTEROIDS HAVE EQUAL SIZE

    if (abs(s.top()) == abs(asteroids[i])) {
        s.pop();
        alive = false;
    }

Example:

    Stack top = 8
    Current   = -8

Both have size 8.

Therefore:

    - Previous asteroid explodes.
    - Current asteroid explodes.

We remove the previous asteroid using:

    s.pop();

And mark the current asteroid as destroyed:

    alive = false;

Why don't we continue checking other asteroids?

Because the current asteroid no longer exists.

It cannot collide with anything else.


CASE 2: PREVIOUS ASTEROID IS LARGER

    else if (abs(s.top()) > abs(asteroids[i])) {
        alive = false;
    }

Example:

    Stack top = 10
    Current   = -5

The previous asteroid is larger.

Therefore:

    - Previous asteroid survives.
    - Current asteroid explodes.

We do not pop the stack.

We simply mark:

    alive = false;

The current asteroid will not be pushed later.


CASE 3: CURRENT ASTEROID IS LARGER

This is the most interesting case.

Example:

    Stack top = 2
    Current   = -5

Since:

    abs(2) < abs(-5)

The previous asteroid explodes.

We need to remove it:

    s.pop();

But what happens next?

The current asteroid is still alive.

It might collide with another asteroid behind the one we just removed.

For example:

    Stack = [10, 2]
    Current = -5

After destroying 2:

    Stack = [10]

Now -5 must collide with 10.

This is why we need a WHILE LOOP.


===============================================================================
6. THE MOST IMPORTANT PART — UNDERSTANDING YOUR WHILE LOOP
===============================================================================

Your implementation:

    while (!s.empty() &&
           s.top() > 0 &&
           asteroids[i] < 0 &&
           alive == true &&
           abs(s.top()) < abs(asteroids[i])) {

        s.pop();

        if ((!s.empty() &&
             abs(s.top()) > abs(asteroids[i]) &&
             s.top() > 0 &&
             asteroids[i] < 0)) {

            alive = false;
        }

        else if ((!s.empty() &&
                  abs(s.top()) == abs(asteroids[i]) &&
                  s.top() > 0 &&
                  asteroids[i] < 0)) {

            s.pop();
            alive = false;
        }
    }


Let's understand the while-loop conditions individually.

CONDITION 1:

    !s.empty()

There must be an asteroid remaining in the stack.

Without this condition, accessing s.top() on an empty stack would be
invalid.

CONDITION 2:

    s.top() > 0

The previous asteroid must be moving right.

Otherwise, no collision is possible.

CONDITION 3:

    asteroids[i] < 0

The current asteroid must be moving left.

CONDITION 4:

    alive == true

The current asteroid must still exist.

If it has already been destroyed, there is no reason to continue
checking collisions.

CONDITION 5:

    abs(s.top()) < abs(asteroids[i])

The current asteroid must be larger than the previous asteroid.

If this condition is true:

    The previous asteroid explodes.

Therefore, we execute:

    s.pop();

After removing it, the loop checks the next asteroid.

This continues until one of the following happens:

    1. The stack becomes empty.
    2. The next asteroid moves left.
    3. The current asteroid is destroyed.
    4. The previous asteroid is larger.
    5. Both asteroids have equal size.


WHY DO WE NEED THE TWO INNER IF/ELSE IF CONDITIONS?

After popping a smaller asteroid, the current asteroid might encounter
a larger or equally sized asteroid.

Let's understand both possibilities.


A) THE NEXT PREVIOUS ASTEROID IS LARGER

    if (!s.empty() &&
        abs(s.top()) > abs(asteroids[i]) &&
        s.top() > 0 &&
        asteroids[i] < 0) {

        alive = false;
    }

Example:

    Stack = [10, 2]
    Current = -5

We pop 2.

Now:

    Stack = [10]

Compare:

    abs(10) = 10
    abs(-5) = 5

Since 10 > 5:

    - 10 survives.
    - -5 explodes.

Therefore:

    alive = false;

The while loop stops because its next condition requires alive == true.

Finally, the current asteroid is not pushed.


B) THE NEXT PREVIOUS ASTEROID HAS EQUAL SIZE

    else if (!s.empty() &&
             abs(s.top()) == abs(asteroids[i]) &&
             s.top() > 0 &&
             asteroids[i] < 0) {

        s.pop();
        alive = false;
    }

Example:

    Stack = [5, 2]
    Current = -5

We pop 2.

Now:

    Stack = [5]

Compare:

    abs(5) = 5
    abs(-5) = 5

Both explode.

Therefore:

    s.pop();

removes the previous asteroid.

And:

    alive = false;

marks the current asteroid as destroyed.

Notice that BOTH asteroids are removed.

This is essential.


===============================================================================
7. WHY DO WE PUSH ONLY WHEN alive IS TRUE?
===============================================================================

Your code:

    if (alive) {
        s.push(asteroids[i]);
    }

This condition is extremely important.

Consider:

    asteroids = [10, -5]

The current asteroid -5 collides with 10.

Since 10 is larger:

    -5 is destroyed.

If we pushed -5 into the stack anyway, our final answer would be wrong.

The alive variable protects us from this mistake.

If the current asteroid survives all possible collisions:

    alive == true

Then we push it.

Otherwise:

    alive == false

We discard it.


===============================================================================
8. COMPLETE DRY RUN — EXAMPLE WITH MULTIPLE COLLISIONS
===============================================================================

Let's use:

    asteroids = [10, 2, -5]

Initially:

    Stack = []
    Answer = []

-----------------------------------------
ITERATION 1
-----------------------------------------

Current asteroid:

    10

Stack is empty.

No collision is possible.

alive = true

Push 10:

    Stack = [10]

-----------------------------------------
ITERATION 2
-----------------------------------------

Current asteroid:

    2

Stack:

    [10]

Check collision condition:

    s.top() > 0       -> true
    asteroids[i] < 0  -> false

Both asteroids are moving right.

No collision.

Push 2:

    Stack = [10, 2]

-----------------------------------------
ITERATION 3
-----------------------------------------

Current asteroid:

    -5

Stack:

    [10, 2]

Now:

    s.top() = 2
    Current = -5

Collision is possible because:

    2 > 0
    -5 < 0

Compare sizes:

    abs(2) = 2
    abs(-5) = 5

The current asteroid is larger.

Therefore:

    2 explodes.

Execute:

    s.pop();

Stack becomes:

    [10]

The current asteroid -5 is still alive.

Now the while loop checks again.

Compare:

    abs(10) = 10
    abs(-5) = 5

The previous asteroid is larger.

Therefore:

    alive = false;

The current asteroid -5 explodes.

No further collision is possible.

Since alive is false, -5 is not pushed.

FINAL STACK:

    [10]

FINAL ANSWER:

    [10]


===============================================================================
9. AN EVEN MORE IMPORTANT DRY RUN — EQUAL SIZE AFTER MULTIPLE COLLISIONS
===============================================================================

Input:

    asteroids = [5, 2, -5]

Initial:

    Stack = []

Process 5:

    Stack = [5]

Process 2:

    Stack = [5, 2]

Process -5:

    First comparison:

        2 versus -5

        abs(2) < abs(-5)

        2 explodes.

    Stack becomes:

        [5]

    Second comparison:

        5 versus -5

        abs(5) == abs(-5)

        Both explode.

    Stack becomes:

        []

    alive = false

The current asteroid is also destroyed.

Final answer:

    []


This example demonstrates why we must continue checking after
destroying a previous asteroid.

It also demonstrates why equal-sized collisions must remove BOTH
asteroids.


===============================================================================
10. WHAT HAPPENS WHEN THE CURRENT ASTEROID DESTROYS EVERYTHING?
===============================================================================

Consider:

    asteroids = [1, 2, 3, -10]

Process the first three asteroids:

    Stack = [1, 2, 3]

Now process -10.

Compare with 3:

    10 > 3

Pop 3.

Compare with 2:

    10 > 2

Pop 2.

Compare with 1:

    10 > 1

Pop 1.

Now:

    Stack = []

The while loop stops because the stack is empty.

The current asteroid is still alive.

Therefore, it gets pushed:

    Stack = [-10]

Final answer:

    [-10]


This is an important case:

An incoming asteroid can destroy every previous asteroid and still
survive itself.


===============================================================================
11. WHY DO WE NEED TO REVERSE THE FINAL ANSWER?
===============================================================================

Your code:

    while (!s.empty()) {
        ans.push_back(s.top());
        s.pop();
    }

    reverse(ans.begin(), ans.end());

    return ans;

The stack follows LIFO behaviour.

Suppose the final stack is:

    Bottom: 5
    Middle: 10
    Top:    15

The actual surviving asteroid order is:

    [5, 10, 15]

But when we remove elements from the stack:

    First: 15
    Second: 10
    Third: 5

Therefore, the vector becomes:

    ans = [15, 10, 5]

This is the reverse of the required order.

So we execute:

    reverse(ans.begin(), ans.end());

Now:

    ans = [5, 10, 15]

And this is the correct final result.

NOTE:

The stack itself already maintains the correct survivor order from
bottom to top.

We reverse only because popping a stack retrieves elements in
the opposite direction.


===============================================================================
12. IMPORTANT EDGE CASES
===============================================================================

CASE 1: ALL ASTEROIDS MOVE RIGHT

    Input:

        [1, 2, 3, 4]

    No collisions are possible.

    Output:

        [1, 2, 3, 4]


CASE 2: ALL ASTEROIDS MOVE LEFT

    Input:

        [-1, -2, -3, -4]

    No collisions are possible.

    Output:

        [-1, -2, -3, -4]


CASE 3: EQUAL-SIZED COLLISION

    Input:

        [8, -8]

    Both explode.

    Output:

        []


CASE 4: PREVIOUS ASTEROID IS LARGER

    Input:

        [10, -3]

    The current asteroid explodes.

    Output:

        [10]


CASE 5: CURRENT ASTEROID IS LARGER

    Input:

        [3, -10]

    The previous asteroid explodes.

    The current asteroid survives.

    Output:

        [-10]


CASE 6: MULTIPLE COLLISIONS

    Input:

        [10, 2, -5]

    The incoming asteroid destroys 2 but then gets destroyed by 10.

    Output:

        [10]


CASE 7: CURRENT ASTEROID DESTROYS MULTIPLE ASTEROIDS

    Input:

        [1, 2, 3, -10]

    The incoming asteroid destroys all three previous asteroids.

    Output:

        [-10]


CASE 8: NO COLLISION BECAUSE THEY MOVE AWAY FROM EACH OTHER

    Input:

        [-5, 10]

    The first asteroid moves left.
    The second asteroid moves right.

    They move away from each other.

    Output:

        [-5, 10]


CASE 9: ZERO DOES NOT APPEAR

    The problem guarantees that every asteroid has a non-zero value.

    Therefore, we do not need to handle zero-sized asteroids.


===============================================================================
13. CORRECTNESS — WHY DOES THIS ALGORITHM WORK?
===============================================================================

We can reason about the correctness using the stack's meaning.

INVARIANT:

At every iteration, the stack contains exactly the surviving asteroids
among the already processed input elements, in their original order.

Initially:

    The stack is empty.

This is correct because no asteroids have been processed.

For every new asteroid:

    1. If no collision is possible, we push it.

    2. If a collision is possible, we compare the sizes.

    3. If the previous asteroid is larger, the current asteroid is
       destroyed and is not pushed.

    4. If both have equal size, both are removed.

    5. If the current asteroid is larger, the previous asteroid is
       removed, and the current asteroid continues checking against
       earlier survivors.

The loop continues until the current asteroid is destroyed or no
further collision is possible.

Thus, after processing the current asteroid, the stack again contains
exactly the surviving asteroids in their original relative order.

By induction, this remains true after every iteration.

After all input asteroids have been processed, the stack contains
exactly the final surviving asteroids.

Reversing the popped elements restores their original order.

Therefore, the algorithm returns the correct answer.


===============================================================================
14. TIME AND SPACE COMPLEXITY
===============================================================================

TIME COMPLEXITY:

Let:

    n = number of asteroids.

At first glance, we have:

    A for loop.
    A while loop inside it.

It might look like O(n^2).

But that is NOT the correct complexity.

Why?

Every asteroid can be pushed into the stack at most once.

Every asteroid can also be popped from the stack at most once.

Therefore:

    Total push operations <= n
    Total pop operations  <= n

Although one asteroid might destroy many previous asteroids,
those previous asteroids can never be popped again.

Across the entire algorithm, the total number of stack operations
is linear.

The final transfer and reverse operations are also O(n).

Therefore:

    TOTAL TIME COMPLEXITY = O(n)


SPACE COMPLEXITY:

In the worst case, no asteroid collides.

Example:

    [1, 2, 3, 4, 5]

All asteroids remain in the stack.

Therefore, the stack can contain n elements.

The answer vector can also contain n elements.

Thus:

    Auxiliary stack space = O(n)
    Output vector space   = O(n)

    TOTAL AUXILIARY SPACE = O(n)

If we exclude the returned output vector, the stack still requires
O(n) auxiliary space.

IMPORTANT INTERVIEW POINT:

The nested while loop does NOT make this O(n^2).

This is an example of AMORTIZED ANALYSIS.

Each asteroid is pushed once and popped at most once.


===============================================================================
15. COMMON MISTAKES IN THIS PROBLEM
===============================================================================

MISTAKE 1: Checking only the immediately previous asteroid.

Incorrect approach:

    Compare current asteroid with only one previous asteroid.

Problem:

    The current asteroid may destroy multiple previous asteroids.

Solution:

    Use a while loop to keep checking the stack.


MISTAKE 2: Forgetting the collision direction.

Not every positive and negative asteroid pair collides.

Correct collision condition:

    s.top() > 0 && asteroids[i] < 0

The previous asteroid must move right.
The current asteroid must move left.


MISTAKE 3: Removing only one asteroid when sizes are equal.

When:

    abs(s.top()) == abs(asteroids[i])

BOTH asteroids explode.

We must pop the stack and mark the current asteroid as dead.


MISTAKE 4: Pushing a destroyed asteroid.

This is why we use:

    if (alive) {
        s.push(asteroids[i]);
    }

Only surviving asteroids should enter the stack.


MISTAKE 5: Forgetting to check whether the stack is empty.

Always protect:

    s.top()

with:

    !s.empty()

Accessing the top of an empty stack is invalid.


MISTAKE 6: Forgetting the final reverse.

Popping a stack reverses the survivor order.

We must restore the original order before returning.


===============================================================================
16. INTERVIEW EXPLANATION — HOW TO PRESENT THIS SOLUTION
===============================================================================

If an interviewer asks:

"How would you solve the Asteroid Collision problem?"

You can explain:

"I would use a stack to simulate the collisions while processing
the asteroids from left to right.

The key observation is that a collision can only happen when the
previous surviving asteroid is moving right and the current asteroid
is moving left.

For each asteroid, I initially assume that it is alive.

If a collision is possible, I compare the absolute sizes of the
two asteroids.

If they have equal sizes, both explode.

If the previous asteroid is larger, the current asteroid explodes.

If the current asteroid is larger, the previous asteroid explodes,
so I pop it from the stack and continue checking against earlier
surviving asteroids.

I use a while loop because one incoming asteroid can destroy
multiple previous asteroids.

If the current asteroid survives all possible collisions,
I push it onto the stack.

Finally, I transfer the remaining elements into a vector and
reverse the vector to restore the original order.

Each asteroid is pushed and popped at most once, so the overall
time complexity is O(n), with O(n) auxiliary space."


===============================================================================
17. WHAT THIS PROBLEM TEACHES YOU
===============================================================================

This problem is valuable because it combines several important
problem-solving concepts.

1. STACK SIMULATION

   Using a stack to represent the current state of a process.

2. COLLISION LOGIC

   Carefully identifying which objects can interact.

3. DIRECTIONAL REASONING

   Understanding that signs represent movement directions.

4. WHILE-LOOP SIMULATION

   Handling situations where one incoming element can repeatedly
   interact with multiple previous elements.

5. STATE MANAGEMENT

   Using a boolean variable to track whether the current element
   remains valid.

6. AMORTIZED ANALYSIS

   Understanding why nested loops can still produce linear
   time complexity.

7. PRESERVING ORDER

   Understanding why the stack must be reversed when transferring
   its contents into the answer vector.


===============================================================================
18. RELATED PROBLEMS AND PATTERNS
===============================================================================

After understanding Asteroid Collision, you should recognize
similar patterns in other stack problems.

    LeetCode #901 — Online Stock Span
        Monotonic Stack + Previous Element Processing

    LeetCode #739 — Daily Temperatures
        Monotonic Stack + Next Greater Element

    LeetCode #496 — Next Greater Element I
        Monotonic Stack + Hash Map

    LeetCode #1475 — Final Prices With a Special Discount
        Monotonic Stack

    LeetCode #1047 — Remove All Adjacent Duplicates in String
        Stack-Based Simulation

The most important transferable lesson:

Whenever the current element can repeatedly eliminate or interact
with the most recent surviving elements, consider a stack.


===============================================================================
19. FINAL REVIEW OF YOUR IMPLEMENTATION
===============================================================================

Your implementation correctly handles:

    [x] Asteroids moving in the same direction.
    [x] Asteroids moving in opposite directions.
    [x] Previous asteroid larger than current.
    [x] Current asteroid larger than previous.
    [x] Equal-sized collisions.
    [x] Multiple consecutive collisions.
    [x] Current asteroid destroying multiple previous asteroids.
    [x] Current asteroid being destroyed after destroying others.
    [x] Empty stack situations.
    [x] Restoring the original survivor order.

One small code-quality observation:

Your collision conditions repeat some checks, such as:

    s.top() > 0
    asteroids[i] < 0

Those checks are logically valid and help make your implementation
explicit.

A cleaner implementation is possible, but there is no need to
replace your accepted solution just for the sake of shortening it.

Understanding your own implementation is more important than
writing the shortest possible code.


===============================================================================
20. YOUR ORIGINAL ACCEPTED SOLUTION
===============================================================================

The implementation below is preserved as you submitted it.

===============================================================================
*/

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <cstdlib>

using namespace std;

class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        stack<int> s;
        vector<int> ans;
        int n = asteroids.size();

        for (int i = 0; i < n; i ++) {
            bool alive = true;

            if (!s.empty() && s.top() > 0 && asteroids[i] < 0) {
                if (abs(s.top()) == abs(asteroids[i])) {
                    s.pop();
                    alive = false;
                }

                else if (abs(s.top()) > abs(asteroids[i])) {
                    alive = false;
                }

                while (!s.empty() && s.top() > 0 && asteroids[i] < 0 && alive == true && abs(s.top()) < abs(asteroids[i])) {
                    s.pop();

                    if ((!s.empty() && abs(s.top()) > abs(asteroids[i]) && s.top() > 0 && asteroids[i] < 0)) {
                        alive = false;
                    }

                    else if ((!s.empty() && abs(s.top()) == abs(asteroids[i]) && s.top() > 0 && asteroids[i] < 0)) {
                        s.pop();
                        alive = false;
                    }
                }
            }

            if (alive) {
                s.push(asteroids[i]);
            }
        }

        while (!s.empty()) {
            ans.push_back(s.top());
            s.pop();
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }
};


/*
===============================================================================
                         END OF DOCUMENTATION
===============================================================================

FINAL TAKEAWAY:

The most important idea in this problem is not simply using a stack.

It is understanding that a new asteroid moving LEFT can repeatedly
destroy previous asteroids moving RIGHT.

The stack remembers the surviving asteroids, while the while loop
resolves every collision that the incoming asteroid can cause.

Every asteroid enters the stack at most once and leaves it at most once.

Therefore:

    Time Complexity  : O(n)
    Space Complexity : O(n)

And most importantly:

    YOU SOLVED IT. KEEP THAT CONFIDENCE.

===============================================================================
*/