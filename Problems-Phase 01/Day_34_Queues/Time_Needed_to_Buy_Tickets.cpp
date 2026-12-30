#include <iostream>
#include <vector>
#include <queue>
using namespace std;

/*
====================================================================
          LEETCODE 2073 — TIME NEEDED TO BUY TICKETS
====================================================================

PROBLEM LINK:
https://leetcode.com/problems/time-needed-to-buy-tickets/

TOPICS:
- Queue
- FIFO (First In, First Out)
- Simulation
- Circular Processing
- Index Tracking

DIFFICULTY:
Easy

--------------------------------------------------------------------
1. PROBLEM UNDERSTANDING
--------------------------------------------------------------------

We are given:

    vector<int> tickets
    int k

There are n people standing in a queue.

Each person wants to buy a certain number of tickets.

    tickets[i] = number of tickets person i wants to buy.

The queue follows these rules:

1. The person at the front buys exactly ONE ticket.
2. Buying one ticket takes exactly ONE second.
3. If that person still needs more tickets, they go to the
   back of the queue.
4. If that person has purchased all their tickets, they leave
   the queue permanently.
5. The process continues until person k has purchased all
   their tickets.

We need to return the total time required.

IMPORTANT:

We are not asked to calculate how many tickets everybody buys.

We only need to determine the time at which person k finishes
buying all their tickets.

--------------------------------------------------------------------
2. UNDERSTANDING THE EXAMPLE
--------------------------------------------------------------------

Example:

    tickets = [2, 3, 2]
    k = 2

This means:

    Person 0 wants 2 tickets.
    Person 1 wants 3 tickets.
    Person 2 wants 2 tickets.

We are interested in person 2.

Initial queue:

    FRONT                         BACK
      0       1       2

Each person buys one ticket per turn.

Let's simulate:

    Initial tickets = [2, 3, 2]

    Person 0 buys one ticket.
    tickets = [1, 3, 2]
    Time = 1

    Person 1 buys one ticket.
    tickets = [1, 2, 2]
    Time = 2

    Person 2 buys one ticket.
    tickets = [1, 2, 1]
    Time = 3

    Person 0 buys one ticket.
    tickets = [0, 2, 1]
    Time = 4

    Person 0 has finished and leaves.

    Person 1 buys one ticket.
    tickets = [0, 1, 1]
    Time = 5

    Person 2 buys one ticket.
    tickets = [0, 1, 0]
    Time = 6

Person 2 has now purchased all their tickets.

Therefore:

    Output = 6

Notice that we stop immediately when person k finishes.

We do not need to simulate what happens to the remaining people.

--------------------------------------------------------------------
3. WHY DO WE USE A QUEUE?
--------------------------------------------------------------------

This problem describes a process where people are served
in a particular order.

The first person gets served first.

If they still need tickets, they move to the back.

This is exactly how a queue works.

A queue follows:

    FIFO = FIRST IN, FIRST OUT

The person who enters the queue first is the first person
to be removed from the front.

C++ provides the queue data structure through:

    #include <queue>

Declaration:

    queue<int> q;

Important queue operations:

    q.push(x);

Adds x to the back of the queue.

    q.front();

Returns the element at the front.

    q.pop();

Removes the element at the front.

    q.empty();

Checks whether the queue is empty.

    q.size();

Returns the number of elements currently in the queue.

In this problem, we use:

    push()
    front()
    pop()
    empty()

--------------------------------------------------------------------
4. WHY DO WE STORE INDICES INSTEAD OF TICKET COUNTS?
--------------------------------------------------------------------

This is one of the most important decisions in your solution.

Your code:

    queue<int> q;

We store the INDEX of every person in the queue.

For example:

    tickets = [2, 3, 2]

Initially, we insert:

    q.push(0);
    q.push(1);
    q.push(2);

Our queue contains:

    [0, 1, 2]

Why not directly store ticket counts?

Because we need to know which person is currently being served.

We must stop when:

    index == k

If we stored only ticket counts, we would lose the identity
of each person.

By storing indices, we can access the corresponding ticket
count using:

    tickets[index]

For example:

    index = 1

Then:

    tickets[index] = tickets[1] = 3

This tells us that person 1 currently needs three tickets.

IMPORTANT CONCEPT:

The queue stores WHO is waiting.

The tickets vector stores HOW MANY tickets each person needs.

We keep these responsibilities separate.

--------------------------------------------------------------------
5. UNDERSTANDING THE INITIALIZATION
--------------------------------------------------------------------

Your code:

    int n = tickets.size();
    int time = 0;
    int index = 0;

Let's understand these variables.

n:

    Number of people in the queue.

time:

    Total number of seconds elapsed.

Initially:

    time = 0

Because nobody has bought a ticket yet.

index:

    Stores the index of the person currently being processed.

We initialize it to 0, but it gets updated every time we
retrieve the front person.

Now we populate the queue:

    for (int i = 0; i < n; i++) {
        q.push(i);
    }

Suppose:

    tickets = [2, 3, 2]

Then:

    n = 3

The loop inserts:

    0
    1
    2

Queue:

    FRONT -> [0, 1, 2] <- BACK

Every person is now represented by their original index.

--------------------------------------------------------------------
6. UNDERSTANDING THE MAIN WHILE LOOP
--------------------------------------------------------------------

Your code:

    while (!q.empty())

This means:

Continue processing while at least one person remains
in the queue.

Inside this loop, we perform the complete operation
for one person's turn.

Let's break it down.

............................................................
STEP 1: IDENTIFY THE PERSON AT THE FRONT
............................................................

    index = q.front();

This retrieves the index of the person who currently has
the opportunity to buy a ticket.

For example:

    q = [0, 1, 2]

Then:

    index = 0

Person 0 is currently being served.

IMPORTANT:

q.front() does not remove the element.

It only gives us access to the front element.

............................................................
STEP 2: REMOVE THE PERSON FROM THE FRONT
............................................................

    q.pop();

Now person 0 is removed from the queue.

Why?

Because we are processing their current turn.

If they still need tickets after purchasing one, we will
insert them again at the back.

This is how we simulate a rotating queue.

For example:

    Before pop:

        [0, 1, 2]

    After pop:

        [1, 2]

............................................................
STEP 3: BUY ONE TICKET
............................................................

    tickets[index]--;

This decreases the remaining ticket requirement of the
person currently being served.

Suppose:

    tickets[0] = 2

After one purchase:

    tickets[0] = 1

The person has bought one ticket but still needs another.

IMPORTANT:

We decrement the ticket count by exactly ONE.

We do not subtract all remaining tickets at once because
the problem explicitly requires one ticket per turn.

............................................................
STEP 4: INCREMENT TIME
............................................................

    time++;

Why?

Because buying one ticket takes exactly one second.

Every time a person buys one ticket:

    time increases by 1.

For example:

    Before purchase:

        time = 4

    After purchase:

        time = 5

This is how we calculate the total elapsed time.

............................................................
STEP 5: CHECK WHETHER PERSON k HAS FINISHED
............................................................

Your code:

    if (tickets[index] == 0 && index == k) {
        return time;
    }

This is the most important condition.

We need to stop when BOTH conditions are true:

    tickets[index] == 0

The current person has purchased all required tickets.

AND

    index == k

The current person is the person we are interested in.

Only when both conditions are satisfied do we return time.

Why check both?

Because other people may also finish buying their tickets.

But their completion does not mean our target person has
finished.

For example:

    tickets = [2, 3, 2]
    k = 2

When person 0 finishes:

    tickets[0] = 0

But:

    index = 0
    k = 2

Therefore:

    index == k

is FALSE.

We must continue.

When person 2 finishes:

    tickets[2] = 0
    index = 2
    k = 2

Both conditions are TRUE.

We return the elapsed time.

IMPORTANT:

We return immediately.

There is no need to process anyone else after the target
person has completed their purchase.

............................................................
STEP 6: REINSERT THE PERSON IF NECESSARY
............................................................

Your code:

    else if (tickets[index] > 0) {
        q.push(index);
    }

This handles the case where the current person still needs
more tickets.

For example:

    tickets[1] = 3

After buying one ticket:

    tickets[1] = 2

Since the person still needs two tickets, they must return
to the back of the queue.

    q.push(index);

This preserves the queue's rotation.

Notice the two possible outcomes after a person's turn:

    If tickets[index] == 0:

        Person leaves permanently.

    If tickets[index] > 0:

        Person goes to the back.

This is exactly the behavior described in the problem.

--------------------------------------------------------------------
7. COMPLETE DRY RUN
--------------------------------------------------------------------

Let's perform a detailed simulation.

INPUT:

    tickets = [2, 3, 2]
    k = 2

INITIAL STATE:

    Queue = [0, 1, 2]

    tickets = [2, 3, 2]

    time = 0

Target person:

    k = 2

------------------------------------------------------------
TURN 1
------------------------------------------------------------

Front person:

    index = 0

Remove person 0.

Queue:

    [1, 2]

Person 0 buys one ticket:

    tickets = [1, 3, 2]

Increment time:

    time = 1

Check:

    tickets[0] == 0? FALSE

Person 0 still needs one ticket.

Reinsert person 0:

    Queue = [1, 2, 0]

------------------------------------------------------------
TURN 2
------------------------------------------------------------

Front person:

    index = 1

Remove person 1.

Queue:

    [2, 0]

Person 1 buys one ticket:

    tickets = [1, 2, 2]

Increment time:

    time = 2

Check:

    tickets[1] == 0? FALSE

Person 1 still needs two tickets.

Reinsert person 1:

    Queue = [2, 0, 1]

------------------------------------------------------------
TURN 3
------------------------------------------------------------

Front person:

    index = 2

Remove person 2.

Queue:

    [0, 1]

Person 2 buys one ticket:

    tickets = [1, 2, 1]

Increment time:

    time = 3

Check:

    tickets[2] == 0? FALSE

Person 2 still needs one ticket.

Reinsert person 2:

    Queue = [0, 1, 2]

------------------------------------------------------------
TURN 4
------------------------------------------------------------

Front person:

    index = 0

Remove person 0.

Queue:

    [1, 2]

Person 0 buys one ticket:

    tickets = [0, 2, 1]

Increment time:

    time = 4

Check:

    tickets[0] == 0? TRUE

But:

    index == k?

    0 == 2

    FALSE

Person 0 has finished, so they leave permanently.

Do NOT reinsert person 0.

Queue remains:

    [1, 2]

------------------------------------------------------------
TURN 5
------------------------------------------------------------

Front person:

    index = 1

Remove person 1.

Queue:

    [2]

Person 1 buys one ticket:

    tickets = [0, 1, 1]

Increment time:

    time = 5

Check:

    tickets[1] == 0? FALSE

Person 1 still needs one ticket.

Reinsert person 1:

    Queue = [2, 1]

------------------------------------------------------------
TURN 6
------------------------------------------------------------

Front person:

    index = 2

Remove person 2.

Queue:

    [1]

Person 2 buys one ticket:

    tickets = [0, 1, 0]

Increment time:

    time = 6

Check:

    tickets[2] == 0? TRUE

And:

    index == k?

    2 == 2

    TRUE

Both conditions are satisfied.

Therefore:

    return time;

    return 6;

FINAL OUTPUT:

    6

We stop immediately.

--------------------------------------------------------------------
8. DRY RUN SUMMARY TABLE
--------------------------------------------------------------------

Input:

    tickets = [2, 3, 2]
    k = 2

    +------+-------------+----------------+-------+
    | Time | Person      | Tickets Left   | Queue |
    +------+-------------+----------------+-------+
    | 0    | Initial     | [2, 3, 2]      | 0,1,2 |
    | 1    | Person 0    | [1, 3, 2]      | 1,2,0 |
    | 2    | Person 1    | [1, 2, 2]      | 2,0,1 |
    | 3    | Person 2    | [1, 2, 1]      | 0,1,2 |
    | 4    | Person 0    | [0, 2, 1]      | 1,2   |
    | 5    | Person 1    | [0, 1, 1]      | 2,1   |
    | 6    | Person 2    | [0, 1, 0]      | STOP  |
    +------+-------------+----------------+-------+

Answer:

    6

--------------------------------------------------------------------
9. WHY DO WE USE ELSE IF?
--------------------------------------------------------------------

Your code:

    if (tickets[index] == 0 && index == k) {
        return time;
    }
    else if (tickets[index] > 0) {
        q.push(index);
    }

Let's understand the two branches.

FIRST BRANCH:

The target person has finished.

Return the answer immediately.

SECOND BRANCH:

The current person still has tickets remaining.

Reinsert them.

What if another person finishes?

For example:

    tickets[index] == 0
    index != k

Neither branch executes.

That is correct!

The person has finished, so they leave the queue permanently.

We should not reinsert them.

The logic handles all three possibilities:

1. Target person finishes -> Return.
2. Non-target person finishes -> Remove permanently.
3. Person still needs tickets -> Reinsert.

This is a clean and correct implementation.

--------------------------------------------------------------------
10. IMPORTANT QUEUE PATTERN
--------------------------------------------------------------------

This problem teaches a reusable simulation pattern.

    POP
      |
      v
    PROCESS
      |
      v
    CHECK COMPLETION
      |
      +------ Finished? ------ Yes ------> Leave queue
      |
      No
      |
      v
    PUSH TO BACK

In code:

    int index = q.front();
    q.pop();

    tickets[index]--;
    time++;

    if (finished_condition) {
        return time;
    }
    else if (tickets[index] > 0) {
        q.push(index);
    }

This pattern appears in many queue-based simulation problems.

Whenever an element:
- Gets processed once,
- May need further processing,
- Returns to the back if unfinished,

a queue is a natural choice.

--------------------------------------------------------------------
11. WHY DO WE USE INDICES INSTEAD OF COPYING TICKET COUNTS?
--------------------------------------------------------------------

Let's explore this decision further.

Suppose we used:

    queue<int> q;

and inserted ticket counts directly:

    q.push(tickets[i]);

Initially:

    q = [2, 3, 2]

Now person 0 buys one ticket:

    q.front() = 2

We could pop it, decrement it, and reinsert 1.

But after several operations, how would we know which queue
element belongs to person k?

The queue would contain remaining ticket counts, not identities.

We would lose the mapping between a person and their original
position.

By storing indices:

    q = [0, 1, 2]

We can always access the corresponding ticket count.

We also know exactly when:

    index == k

This is why index-based queue simulation is especially useful
when the problem asks about a specific participant.

--------------------------------------------------------------------
12. EDGE CASES
--------------------------------------------------------------------

CASE 1: ONLY ONE PERSON

    tickets = [5]
    k = 0

The only person buys five tickets.

Time:

    5

Output:

    5

The queue repeatedly removes and reinserts index 0 until
their remaining count becomes zero.

CASE 2: TARGET PERSON IS FIRST

    tickets = [3, 2, 1]
    k = 0

Person 0 buys one ticket during each of their turns.

Other people may be processed between those turns.

Person 0 finishes on their third turn.

Output:

    7

Explanation:

    Turn 1: Person 0
    Turn 2: Person 1
    Turn 3: Person 2
    Turn 4: Person 0
    Turn 5: Person 1
    Turn 6: Person 2 leaves? They already finished after turn 3.

Correct sequence:

    Turn 1: Person 0
    Turn 2: Person 1
    Turn 3: Person 2
    Turn 4: Person 0
    Turn 5: Person 1
    Turn 6: Person 0

Therefore:

    Output = 6

The key lesson is to follow the actual queue rather than
guessing the answer from the target's position.

CASE 3: TARGET PERSON IS LAST

    tickets = [1, 1, 4]
    k = 2

Person 0 buys one ticket.
Person 1 buys one ticket.
Person 2 buys one ticket.

The first two people leave.

Person 2 continues buying their remaining tickets.

Output:

    6

CASE 4: EVERY PERSON NEEDS ONE TICKET

    tickets = [1, 1, 1]
    k = 1

Person 0 buys one ticket.
Person 1 buys one ticket and finishes.

Output:

    2

CASE 5: EVERYONE NEEDS MULTIPLE TICKETS

    tickets = [3, 3, 3]
    k = 1

Each person receives turns in round-robin order.

Person 1 finishes on their third turn.

Output:

    8

These cases help verify that:
- Finished people leave permanently.
- Unfinished people return to the back.
- The target condition is checked immediately after buying.

--------------------------------------------------------------------
13. TIME COMPLEXITY ANALYSIS
--------------------------------------------------------------------

Let:

    n = number of people
    tickets[i] = number of tickets person i wants

Every person buys exactly tickets[i] tickets if the simulation
continues until everybody finishes.

But we stop earlier when person k finishes.

The total number of operations cannot exceed:

    tickets[0] + tickets[1] + ... + tickets[n - 1]

Therefore, a general upper bound for the simulation is:

    O(sum(tickets))

More precisely, the number of iterations equals the time
at which person k finishes.

Each iteration performs:

    q.front()       -> O(1)
    q.pop()         -> O(1)
    tickets[index]---> O(1)
    time++          -> O(1)
    q.push(index)   -> O(1), amortized

Therefore, each turn takes O(1) time.

Overall:

    TIME COMPLEXITY = O(sum(tickets))

This is a valid worst-case upper bound.

--------------------------------------------------------------------
14. SPACE COMPLEXITY ANALYSIS
--------------------------------------------------------------------

We use:

    queue<int> q;

Initially, the queue contains n indices.

At any point, each person can appear in the queue at most once.

Why?

Because we remove a person before processing them.

After processing:
- They either leave permanently.
- Or they are inserted exactly once at the back.

Therefore, the queue never contains duplicate entries for
the same person.

Maximum queue size:

    n

Thus:

    SPACE COMPLEXITY = O(n)

The tickets vector is provided as input.

Our algorithm modifies it directly but does not create another
array proportional to n.

--------------------------------------------------------------------
15. CAN WE SOLVE THIS WITHOUT A QUEUE?
--------------------------------------------------------------------

Yes!

This is an important interview observation.

The queue simulation is excellent for learning queue behavior,
but we can derive a mathematical solution.

We know:

    tickets[i] = number of turns person i needs.

For the target person k:

    targetTurns = tickets[k]

We need to count how many people are served before the target
person completes their final purchase.

People before k:

    They get a chance during every round in which the target
    still needs a ticket.

But in the final round, the target finishes before people
after k get another turn.

Therefore:

For i <= k:

    contribution = min(tickets[i], tickets[k])

For i > k:

    contribution = min(tickets[i], tickets[k] - 1)

Why?

People before or equal to k can be served in the target's
final round.

People after k cannot receive a turn in that final round,
because the process stops when k finishes.

The mathematical solution is:

    int timeRequiredToBuy(vector<int>& tickets, int k) {
        int time = 0;

        for (int i = 0; i < tickets.size(); i++) {
            if (i <= k) {
                time += min(tickets[i], tickets[k]);
            }
            else {
                time += min(tickets[i], tickets[k] - 1);
            }
        }

        return time;
    }

Its complexity:

    Time:  O(n)
    Space: O(1)

IMPORTANT:

Do not confuse the two approaches.

Your queue implementation simulates every turn.

The mathematical implementation counts how many turns each
person contributes before the target finishes.

Both are correct.

For your current queue practice, your simulation solution
is particularly valuable because it reinforces FIFO behavior.

--------------------------------------------------------------------
16. COMMON MISTAKES TO AVOID
--------------------------------------------------------------------

MISTAKE 1: STORING TICKET COUNTS INSTEAD OF INDICES

This can make it difficult to identify person k.

Use indices when participant identity matters.

MISTAKE 2: FORGETTING TO POP BEFORE PROCESSING

If you never remove the front element, you may repeatedly
process the same person without correctly rotating the queue.

MISTAKE 3: FORGETTING TO REINSERT AN UNFINISHED PERSON

If a person still needs tickets, they must go to the back.

MISTAKE 4: REINSERTING A FINISHED PERSON

If tickets[index] becomes zero, that person must leave.

MISTAKE 5: STOPPING WHEN ANY PERSON FINISHES

Only stop when:

    index == k

AND:

    tickets[index] == 0

MISTAKE 6: INCREMENTING TIME INCORRECTLY

Every successful ticket purchase costs exactly one second.

Therefore, increment time once per processed turn.

MISTAKE 7: CONTINUING AFTER THE TARGET FINISHES

The problem asks for the time until person k completes their
purchase.

Return immediately.

--------------------------------------------------------------------
17. INTERVIEW QUESTIONS AND ANSWERS
--------------------------------------------------------------------

Q1. Why is a queue suitable for this problem?

Because participants are served in FIFO order, and unfinished
participants move to the back.

Q2. What does FIFO mean?

First In, First Out.

The element inserted earliest is removed first.

Q3. Why do we store indices instead of ticket counts?

We need to preserve participant identity and identify
the target person k.

Q4. What happens when a person has no tickets remaining?

They permanently leave the queue.

Q5. Why do we increment time after every purchase?

Each purchase takes exactly one second.

Q6. Why do we check index == k?

Because we only need to stop when the designated target person
has completed their purchase.

Q7. Why do we check tickets[index] == 0?

Because merely reaching person k's turn does not mean they
have finished buying all their tickets.

Q8. What is the time complexity?

O(sum(tickets)) as a worst-case upper bound.

Q9. What is the space complexity?

O(n), because the queue can contain up to n indices.

Q10. Can this problem be solved without a queue?

Yes. We can calculate the contribution of each person's turns
using a mathematical observation in O(n) time and O(1) space.

Q11. Can the queue contain the same person's index more than once?

No. We pop the person before processing and reinsert them
at most once after their turn.

Q12. When should we return the answer?

Immediately after the target person buys their final ticket.

--------------------------------------------------------------------
18. FINAL IMPLEMENTATION — YOUR ORIGINAL SOLUTION
--------------------------------------------------------------------

Your original implementation is correct.

I have retained your variable names and your queue-based
simulation approach.

*/

class Solution {
public:
    int timeRequiredToBuy(vector<int>& tickets, int k) {

        // Queue stores the original indices of people.
        queue<int> q;

        // Total number of people.
        int n = tickets.size();

        // Total elapsed time.
        int time = 0;

        // Index of the person currently being served.
        int index = 0;

        // Insert every person's index into the queue.
        for (int i = 0; i < n; i++) {
            q.push(i);
        }

        // Continue until the target person finishes.
        while (!q.empty()) {

            // Get the person at the front.
            index = q.front();

            // Remove them from the queue for this turn.
            q.pop();

            // They buy exactly one ticket.
            tickets[index]--;

            // One second has passed.
            time++;

            // If the target person has finished, return the time.
            if (tickets[index] == 0 && index == k) {
                return time;
            }

            // If this person still needs tickets,
            // send them to the back of the queue.
            else if (tickets[index] > 0) {
                q.push(index);
            }

            // If tickets[index] == 0 and index != k,
            // the person simply leaves the queue permanently.
        }

        return time;
    }
};

/*
--------------------------------------------------------------------
19. FINAL COMPLEXITY
--------------------------------------------------------------------

TIME:

    O(sum(tickets))

This is the upper bound when simulating all required purchases.

SPACE:

    O(n)

The queue stores at most n participant indices.

--------------------------------------------------------------------
20. REVISION CHECKLIST
--------------------------------------------------------------------

Before considering this problem fully mastered, make sure
you can explain:

[ ] What FIFO means.

[ ] Why a queue is the appropriate data structure.

[ ] Why we store indices instead of ticket counts.

[ ] What q.front() does.

[ ] What q.pop() does.

[ ] What q.push(index) does.

[ ] Why we decrement tickets[index] by exactly one.

[ ] Why we increment time once per turn.

[ ] Why we check both index == k and tickets[index] == 0.

[ ] Why finished non-target participants are not reinserted.

[ ] Why unfinished participants return to the back.

[ ] Why we stop immediately when person k finishes.

[ ] Why the queue contains at most n elements.

[ ] Why the time complexity is O(sum(tickets)).

[ ] How the mathematical O(n) alternative works.

--------------------------------------------------------------------
21. THE BIGGEST LESSON FROM THIS PROBLEM
--------------------------------------------------------------------

This problem is not really about tickets.

It is about simulating a process in which participants
take turns.

The reusable pattern is:

    INITIALIZE QUEUE
           |
           v
    GET FRONT ELEMENT
           |
           v
    REMOVE FRONT ELEMENT
           |
           v
    PROCESS ONE TURN
           |
           v
    CHECK COMPLETION
           |
       +---+---+
       |       |
    FINISHED  NOT FINISHED
       |       |
       v       v
    REMOVE   PUSH BACK
    FOREVER  INTO QUEUE

Remember:

    A queue is especially useful when unfinished elements
    must wait for their next turn.

====================================================================
             ALPHA'S DSA REVISION NOTES — COMPLETE
                LEETCODE 2073
====================================================================
*/
