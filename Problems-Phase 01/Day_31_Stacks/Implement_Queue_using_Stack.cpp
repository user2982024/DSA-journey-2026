
/*
====================================================================
DSA DAY 31 — PROBLEM SOLVING RECORD
====================================================================

PROBLEM:
LeetCode #232 — Implement Queue using Stacks

DIFFICULTY:
Easy

TOPIC:
Stack | Queue | Data Structure Design | Amortized Analysis

STATUS:
Successfully solved and understood.

====================================================================
1. PROBLEM STATEMENT
====================================================================

We are required to implement a FIFO (First In, First Out)
queue using only standard stack operations.

We must implement the following four methods:

1. push(int x)
   Inserts element x at the back of the queue.

2. pop()
   Removes the element from the front of the queue
   and returns it.

3. peek()
   Returns the element at the front of the queue
   without removing it.

4. empty()
   Returns true if the queue contains no elements.
   Otherwise, returns false.

IMPORTANT:

A queue follows FIFO:

    First In, First Out.

A stack follows LIFO:

    Last In, First Out.

The challenge is to use stacks to reproduce queue behavior.

====================================================================
2. UNDERSTANDING THE DIFFERENCE BETWEEN STACK AND QUEUE
====================================================================

QUEUE:

    Front -> [10, 20, 30] <- Back

    The first inserted element (10) must be removed first.

STACK:

    Bottom -> [10, 20, 30] <- Top

    The last inserted element (30) must be removed first.

PROBLEM:

How can we use two LIFO stacks to implement FIFO behavior?

====================================================================
3. INITIAL PROBLEM-SOLVING THOUGHT PROCESS
====================================================================

We first understood that a single stack reverses the
order of elements.

For example:

    Push 10
    Push 20
    Push 30

The stack becomes:

    Bottom: 10
    Middle: 20
    Top:    30

If we pop now, we get 30.

But a queue requires 10 to be removed first.

Therefore, we need a way to reverse the order.

This led us to the TWO-STACK APPROACH.

====================================================================
4. OPTIMIZED APPROACH — TWO STACKS
====================================================================

We create two stacks:

    stack<int> input;
    stack<int> output;

RESPONSIBILITIES:

INPUT STACK:

    Receives all newly inserted elements.

    Its top represents the newest element (back of queue).

OUTPUT STACK:

    Provides the oldest element at its top.

    Its top represents the front of the queue.

THE MAIN IDEA:

Whenever we need to access the front element and output
is empty, transfer all elements from input to output.

During this transfer, the order gets reversed.

Example:

Input:

    Bottom -> [10, 20, 30] <- Top

Transfer elements:

    30 moves first.
    20 moves second.
    10 moves last.

Output:

    Bottom -> [30, 20, 10] <- Top

Now 10 is at the top of output.

Therefore, we can remove 10 first, exactly like a queue.

IMPORTANT RULE:

We transfer elements from input to output ONLY when
output is empty.

We do not transfer elements when output already
contains elements.

WHY?

Because output already contains older queue elements
that must be removed before newer elements.

====================================================================
5. IMPLEMENTING push(int x)
====================================================================

REQUIREMENT:

Insert a new element at the back of the queue.

Since input represents the incoming elements, we
simply push the new element into input.

IMPLEMENTATION:

    void push(int x) {
        input.push(x);
    }

TIME COMPLEXITY:

    O(1)

====================================================================
6. IMPLEMENTING pop()
====================================================================

REQUIREMENT:

Remove and return the front element of the queue.

IMPORTANT OBSERVATION:

The front element is available at output.top().

However, output might be empty.

Therefore:

    1. Check whether output is empty.
    2. If empty, transfer all elements from input.
    3. The oldest element will now be at output.top().
    4. Store that element.
    5. Remove it.
    6. Return it.

TRANSFER OPERATION:

    while (!input.empty()) {
        output.push(input.top());
        input.pop();
    }

WHY DOES THIS WORK?

Because moving elements from one stack to another
reverses their order.

IMPLEMENTATION:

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

IMPORTANT:

LeetCode guarantees that pop() is called on a non-empty
queue, so output.top() is valid after the transfer.

====================================================================
7. IMPLEMENTING peek()
====================================================================

REQUIREMENT:

Return the front element without removing it.

The logic is almost identical to pop().

    1. Check whether output is empty.
    2. If empty, transfer input into output.
    3. Return output.top().

DIFFERENCE BETWEEN pop() AND peek():

    pop():
        Returns the front element AND removes it.

    peek():
        Returns the front element WITHOUT removing it.

IMPLEMENTATION:

    int peek() {

        if (output.empty()) {

            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }

        return output.top();
    }

====================================================================
8. IMPLEMENTING empty()
====================================================================

REQUIREMENT:

Return true if the queue is empty.

IMPORTANT OBSERVATION:

The queue has two stacks.

If either stack contains at least one element,
the queue is not empty.

The queue is empty ONLY when both stacks are empty.

TRUTH TABLE:

    input       output       Queue Empty?

    Empty       Empty        TRUE

    Non-empty   Empty        FALSE

    Empty       Non-empty   FALSE

    Non-empty   Non-empty   FALSE

IMPLEMENTATION:

    bool empty() {
        return input.empty() && output.empty();
    }

====================================================================
9. COMPLETE DRY RUN
====================================================================

Let's execute the following operations:

    push(10)
    push(20)
    push(30)
    pop()
    push(40)
    peek()
    pop()
    empty()

------------------------------------------------------------
OPERATION 1: push(10)
------------------------------------------------------------

10 is inserted into input.

    input  = [10]
    output = []

------------------------------------------------------------
OPERATION 2: push(20)
------------------------------------------------------------

20 is inserted into input.

    input  = [10, 20]
    output = []

------------------------------------------------------------
OPERATION 3: push(30)
------------------------------------------------------------

30 is inserted into input.

    input  = [10, 20, 30]
    output = []

------------------------------------------------------------
OPERATION 4: pop()
------------------------------------------------------------

Output is empty.

Therefore, transfer all elements from input to output.

Transfer order:

    30
    20
    10

After transfer:

    input  = []
    output = [30, 20, 10]

The top of output is 10.

Therefore:

    val = 10

Remove 10.

RETURN VALUE:

    10

New state:

    input  = []
    output = [30, 20]

------------------------------------------------------------
OPERATION 5: push(40)
------------------------------------------------------------

40 is inserted into input.

IMPORTANT:

We do not disturb output because it already contains
older queue elements.

    input  = [40]
    output = [30, 20]

------------------------------------------------------------
OPERATION 6: peek()
------------------------------------------------------------

Output is not empty.

Therefore, no transfer is required.

Return:

    output.top() = 20

The element 20 is NOT removed.

State remains:

    input  = [40]
    output = [30, 20]

------------------------------------------------------------
OPERATION 7: pop()
------------------------------------------------------------

Output is not empty.

Therefore, remove its top element.

RETURN VALUE:

    20

New state:

    input  = [40]
    output = [30]

------------------------------------------------------------
OPERATION 8: empty()
------------------------------------------------------------

Check:

    input.empty()  = false
    output.empty() = false

Therefore:

    false && false = false

RETURN VALUE:

    false

====================================================================
10. WHY DO WE TRANSFER ONLY WHEN OUTPUT IS EMPTY?
====================================================================

This is one of the most important concepts in this problem.

Consider:

    input  = [40]
    output = [30, 20]

The top of output is 20.

The queue's logical order is:

    Front -> 20, 30, 40 <- Back

If we transfer 40 into output while output already contains
20 and 30, we would disturb the correct FIFO order.

Therefore, we wait until output becomes empty.

Only then do we transfer all remaining input elements.

This preserves the original queue order.

====================================================================
11. AMORTIZED TIME COMPLEXITY ANALYSIS
====================================================================

push():

    One stack push operation.

    O(1)

pop():

    In the worst case, transferring elements may take O(n).

    However, each element moves from input to output
    at most once.

    Once transferred, it is removed from output without
    being transferred back.

    Therefore, amortized complexity = O(1).

peek():

    May also trigger a transfer costing O(n).

    However, each element can participate in that transfer
    only once throughout its lifetime.

    Therefore, amortized complexity = O(1).

empty():

    Checks whether two stacks are empty.

    O(1)

SUMMARY:

    push()  -> O(1)
    pop()    -> O(1) amortized
    peek()   -> O(1) amortized
    empty()  -> O(1)

IMPORTANT INTERVIEW CONCEPT:

A single pop() or peek() operation can take O(n) time
when it triggers a transfer.

But over a sequence of operations, each element is
transferred at most once.

That is why we describe the complexity as AMORTIZED O(1).

====================================================================
12. SPACE COMPLEXITY
====================================================================

We maintain two stacks.

In the worst case, all n elements are stored between
the two stacks.

Therefore:

    Auxiliary Space Complexity = O(n)

====================================================================
13. COMMON MISTAKES AND HOW WE AVOIDED THEM
====================================================================

MISTAKE 1:

Transferring elements from input to output on every
pop() or peek() operation.

CORRECTION:

Transfer only when output is empty.

------------------------------------------------------------

MISTAKE 2:

Pushing new elements into output.

CORRECTION:

Always insert new elements into input.

------------------------------------------------------------

MISTAKE 3:

Removing an element inside peek().

CORRECTION:

peek() only returns output.top().

It must not call output.pop().

------------------------------------------------------------

MISTAKE 4:

Checking only one stack inside empty().

CORRECTION:

Both stacks must be empty for the queue to be empty.

------------------------------------------------------------

MISTAKE 5:

Not understanding why the transfer reverses the order.

CORRECTION:

The input stack is LIFO.

Moving its elements one by one into another LIFO stack
reverses their order.

====================================================================
14. FINAL ACCEPTED IMPLEMENTATION
====================================================================

#include <stack>
using namespace std;

class MyQueue {
public:

    stack<int> input;
    stack<int> output;

    MyQueue() {

    }

    void push(int x) {
        input.push(x);
    }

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

    int peek() {

        if (output.empty()) {

            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }

        return output.top();
    }

    bool empty() {

        return input.empty() && output.empty();
    }
};

====================================================================
15. IMPORTANT INTERVIEW TAKEAWAYS
====================================================================

1. A queue can be implemented using two stacks.

2. Two stack reversals allow us to reproduce FIFO behavior.

3. Separate insertion and removal responsibilities.

4. Transfer elements only when the output stack is empty.

5. Understand the difference between pop() and peek().

6. Learn amortized complexity instead of analyzing
   only the worst case of one operation.

7. Data structure design questions test how well we
   understand the behavior of fundamental data structures.

====================================================================
16. FINAL REFLECTION
====================================================================

This problem helped us understand how two stacks can
simulate a queue.

The most important breakthrough was understanding
that we do not need to reverse the entire queue on
every operation.

Instead, we reverse the elements only when necessary.

This allows us to achieve amortized O(1) time for
push(), pop(), and peek().

FINAL RESULT:

    Successfully solved LeetCode #232.

    push()  -> O(1)
    pop()    -> O(1) amortized
    peek()   -> O(1) amortized
    empty()  -> O(1)

    Space Complexity -> O(n)

====================================================================
END OF PROBLEM RECORD
====================================================================
*/
