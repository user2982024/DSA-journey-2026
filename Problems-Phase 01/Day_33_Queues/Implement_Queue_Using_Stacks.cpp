
/*
===============================================================================
                 LEETCODE #232 — IMPLEMENT QUEUE USING STACKS
===============================================================================

Difficulty : Easy
Topic      : Stack / Queue
Pattern    : Data Structure Design + Two Stacks + Lazy Transfer
Language   : C++

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

Design a queue using only two stacks.

A queue follows FIFO:
    First In, First Out

A stack follows LIFO:
    Last In, First Out

Implement these operations:

    push(x) : Insert element x at the rear of the queue.
    pop()   : Remove and return the front element.
    peek()  : Return the front element without removing it.
    empty() : Return true if the queue contains no elements.

The challenge is to make two LIFO stacks behave like one FIFO queue.

LeetCode guarantees that pop() and peek() are called on a non-empty queue.

===============================================================================
2. UNDERSTANDING THE CORE DIFFERENCE
===============================================================================

STACK — LIFO

    Push: 10, then 20, then 30

    Bottom [10, 20, 30] Top

    The first value removed is 30.

QUEUE — FIFO

    Enqueue: 10, then 20, then 30

    Front [10, 20, 30] Rear

    The first value removed is 10.

Our task is to reverse the stack's removal order so that the oldest
inserted value becomes available first.

===============================================================================
3. WHY TWO STACKS?
===============================================================================

We use two stacks:

    input  : Stores newly pushed elements.
    output : Supplies the front element for pop() and peek().

The key property of a stack is that transferring all elements from one
stack to another reverses their order.

Example:

    input stack (top on right):

        [10, 20, 30]   top = 30

    Transfer input -> output:

        output (top on right):

        [30, 20, 10]   top = 10

The oldest inserted element, 10, is now at the top of output.

That gives us FIFO behavior.

===============================================================================
4. THE MOST IMPORTANT DESIGN DECISION — LAZY TRANSFER
===============================================================================

We do NOT transfer elements on every pop() or peek().

We transfer only when:

    output.empty() == true

Why?

Suppose output contains:

    output: [30, 20, 10]   top = 10

These values are already arranged in the correct removal order.
New values may meanwhile arrive in input:

    input:  [40, 50]       top = 50

The queue's correct removal order is:

    10, 20, 30, 40, 50

We must remove 10, 20, and 30 from output before transferring 40 and 50.
If we transferred new values while output still contained older values,
we could disturb the FIFO order.

Therefore:

    If output is NOT empty:
        pop() and peek() use output directly.

    If output IS empty:
        transfer every value from input to output.

This is called lazy transfer: do the transfer only when it is needed.

===============================================================================
5. STEP-BY-STEP ALGORITHM
===============================================================================

A) push(x)

    1. Push x onto input.
    2. Do not transfer anything.

    Why?
    input stores newly arriving elements. Their order will be reversed
    later when they need to become available for removal.

B) pop()

    1. If output is empty, transfer all elements from input to output.
    2. Read output.top().
    3. Remove that top element.
    4. Return the removed value.

C) peek()

    1. If output is empty, transfer all elements from input to output.
    2. Return output.top().
    3. Do not remove it.

D) empty()

    The queue is empty only if BOTH stacks are empty:

        input.empty() && output.empty()

===============================================================================
6. YOUR ACCEPTED C++ IMPLEMENTATION
===============================================================================

The implementation below preserves the code you submitted.
The comments explain the purpose of each operation.

*/

#include <iostream>
#include <stack>
using namespace std;

class MyQueue {
public:
    // Stores newly inserted elements.
    stack<int> input;

    // Stores elements in queue-removal order.
    stack<int> output;

    MyQueue() {

    }

    // Insert an element at the rear of the queue.
    void push(int x) {
        input.push(x);
    }

    // Remove and return the front element.
    int pop() {

        // Transfer only when output has no element ready.
        if (output.empty()) {

            // Reversing the input stack exposes the oldest
            // inserted element at the top of output.
            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }

        int val = output.top();
        output.pop();

        return val;
    }

    // Return the front element without removing it.
    int peek() {

        // Prepare output only if it is currently empty.
        if (output.empty()) {

            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }

        return output.top();
    }

    // The queue is empty only when both stacks are empty.
    bool empty() {
        return input.empty() && output.empty();
    }
};

/*
===============================================================================
7. COMPLETE DRY RUN
===============================================================================

Operations:

    push(10)
    push(20)
    push(30)
    peek()
    pop()
    push(40)
    pop()
    pop()
    pop()
    empty()

We show stack contents from bottom to top.
The RIGHTMOST value is the top of each stack.

INITIAL STATE:

    input  = []
    output = []

------------------------------------------------------------
OPERATION 1: push(10)
------------------------------------------------------------

    input.push(10)

    input  = [10]
    output = []

No transfer occurs.

------------------------------------------------------------
OPERATION 2: push(20)
------------------------------------------------------------

    input.push(20)

    input  = [10, 20]
    output = []

------------------------------------------------------------
OPERATION 3: push(30)
------------------------------------------------------------

    input.push(30)

    input  = [10, 20, 30]
    output = []

The oldest value, 10, is currently at the bottom of input.
It is not yet ready to be popped from the queue.

------------------------------------------------------------
OPERATION 4: peek()
------------------------------------------------------------

output is empty, so transfer all values.

Transfer sequence:

    Move 30:
        input  = [10, 20]
        output = [30]

    Move 20:
        input  = [10]
        output = [30, 20]

    Move 10:
        input  = []
        output = [30, 20, 10]

Now output.top() is 10.

    peek() returns 10.

IMPORTANT:
peek() does not remove 10.

State remains:

    input  = []
    output = [30, 20, 10]

------------------------------------------------------------
OPERATION 5: pop()
------------------------------------------------------------

output is NOT empty.

Therefore, no transfer is needed.

    val = output.top() = 10
    output.pop()

    pop() returns 10.

State:

    input  = []
    output = [30, 20]

------------------------------------------------------------
OPERATION 6: push(40)
------------------------------------------------------------

New values always enter input.

    input.push(40)

State:

    input  = [40]
    output = [30, 20]

The queue's removal order is still:

    20, 30, 40

The older values in output must be removed first.

------------------------------------------------------------
OPERATION 7: pop()
------------------------------------------------------------

output is not empty.

Remove 20.

    pop() returns 20.

State:

    input  = [40]
    output = [30]

------------------------------------------------------------
OPERATION 8: pop()
------------------------------------------------------------

Remove 30.

    pop() returns 30.

State:

    input  = [40]
    output = []

------------------------------------------------------------
OPERATION 9: pop()
------------------------------------------------------------

Now output is empty.

Transfer input to output:

    input  = []
    output = [40]

Remove 40.

    pop() returns 40.

State:

    input  = []
    output = []

------------------------------------------------------------
OPERATION 10: empty()
------------------------------------------------------------

    input.empty()  == true
    output.empty() == true

Therefore:

    empty() returns true.

FINAL REMOVAL ORDER:

    10, 20, 30, 40

This is FIFO order, even though both underlying structures are stacks.

===============================================================================
8. UNDERSTANDING EACH METHOD IN DETAIL
===============================================================================

A) CONSTRUCTOR

    MyQueue() {

    }

The constructor creates an empty queue.
Both stack members are default-constructed and therefore start empty.

B) push(int x)

    void push(int x) {
        input.push(x);
    }

This is deliberately simple.

Every new element is pushed onto input.
We do not need to inspect output or move any existing elements.

Time complexity: O(1).

C) pop()

    int pop() {
        if (output.empty()) {
            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }

        int val = output.top();
        output.pop();
        return val;
    }

The conditional transfer prepares the oldest available element.

After preparation, output.top() is the queue front.

We save its value, remove it, and return it.

A single call may transfer many elements, so one individual call can
take O(n) time. Across a sequence of operations, however, pop() is
O(1) amortized.

D) peek()

    int peek() {
        if (output.empty()) {
            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }

        return output.top();
    }

It uses the same preparation step as pop().

The difference is that peek() does NOT call output.pop().
The front value remains available for the next operation.

E) empty()

    bool empty() {
        return input.empty() && output.empty();
    }

Checking only one stack would be incorrect.

For example:

    input  = [40]
    output = []

The output stack is empty, but the queue is NOT empty.

Both stacks must be empty for the queue itself to be empty.

===============================================================================
9. THE KEY INVARIANT
===============================================================================

An invariant is a condition that must remain true throughout the
algorithm.

Our central invariant:

    If output is non-empty, output.top() is the oldest element
    currently waiting to be removed from the queue.

Why does this remain true?

1. New elements are pushed only into input.
2. We transfer input to output only when output is empty.
3. The transfer reverses input's order.
4. Therefore, the oldest element in input becomes output.top().
5. We remove elements from output until it becomes empty.
6. Only then can the next batch be transferred.

This preserves FIFO order.

===============================================================================
10. TIME COMPLEXITY — DETAILED AMORTIZED ANALYSIS
===============================================================================

Let m be the total number of queue operations and n the number of
elements inserted.

push():
    O(1)

    One stack push.

pop():
    O(1) amortized.
    O(n) worst case for one individual call if it triggers a transfer.

peek():
    O(1) amortized.
    O(n) worst case for one individual call if it triggers a transfer.

empty():
    O(1)

WHY ARE pop() AND peek() O(1) AMORTIZED?

Consider one element x.

It can undergo these actions:

    1. It is pushed into input exactly once.
    2. It is transferred from input to output at most once.
    3. It is removed from output at most once.

It never moves back from output to input.

Therefore, for n inserted elements:

    At most n pushes into input.
    At most n transfers into output.
    At most n removals from output.

Total stack work over the entire sequence is O(n).

If m operations are performed, the total work is O(m), so the
amortized cost per operation is O(1).

IMPORTANT DISTINCTION:

    Worst-case time for one pop()/peek(): O(n)
    Amortized time per operation:          O(1)

Do not describe every individual pop() as worst-case O(1).

===============================================================================
11. SPACE COMPLEXITY
===============================================================================

Both stacks together store all elements that have been inserted but
not yet removed.

In the worst case, n elements are present.

    input  space: O(n)
    output space: O(n)

Combined auxiliary space:

    O(n)

The two stacks do not each necessarily contain n elements at the
same time; their combined number of stored elements is at most n.

===============================================================================
12. EDGE CASES
===============================================================================

1. Initially empty queue

    input  = []
    output = []

    empty() returns true.

2. One inserted element

    push(7)
    peek() returns 7
    pop() returns 7
    empty() returns true

3. Several pushes followed by one pop

    push(1), push(2), push(3), pop()

    Returns 1.

4. Repeated peek calls

    push(5), push(6), peek(), peek()

    Both peek calls return 5.
    The element is not removed.

5. Push while output still contains older elements

    push(1), push(2), pop(), push(3)

    The next pop returns 2, not 3.

6. Input and output both contain elements

    input  = [4, 5]       top = 5
    output = [3, 2]       top = 2

    The next removal is 2.
    Newer input elements must wait until output is empty.

7. All elements removed

    After the final pop, both stacks are empty.
    empty() returns true.

LeetCode guarantees pop() and peek() are not called when the queue is
empty. A production implementation should add explicit error handling
for those cases.

===============================================================================
13. COMMON WRONG APPROACHES
===============================================================================

MISTAKE 1: Always transfer input to output.

If output already contains older elements, transferring newer elements
at the wrong time can break the queue order.

Correct rule:

    Transfer only if output.empty().

MISTAKE 2: Push new elements into output.

New elements belong in input. output is reserved for the current
removal-order batch.

MISTAKE 3: Check only output.empty() in empty().

The queue can contain elements in input even when output is empty.

Correct:

    return input.empty() && output.empty();

MISTAKE 4: Remove the element during peek().

peek() only observes the front element.

It must not remove it.

MISTAKE 5: Claim worst-case O(1) for every pop().

A transfer-triggering call can move n elements.
The correct analysis is O(1) amortized.

===============================================================================
14. CORRECTNESS ARGUMENT
===============================================================================

We want to show that the implementation always removes elements in
the same order in which they were inserted.

Initially, both stacks are empty, so the queue order is correct.

When push(x) is called, x is placed in input. It is newer than every
element already inserted, so keeping it in the incoming stack is valid.

When output is non-empty, its top is the oldest element waiting for
removal. pop() removes that element, and peek() observes it without
changing the queue.

When output becomes empty, all elements in the previous output batch
have already been removed. We transfer the remaining input elements
to output. A stack transfer reverses their order, placing the oldest
remaining inserted element at output.top().

Thus, the next pop() again removes the oldest remaining element.

By repeating this reasoning for every operation, FIFO order is
preserved. Therefore, the implementation correctly simulates a queue.

===============================================================================
15. INTERVIEW EXPLANATION
===============================================================================

A concise way to explain this solution to an interviewer:

"I use two stacks, input and output, to implement a FIFO queue.

New elements are pushed onto input. For pop and peek, if output is
empty, I transfer all elements from input to output. This reverses
their order and makes the oldest inserted element available at the
top of output.

If output already contains elements, I use it directly. This is
important because older elements in output must be removed before
newer elements in input.

The empty operation returns true only when both stacks are empty.

Push and empty take O(1) time. Pop and peek take O(1) amortized time:
each element is pushed into input once, transferred at most once,
and popped from output once. The space complexity is O(n)."

===============================================================================
16. INTERVIEW FOLLOW-UP QUESTIONS
===============================================================================

Q1. Why are two stacks sufficient to implement a queue?

Answer:
Transferring all elements from one stack to another reverses their
order. This makes the oldest inserted element accessible first.

Q2. Why do we transfer only when output is empty?

Answer:
Because output already contains older elements in the correct
removal order. Transferring newer elements before those are removed
would violate FIFO order.

Q3. Can one pop() operation take O(n)?

Answer:
Yes. If output is empty and input contains n elements, the call
transfers all n elements before removing one.

Q4. Why is pop() still O(1) amortized?

Answer:
Each element is transferred from input to output at most once and
removed once. The total work over many operations is linear.

Q5. What is the difference between peek() and pop()?

Answer:
Both prepare output if necessary. peek() returns output.top()
without removing it. pop() removes and returns that value.

Q6. Why does empty() check both stacks?

Answer:
An element may be waiting in either stack. The queue is empty only
when both stacks are empty.

Q7. What happens if we push a new element while output is non-empty?

Answer:
The new element goes into input. It waits until all older elements
in output have been removed.

===============================================================================
17. WHAT THIS PROBLEM TEACHES
===============================================================================

1. DATA STRUCTURE ADAPTATION

   One data structure can be implemented using another by carefully
   managing the order of operations.

2. STACK ORDER REVERSAL

   Moving elements from one stack to another reverses their order.

3. FIFO VS LIFO

   Understanding the behavioral difference between queues and stacks.

4. LAZY OPERATIONS

   Perform expensive work only when it is needed.

5. INVARIANTS

   Maintain a clear rule about what the top of output represents.

6. AMORTIZED ANALYSIS

   A single operation can be expensive while the average cost across
   a sequence of operations remains constant.

===============================================================================
18. RELATED PROBLEMS AND PATTERNS
===============================================================================

LeetCode #225 — Implement Stack using Queues
    Reverse the design challenge: implement LIFO behavior using queues.

LeetCode #933 — Number of Recent Calls
    Queue + Sliding Time Window.

LeetCode #1700 — Number of Students Unable to Eat Lunch
    Queue Simulation.

General lesson:

    When a problem asks you to implement one data structure using
    another, identify the ordering rule first.

    Ask:
        What order does the required structure need?
        What order does the available structure provide?
        Can transferring or rotating elements bridge the difference?

===============================================================================
19. FINAL REVISION CHECKLIST
===============================================================================

[ ] I understand FIFO and LIFO.
[ ] I can explain why two stacks are used.
[ ] I understand why input receives every new element.
[ ] I understand how transferring reverses order.
[ ] I understand why transfer happens only when output is empty.
[ ] I know why peek() does not remove the front element.
[ ] I know why empty() checks both stacks.
[ ] I can explain O(1) amortized complexity.
[ ] I can dry-run a sequence where input and output both contain values.
[ ] I can explain this solution in an interview without reading the code.

===============================================================================
20. FINAL TAKEAWAY
===============================================================================

The central idea is not merely "use two stacks."

It is:

    input receives new elements.
    output serves the oldest elements.
    transfer only when output is empty.

Every element enters input once, transfers to output at most once,
and leaves output once.

Therefore:

    push()  : O(1)
    pop()   : O(1) amortized
    peek()  : O(1) amortized
    empty() : O(1)

    Space   : O(n)

The most important lesson:

    LAZY TRANSFER PRESERVES FIFO ORDER WHILE KEEPING THE
    AMORTIZED COST OF EACH QUEUE OPERATION CONSTANT.

===============================================================================
                         END OF DOCUMENTATION
===============================================================================
*/
