
#include <iostream>
#include <queue>
using namespace std;

/*
====================================================================
          LEETCODE 1823 — FIND THE WINNER OF THE CIRCULAR GAME
====================================================================

PROBLEM LINK:
https://leetcode.com/problems/find-the-winner-of-the-circular-game/

TOPICS:
- Queue
- Queue Simulation
- Circular Traversal
- Implementation
- Josephus Problem

DIFFICULTY:
Medium

APPROACH:
Queue-Based Simulation

====================================================================
1. PROBLEM UNDERSTANDING
====================================================================

We are given n friends sitting in a circle, numbered from 1 to n.

The game follows these rules:

1. Start counting from friend 1.
2. Count the next k friends in clockwise order.
3. The friend at position k is eliminated.
4. Counting continues from the next friend after the eliminated
   friend.
5. Repeat this process until only one friend remains.

We need to return the number of the last remaining friend.

IMPORTANT:

Counting does NOT restart from friend 1 after every elimination.

It continues from the next friend in the circle.

--------------------------------------------------------------------
EXAMPLE 1:
--------------------------------------------------------------------

Input:

    n = 5
    k = 2

Initially:

    1 -> 2 -> 3 -> 4 -> 5

Elimination sequence:

    Friend 2 is eliminated.
    Friend 4 is eliminated.
    Friend 1 is eliminated.
    Friend 5 is eliminated.

The final remaining friend is:

    3

Output:

    3

--------------------------------------------------------------------
EXAMPLE 2:
--------------------------------------------------------------------

Input:

    n = 6
    k = 5

Output:

    1

--------------------------------------------------------------------
EXAMPLE 3:
--------------------------------------------------------------------

Input:

    n = 1
    k = 1

Only one friend exists.

Nobody needs to be eliminated.

Output:

    1


====================================================================
2. IDENTIFYING THE PROBLEM PATTERN
====================================================================

Let's identify what the problem is asking us to simulate.

We have:

- A group of elements arranged in a circle.
- A counting process.
- A fixed number of movements before elimination.
- Continuous movement from one person to the next.
- Repeated removal of elements.
- A requirement to find the final survivor.

What data structure can help us simulate this?

ANSWER: QUEUE.

A queue follows FIFO:

    First In
    First Out

A normal queue is linear, but we can simulate circular behavior
by moving the front element to the back.

For example:

Initial queue:

    Front -> 1 2 3 4 5 <- Back

After moving the first element to the back:

    Front -> 2 3 4 5 1 <- Back

We have effectively moved clockwise by one position.

This is the key observation behind our solution.

THE PATTERN:

1. Initialize a queue with all friends.
2. Rotate the queue using pop() and push().
3. Eliminate the front person using pop().
4. Repeat until one person remains.

This is called QUEUE-BASED SIMULATION.


====================================================================
3. UNDERSTANDING THE QUEUE REPRESENTATION
====================================================================

We represent every friend using their original number.

For example:

    n = 5

Initial queue:

    Front -> 1 2 3 4 5 <- Back

Each number represents a friend still participating.

We use three primary queue operations:

    q.front()

        Accesses the first element.

    q.pop()

        Removes the first element.

    q.push(el)

        Inserts an element at the back.

The most important combination is:

    el = q.front();
    q.pop();
    q.push(el);

This moves the front element to the back.

It simulates one clockwise movement.

IMPORTANT:

Rotation means moving a person to the back.

Elimination means permanently removing a person.

These are two different operations.


====================================================================
4. UNDERSTANDING EVERY VARIABLE
====================================================================

Your code:

    queue<int> q;
    int rotations = 0;
    int el = 0;

Let's understand every variable.

------------------------------
A. queue<int> q
------------------------------

Stores all the friends who are still participating.

For example:

    q = [1, 2, 3, 4, 5]

When a friend is eliminated, they are permanently removed.

------------------------------
B. int rotations = 0
------------------------------

Counts how many people we have moved from the front to the back
during the current elimination round.

Why do we need it?

Because before eliminating someone, we must rotate exactly
k - 1 people.

For example:

    k = 3

We need:

    k - 1 = 2

Therefore, we rotate two people before eliminating the next person.

The rotations variable keeps track of these movements.

------------------------------
C. int el = 0
------------------------------

Temporarily stores the person currently at the front of the queue.

Why?

Because once we remove someone using:

    q.pop();

We need their value to insert them at the back.

For example:

    el = q.front();
    q.pop();
    q.push(el);

Without temporarily storing the element, we would lose its value
when we pop it.


====================================================================
5. THE MOST IMPORTANT OBSERVATION — WHY k - 1?
====================================================================

This is the heart of the problem.

Understanding this correctly means understanding the entire
algorithm.

Suppose:

    n = 5
    k = 3

Initial queue:

    [1, 2, 3, 4, 5]

We start counting from friend 1.

    Count 1: Friend 1
    Count 2: Friend 2
    Count 3: Friend 3

Friend 3 must be eliminated.

Now think carefully.

We do NOT need to rotate three people.

We only need to rotate the first two people.

Why?

Because the person who needs to be eliminated must reach the front.

INITIAL:

    [1, 2, 3, 4, 5]

FIRST ROTATION:

Move friend 1 to the back.

    [2, 3, 4, 5, 1]

SECOND ROTATION:

Move friend 2 to the back.

    [3, 4, 5, 1, 2]

Now friend 3 is at the front.

We simply execute:

    q.pop();

Friend 3 is eliminated.

Therefore:

    Number of rotations = k - 1

Our inner loop becomes:

    while (rotations < k - 1)

Remember this pattern:

    Rotate k - 1 times.
    Eliminate the front person.

IMPORTANT:

After eliminating the front person, the next person automatically
becomes the new front.

Therefore, counting naturally resumes from the next friend.


====================================================================
6. DETAILED EXPLANATION OF YOUR IMPLEMENTATION
====================================================================

Let's examine your exact code line by line.

------------------------------
PART A — INITIALIZE THE QUEUE
------------------------------

    for (int i = 1; i <= n; i ++) {
        q.push(i);
    }

We insert all friends into the queue.

For n = 5:

    q = [1, 2, 3, 4, 5]

Every friend is initially present.

------------------------------
PART B — CONTINUE UNTIL ONE FRIEND REMAINS
------------------------------

    while (q.size() > 1)

This is the outer loop.

It controls the complete elimination process.

Why do we use:

    q.size() > 1

Because the game finishes when only one person remains.

Suppose the queue becomes:

    [3]

Then:

    q.size() == 1

The outer loop terminates.

We do not want to eliminate the last remaining person.

------------------------------
PART C — ROTATE THE QUEUE
------------------------------

    while (rotations < k - 1) {
        el = q.front();
        q.pop();
        q.push(el);
        rotations ++;
    }

This is the most important section.

Let's understand every statement.

STEP 1:

    el = q.front();

Get the person currently at the front.

STEP 2:

    q.pop();

Remove that person from the front.

STEP 3:

    q.push(el);

Insert the same person at the back.

STEP 4:

    rotations ++;

Increase the rotation counter.

After the inner loop completes, exactly k - 1 rotations have
occurred.

The next person is the person who must be eliminated.

------------------------------
PART D — RESET THE ROTATION COUNTER
------------------------------

    rotations = 0;

This statement is extremely important.

Every elimination round must begin with a fresh rotation count.

Suppose:

    k = 3

Each round requires two rotations.

After the first round:

    rotations = 2

If we do not reset it, the next round begins with:

    rotations = 2

Now evaluate:

    rotations < k - 1

Which becomes:

    2 < 2

FALSE!

The inner loop will not execute.

The next elimination would happen immediately, which is incorrect.

Therefore, we reset:

    rotations = 0;

This allows every round to perform its required rotations.

------------------------------
PART E — ELIMINATE THE PERSON
------------------------------

    q.pop();

After rotating k - 1 people, the person who must be eliminated
is at the front.

We remove them.

Notice that we do not insert them back into the queue.

That is the difference between:

ROTATION:

    Remove and reinsert.

ELIMINATION:

    Remove permanently.

------------------------------
PART F — RETURN THE WINNER
------------------------------

    return q.front();

Once only one friend remains, the queue contains the winner.

The front element is therefore the answer.


====================================================================
7. COMPLETE DRY RUN — EXAMPLE 1
====================================================================

INPUT:

    n = 5
    k = 2

Therefore:

    k - 1 = 1

We must rotate one person before each elimination.

INITIAL QUEUE:

    [1, 2, 3, 4, 5]

------------------------------
ROUND 1
------------------------------

Initial:

    [1, 2, 3, 4, 5]

Rotate friend 1:

    [2, 3, 4, 5, 1]

Eliminate friend 2:

    [3, 4, 5, 1]

Reset:

    rotations = 0

------------------------------
ROUND 2
------------------------------

Rotate friend 3:

    [4, 5, 1, 3]

Eliminate friend 4:

    [5, 1, 3]

------------------------------
ROUND 3
------------------------------

Rotate friend 5:

    [1, 3, 5]

Eliminate friend 1:

    [3, 5]

------------------------------
ROUND 4
------------------------------

Rotate friend 3:

    [5, 3]

Eliminate friend 5:

    [3]

Now:

    q.size() == 1

The outer loop terminates.

Finally:

    return q.front();

ANSWER:

    3

ELIMINATION SUMMARY:

    Round 1: Eliminated 2
    Round 2: Eliminated 4
    Round 3: Eliminated 1
    Round 4: Eliminated 5

    Winner = 3


====================================================================
8. COMPLETE DRY RUN — EXAMPLE 2
====================================================================

Let's understand the algorithm when k is greater than 2.

INPUT:

    n = 5
    k = 3

Therefore:

    k - 1 = 2

We must rotate two people before each elimination.

INITIAL QUEUE:

    [1, 2, 3, 4, 5]

------------------------------
ROUND 1
------------------------------

First rotation:

    [2, 3, 4, 5, 1]

Second rotation:

    [3, 4, 5, 1, 2]

Eliminate friend 3:

    [4, 5, 1, 2]

------------------------------
ROUND 2
------------------------------

First rotation:

    [5, 1, 2, 4]

Second rotation:

    [1, 2, 4, 5]

Eliminate friend 1:

    [2, 4, 5]

------------------------------
ROUND 3
------------------------------

First rotation:

    [4, 5, 2]

Second rotation:

    [5, 2, 4]

Eliminate friend 5:

    [2, 4]

------------------------------
ROUND 4
------------------------------

First rotation:

    [4, 2]

Second rotation:

    [2, 4]

Eliminate friend 2:

    [4]

FINAL ANSWER:

    4

ELIMINATION SUMMARY:

    Round 1: Eliminated 3
    Round 2: Eliminated 1
    Round 3: Eliminated 5
    Round 4: Eliminated 2

    Winner = 4


====================================================================
9. COMPLETE DRY RUN — EXAMPLE 3 (k = 1)
====================================================================

INPUT:

    n = 5
    k = 1

Therefore:

    k - 1 = 0

Our inner loop becomes:

    while (rotations < 0)

Since:

    rotations = 0

The condition is false.

No rotations happen.

We immediately eliminate the front person.

Initial:

    [1, 2, 3, 4, 5]

Eliminate 1:

    [2, 3, 4, 5]

Eliminate 2:

    [3, 4, 5]

Eliminate 3:

    [4, 5]

Eliminate 4:

    [5]

Winner:

    5

This is correct because when k = 1, every first person is
immediately eliminated.

This example also demonstrates that your implementation
handles k = 1 correctly.


====================================================================
10. COMPLETE EXECUTION FLOW
====================================================================

The entire algorithm can be represented as:

    Initialize an empty queue.

    Insert friends from 1 to n.

    WHILE more than one friend remains:

        Rotate k - 1 friends:

            Get the front friend.
            Remove them from the front.
            Insert them at the back.
            Increment rotations.

        Reset rotations to zero.

        Eliminate the front friend.

    Return the last remaining friend.

The most important logic:

    ROTATION:

        q.front()
        q.pop()
        q.push(el)

    ELIMINATION:

        q.pop()

    TERMINATION:

        q.size() == 1


====================================================================
11. CORRECTNESS REASONING — WHY DOES THIS WORK?
====================================================================

Let's establish why the algorithm always eliminates the correct
person.

At the beginning of every elimination round:

    The front of the queue is the next person to be counted.

This is our key invariant.

Suppose we need to eliminate the kth person.

The first person is already at the front and represents count 1.

We rotate the first k - 1 people.

After these rotations:

    The original kth person is at the front.

Therefore, removing the front person eliminates exactly the
person required by the problem.

After elimination:

    The next person automatically becomes the front.

This is exactly where counting should resume.

Thus, the queue maintains the correct circular order after
every elimination.

The process repeats until one person remains.

Therefore, the final remaining person is the correct winner.

KEY INVARIANT:

    At the beginning of every round, q.front() is the next
    person to be counted.

This invariant is the foundation of the solution.


====================================================================
12. TIME AND SPACE COMPLEXITY
====================================================================

Let's analyze the complexity carefully.

------------------------------
TIME COMPLEXITY
------------------------------

QUEUE INITIALIZATION:

    for (int i = 1; i <= n; i ++) {
        q.push(i);
    }

We insert n friends.

Time:

    O(n)

ELIMINATION SIMULATION:

There are exactly:

    n - 1

Eliminations.

Before each elimination, we perform:

    k - 1

Rotations.

Each rotation requires:

    q.front()
    q.pop()
    q.push(el)

These queue operations take O(1) time each.

We also perform one elimination:

    q.pop()

Therefore, each round takes O(k) time.

Total:

    O((n - 1) * k)

Including initialization:

    O(n) + O((n - 1) * k)

Overall:

    O(n * k)

FINAL TIME COMPLEXITY:

    O(n * k)

------------------------------
SPACE COMPLEXITY
------------------------------

We store all n friends inside the queue.

Therefore:

    O(n)

The additional variables:

    rotations
    el

consume:

    O(1)

FINAL AUXILIARY SPACE COMPLEXITY:

    O(n)

COMPLEXITY SUMMARY:

    Time Complexity:       O(n * k)
    Auxiliary Space:       O(n)


====================================================================
13. CONNECTION TO THE JOSEPHUS PROBLEM
====================================================================

This problem is a famous variation of the JOSEPHUS PROBLEM.

The Josephus Problem describes a group of people arranged
in a circle, where every kth person is eliminated until
only one person remains.

There is a mathematical recurrence that solves this problem
without simulating a queue.

Let:

    J(n, k)

represent the winning position using ZERO-BASED indexing.

BASE CASE:

    J(1, k) = 0

For more than one participant:

    J(n, k) = (J(n - 1, k) + k) % n

This recurrence calculates the winner for n people using
the answer for n - 1 people.

WHY?

After eliminating the kth person, the next person becomes
the new starting point.

We solve the smaller circular problem and translate its
answer back to the original numbering.

Because this recurrence uses zero-based indexing, we convert
the final answer into one-based indexing:

    Answer = J(n, k) + 1

------------------------------
EXAMPLE: n = 5, k = 2
------------------------------

Initially:

    J(1, 2) = 0

For two participants:

    J(2, 2) = (0 + 2) % 2
            = 0

For three participants:

    J(3, 2) = (0 + 2) % 3
            = 2

For four participants:

    J(4, 2) = (2 + 2) % 4
            = 0

For five participants:

    J(5, 2) = (0 + 2) % 5
            = 2

Final conversion:

    Answer = 2 + 1

    Answer = 3

This matches our queue simulation.

------------------------------
MATHEMATICAL IMPLEMENTATION
------------------------------

class Solution {
public:
    int findTheWinner(int n, int k) {
        int winner = 0;

        for (int i = 1; i <= n; i ++) {
            winner = (winner + k) % i;
        }

        return winner + 1;
    }
};

COMPLEXITIES:

    Time:  O(n)
    Space: O(1)

IMPORTANT DISTINCTION:

QUEUE SIMULATION:

    O(n * k) time
    O(n) space

JOSEPHUS RECURRENCE:

    O(n) time
    O(1) space

The recurrence is more efficient.

However, the queue simulation is excellent for practicing
queue operations and understanding circular elimination.

Both approaches are worth understanding.


====================================================================
14. WHY QUEUE SIMULATION IS USEFUL
====================================================================

This problem teaches us how to simulate circular movement
using a normal queue.

We do not need an actual circular queue or circular linked list.

We can achieve the same behavior through:

    Remove from front.
    Insert at back.

This technique is useful in problems involving:

- Circular elimination.
- Round-robin scheduling.
- Rotating elements.
- Turn-based simulations.
- Repeated processing of elements.
- Circular game simulations.

The key lesson:

A linear queue can simulate circular behavior through
controlled rotation.


====================================================================
15. ALTERNATIVE APPROACHES
====================================================================

APPROACH 1: QUEUE SIMULATION

This is your approach.

Idea:

    Rotate k - 1 people.
    Eliminate the front.
    Repeat until one remains.

Complexity:

    Time:  O(n * k)
    Space: O(n)

Advantages:

- Easy to visualize.
- Uses queue operations directly.
- Closely follows the problem statement.
- Excellent for learning queue simulation.

APPROACH 2: JOSEPHUS RECURRENCE

Idea:

    Use the mathematical recurrence:

    J(1, k) = 0

    J(n, k) = (J(n - 1, k) + k) % n

    Return J(n, k) + 1.

Complexity:

    Time:  O(n)
    Space: O(1)

Advantages:

- More efficient.
- Does not require a queue.
- Uses constant auxiliary space.

APPROACH 3: CIRCULAR LINKED LIST

We could also create a circular linked list.

Each node represents a friend.

We move through the list and remove every kth node.

This directly models the circular arrangement.

However, it requires manual node management and memory handling.

For this problem, a queue or the mathematical recurrence
is simpler.


====================================================================
16. EDGE CASES
====================================================================

CASE 1: ONLY ONE FRIEND

    n = 1
    k = 1

The outer loop never executes.

Return:

    1

CASE 2: k = 1

    n = 5
    k = 1

Every first person is eliminated immediately.

Winner:

    5

CASE 3: k = 2

    n = 5
    k = 2

Elimination:

    2, 4, 1, 5

Winner:

    3

CASE 4: k = n

    n = 5
    k = 5

We rotate four people before eliminating the fifth person.

The algorithm handles this correctly.

Winner:

    2

CASE 5: MULTIPLE ELIMINATIONS

For any valid n greater than 1, exactly n - 1 friends
must be eliminated.

The outer loop runs exactly n - 1 times.

CASE 6: LARGE k

The queue simulation still works, although it may perform
many rotations.

The mathematical recurrence is more efficient for large k.


====================================================================
17. COMMON MISTAKES TO AVOID
====================================================================

MISTAKE 1: ROTATING k TIMES INSTEAD OF k - 1

Incorrect:

    while (rotations < k)

Why?

Because the person who should be eliminated would be moved
past the front.

Correct:

    while (rotations < k - 1)

MISTAKE 2: FORGETTING TO RESET ROTATIONS

Incorrect:

    // No reset after elimination.

Why?

The next round would begin with an incorrect rotation count.

Correct:

    rotations = 0;

MISTAKE 3: PUSHING THE ELIMINATED PERSON BACK

Incorrect:

    q.pop();
    q.push(el);

Why?

The eliminated person would re-enter the game.

Remember:

    Rotation = pop + push.

    Elimination = pop only.

MISTAKE 4: USING THE WRONG OUTER LOOP CONDITION

Incorrect:

    while (!q.empty())

Why?

This could eliminate the winner too.

Correct:

    while (q.size() > 1)

MISTAKE 5: RESTARTING COUNTING FROM FRIEND 1

Why?

The game continues from the next person after elimination.

Our queue automatically maintains this order.

MISTAKE 6: NOT UNDERSTANDING THE FRONT ELEMENT

At the beginning of every elimination round, the front
element represents the next person to be counted.

After rotating k - 1 people, the kth person reaches the front.

MISTAKE 7: USING AN UNNECESSARY CIRCULAR LINKED LIST

A circular linked list could work, but a queue already provides
the operations needed for this simulation.

Choose the simplest appropriate data structure.


====================================================================
18. INTERVIEW QUESTIONS AND ANSWERS
====================================================================

Q1. Why did you choose a queue?

Because the problem involves a circular elimination process.
A queue allows us to move the front element to the back,
simulating clockwise movement.

Q2. Why do we rotate k - 1 times?

Because the front person is already the first person being
counted. After moving the first k - 1 people to the back,
the kth person reaches the front and can be eliminated.

Q3. Why do we reset rotations after every round?

Because every elimination round starts a new counting sequence.

Q4. Why is the outer loop condition q.size() > 1?

Because we must continue eliminating people until exactly
one person remains.

Q5. Can this problem be solved without a queue?

Yes. The Josephus recurrence solves it in O(n) time
and O(1) auxiliary space.

Q6. What is the time complexity of your implementation?

O(n * k), because there are n - 1 elimination rounds,
each involving k - 1 rotations and one elimination.

Q7. What is the auxiliary space complexity?

O(n), because the queue stores all n friends.

Q8. Does a normal queue actually form a circular structure?

No. A normal queue is linear.

We simulate circular behavior by moving elements from
the front to the back.

Q9. What happens when k = 1?

The rotation loop never executes because k - 1 is zero.

We immediately eliminate the front person.

Q10. What happens when n = 1?

The outer loop never executes.

We immediately return the only remaining friend.

Q11. What is the Josephus Problem?

It is a mathematical circular elimination problem where
every kth person is removed until one survivor remains.

Q12. Why does the Josephus recurrence use modulo?

Modulo ensures that the calculated position wraps around
the circular arrangement.

Q13. Why do we add 1 to the recurrence result?

Because the recurrence uses zero-based indexing, while
the problem numbers friends from 1 to n.

Q14. Which approach is more efficient?

The Josephus recurrence is more efficient:

    Queue: O(n * k) time, O(n) space.

    Recurrence: O(n) time, O(1) space.

Q15. What is the most important invariant in the queue solution?

At the beginning of every elimination round, q.front()
is the next person to be counted.


====================================================================
19. FINAL IMPLEMENTATION — YOUR ORIGINAL SOLUTION
====================================================================

Your implementation is CORRECT.

I have preserved your exact approach and variable names,
adding detailed comments for future revision.

*/

class Solution {
public:
    int findTheWinner(int n, int k) {

        // Queue stores all friends who are still participating.
        queue<int> q;

        // Counts how many people have been rotated during
        // the current elimination round.
        int rotations = 0;

        // Temporarily stores the front element before moving
        // it to the back of the queue.
        int el = 0;

        // STEP 1:
        // Insert all friends from 1 to n into the queue.
        for (int i = 1; i <= n; i ++) {
            q.push(i);
        }

        // STEP 2:
        // Continue the game until only one friend remains.
        while (q.size() > 1) {

            // STEP 3:
            // Rotate exactly k - 1 friends.
            while (rotations < k - 1) {

                // Get the friend currently at the front.
                el = q.front();

                // Remove that friend from the front.
                q.pop();

                // Insert the same friend at the back.
                // This simulates one clockwise movement.
                q.push(el);

                // Record one completed rotation.
                rotations ++;
            }

            // STEP 4:
            // Reset the counter for the next elimination round.
            rotations = 0;

            // STEP 5:
            // The kth friend is now at the front.
            // Permanently eliminate that friend.
            q.pop();
        }

        // STEP 6:
        // Only the winner remains in the queue.
        return q.front();
    }
};

/*
====================================================================
20. FINAL COMPLEXITY ANALYSIS
====================================================================

Let:

    n = Number of friends.
    k = Counting interval.

QUEUE INITIALIZATION:

    O(n)

ELIMINATION PROCESS:

    n - 1 elimination rounds.

    Each round performs k - 1 rotations and one elimination.

    O((n - 1) * k)

TOTAL TIME:

    O(n) + O((n - 1) * k)

    O(n * k)

AUXILIARY SPACE:

    Queue stores n friends.

    O(n)

FINAL:

    TIME COMPLEXITY:       O(n * k)

    SPACE COMPLEXITY:      O(n)


====================================================================
21. REVISION CHECKLIST
====================================================================

Before considering this problem fully mastered, make sure
you can explain the following without looking at the notes.

[ ] I understand why a queue can simulate a circular arrangement.

[ ] I understand FIFO behavior.

[ ] I understand q.front(), q.pop(), and q.push().

[ ] I understand why we rotate k - 1 people rather than k.

[ ] I can explain the purpose of the rotations variable.

[ ] I understand why we need the temporary variable el.

[ ] I understand why rotations must be reset after every round.

[ ] I understand why the eliminated person is not pushed back.

[ ] I understand why the outer loop uses q.size() > 1.

[ ] I can dry-run the solution for n = 5, k = 2.

[ ] I can dry-run the solution for n = 5, k = 3.

[ ] I understand the k = 1 edge case.

[ ] I understand the n = 1 edge case.

[ ] I can explain the O(n * k) time complexity.

[ ] I can explain the O(n) auxiliary space complexity.

[ ] I understand the connection to the Josephus Problem.

[ ] I understand the difference between queue simulation
    and mathematical recurrence.


====================================================================
22. THE BIGGEST TAKEAWAYS
====================================================================

This problem teaches several important concepts.

TAKEAWAY 1:

A normal queue can simulate circular behavior.

    q.front()
    q.pop()
    q.push(el)

TAKEAWAY 2:

To eliminate the kth person:

    Rotate k - 1 times.
    Eliminate the front person.

TAKEAWAY 3:

Always reset your round-specific variables before beginning
the next round.

TAKEAWAY 4:

The queue maintains the correct counting order automatically.

TAKEAWAY 5:

The Josephus Problem provides a mathematical optimization
for circular elimination.

MOST IMPORTANT PATTERN:

    ROTATION:

        Remove from front.
        Insert at back.

    ELIMINATION:

        Remove from front permanently.

    TERMINATION:

        Stop when one element remains.

The biggest lesson:

Do not just memorize the queue operations.

Understand WHY the front person moves to the back,
WHY k - 1 rotations are necessary, and WHY the next person
automatically becomes the starting point after elimination.

That understanding will help you recognize similar problems
in future interviews.


====================================================================
              ALPHA'S DSA REVISION NOTES — COMPLETE
                 LEETCODE 1823
====================================================================

YOUR SOLUTION:

    CORRECT

APPROACH:

    QUEUE-BASED SIMULATION

TIME:

    O(n * k)

SPACE:

    O(n)

NEXT LEVEL:

    Understand and implement the Josephus recurrence.

Keep building, one pattern at a time, comrade.

ALPHA SIGNING OFF!

OVER AND OUT. 🫡🪖

====================================================================
*/
