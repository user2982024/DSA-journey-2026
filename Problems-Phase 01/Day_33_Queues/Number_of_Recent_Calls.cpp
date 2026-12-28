/*
===============================================================================
LEETCODE #933 — NUMBER OF RECENT CALLS
C++ REVISION NOTES | QUEUE | SLIDING WINDOW | TIME-BASED WINDOW
===============================================================================

1. PROBLEM STATEMENT
-------------------------------------------------------------------------------

Implement a class called RecentCounter.

Every time ping(t) is called, a request arrives at timestamp t.

Return the number of requests received during the inclusive time interval:

                         [t - 3000, t]

Both endpoints are included.

Example:

    ping(1)     -> 1
    ping(100)   -> 2
    ping(3001)  -> 3
    ping(3002)  -> 3

Explanation:

    ping(1):
        Window = [-2999, 1]
        Requests = [1]
        Answer = 1

    ping(100):
        Window = [-2900, 100]
        Requests = [1, 100]
        Answer = 2

    ping(3001):
        Window = [1, 3001]
        Requests = [1, 100, 3001]
        Answer = 3

        Timestamp 1 is exactly at the left boundary.
        It MUST remain because the interval is inclusive.

    ping(3002):
        Window = [2, 3002]
        Requests = [100, 3001, 3002]
        Answer = 3

        Timestamp 1 is now outside the window and must be removed.


2. UNDERSTANDING THE TIME WINDOW
-------------------------------------------------------------------------------

For every call ping(t), calculate:

    leftBoundary = t - 3000

A timestamp x is valid when:

    x >= t - 3000
    x <= t

Because timestamps arrive in increasing order, the upper boundary is
automatically satisfied.

We only need to remove timestamps that are too old:

    timestamp < t - 3000

IMPORTANT:

    timestamp == t - 3000  -> KEEP
    timestamp <  t - 3000  -> REMOVE

This is why the condition uses '<' and NOT '<='.


3. WHICH DATA STRUCTURE SHOULD WE USE?
-------------------------------------------------------------------------------

We need to:

    1. Insert new timestamps.
    2. Access the oldest timestamp.
    3. Remove expired timestamps.
    4. Count the remaining timestamps.

The timestamps arrive in increasing order:

    1, 100, 3001, 3002, ...

Therefore:

    Oldest timestamp -> FRONT
    Newest timestamp -> BACK

A QUEUE is the natural data structure.

Queue follows FIFO:

    First In, First Out

C++ operations:

    queue<int> q;

    q.push(value);  // Insert at back
    q.front();      // Read oldest element
    q.pop();        // Remove oldest element
    q.size();       // Number of elements
    q.empty();      // Check whether queue is empty


4. WHY A QUEUE WORKS SO WELL
-------------------------------------------------------------------------------

Imagine:

    FRONT -> [1, 100, 3001, 3002] <- BACK

Current timestamp:

    t = 3002

Left boundary:

    3002 - 3000 = 2

Timestamp 1 is expired.

Remove it:

    FRONT -> [100, 3001, 3002] <- BACK

Now the front is 100.

Since 100 is valid, all timestamps after it are also valid.

WHY?

Because timestamps arrive in increasing order.

This is the important observation:

    If the oldest timestamp is valid, every newer timestamp is valid too.

We never need to inspect the entire queue.


5. PATTERN RECOGNITION
-------------------------------------------------------------------------------

This problem combines:

    A. QUEUE
       Insert at the back and remove from the front.

    B. SLIDING WINDOW
       The valid time interval moves forward with every new request.

At timestamp t:

    Window = [t - 3000, t]

At a later timestamp:

    Window = [new_t - 3000, new_t]

As time moves forward:
- Old timestamps expire.
- New timestamps enter.
- Expired timestamps leave from the front.

This is a TIME-BASED SLIDING WINDOW.

It is different from a fixed-size sliding window.

Fixed-size window:
    Keep the last k elements.

Time-based window:
    Keep all elements whose timestamps belong to a time interval.

The number of elements in this problem can vary.


6. STEP-BY-STEP ALGORITHM
-------------------------------------------------------------------------------

STEP 1:

    q.push(t);

Insert the current timestamp.

Why first?

Because the current request belongs to the interval [t - 3000, t].

STEP 2:

Remove timestamps that are strictly older than the left boundary:

    while (q.front() < t - 3000) {
        q.pop();
    }

Why while?

Because several timestamps may have expired.

STEP 3:

    return q.size();

After cleanup, every timestamp remaining in the queue is valid.

Therefore, the queue size is the answer.


7. YOUR ACCEPTED C++ IMPLEMENTATION
-------------------------------------------------------------------------------
*/

#include <iostream>
#include <queue>
using namespace std;

class RecentCounter {
public:
    // Stores timestamps in chronological order.
    // Front = oldest timestamp.
    // Back  = newest timestamp.
    queue<int> q;

    // Creates an empty RecentCounter object.
    RecentCounter() {

    }

    // Returns the number of requests in [t - 3000, t].
    int ping(int t) {

        // STEP 1:
        // Insert the current request.
        q.push(t);

        // STEP 2:
        // Remove all timestamps strictly older than t - 3000.
        //
        // '<' is important because the left boundary is inclusive.
        while (q.front() < t - 3000) {
            q.pop();
        }

        // STEP 3:
        // All remaining timestamps belong to the current window.
        return q.size();
    }
};

/*
===============================================================================
8. EXPLANATION OF EVERY IMPORTANT LINE
===============================================================================

A. queue<int> q;

Stores timestamps that are still relevant.

Example:

    q = [100, 500, 1200]

The oldest timestamp is 100.

B. RecentCounter() {}

The constructor runs when the object is created.

The queue is automatically initialized as empty.

C. q.push(t);

Inserts the current timestamp at the back.

D. q.front()

Returns the oldest timestamp without removing it.

E. q.front() < t - 3000

Checks whether the oldest timestamp is outside the valid window.

Example:

    t = 4000
    Left boundary = 1000

    q.front() = 999
        999 < 1000 -> expired

    q.front() = 1000
        1000 < 1000 -> false -> keep it

    q.front() = 1001
        1001 < 1000 -> false -> keep it

F. q.pop();

Removes the front timestamp.

In C++, queue::pop() returns void.

G. while(...)

Removes every expired timestamp, not just one.

H. return q.size();

Returns the number of valid timestamps.


9. WHAT HAPPENS DURING EVERY PING?
-------------------------------------------------------------------------------

Every call follows this sequence:

    New request arrives
             |
             v
        q.push(t)
             |
             v
    Calculate left boundary
             |
             v
    Remove expired timestamps
             |
             v
    Count remaining timestamps
             |
             v
       return q.size()


10. COMPLETE DRY RUN
-------------------------------------------------------------------------------

Calls:

    ping(1)
    ping(100)
    ping(3001)
    ping(3002)


CALL 1: ping(1)

Before call:

    Queue = []

Current timestamp:

    t = 1

Left boundary:

    1 - 3000 = -2999

Insert 1:

    Queue = [1]

Check:

    1 < -2999 ?

    No.

Nothing is removed.

Final queue:

    [1]

Return:

    1


CALL 2: ping(100)

Before call:

    Queue = [1]

Current timestamp:

    t = 100

Left boundary:

    100 - 3000 = -2900

Insert 100:

    Queue = [1, 100]

Check:

    1 < -2900 ?

    No.

Final queue:

    [1, 100]

Return:

    2


CALL 3: ping(3001)

Before call:

    Queue = [1, 100]

Current timestamp:

    t = 3001

Left boundary:

    3001 - 3000 = 1

Insert 3001:

    Queue = [1, 100, 3001]

Check:

    1 < 1 ?

    No.

Timestamp 1 is exactly at the left boundary.

It MUST remain.

Final queue:

    [1, 100, 3001]

Return:

    3


CALL 4: ping(3002)

Before call:

    Queue = [1, 100, 3001]

Current timestamp:

    t = 3002

Left boundary:

    3002 - 3000 = 2

Insert 3002:

    Queue = [1, 100, 3001, 3002]

Check:

    1 < 2 ?

    Yes.

Remove 1.

Queue:

    [100, 3001, 3002]

Check again:

    100 < 2 ?

    No.

Stop.

Final queue:

    [100, 3001, 3002]

Return:

    3


TRACE TABLE:

+------+-------+----------------+-------------------------+--------+
| Call | t     | Left boundary | Queue after cleanup    | Return |
+------+-------+----------------+-------------------------+--------+
| 1    | 1     | -2999          | [1]                     | 1      |
| 2    | 100   | -2900          | [1, 100]                | 2      |
| 3    | 3001  | 1              | [1, 100, 3001]          | 3      |
| 4    | 3002  | 2              | [100, 3001, 3002]       | 3      |
+------+-------+----------------+-------------------------+--------+


11. IMPORTANT BOUNDARY DRY RUN
-------------------------------------------------------------------------------

Suppose:

    Queue = [100, 1500, 2500]

Now:

    ping(3100)

Insert 3100:

    Queue = [100, 1500, 2500, 3100]

Left boundary:

    3100 - 3000 = 100

Window:

    [100, 3100]

Check:

    100 < 100 ?

    FALSE.

Timestamp 100 stays.

Final queue:

    [100, 1500, 2500, 3100]

Return:

    4

If we had used:

    while (q.front() <= t - 3000)

then timestamp 100 would be removed incorrectly.

MEMORIZE:

    Remove when timestamp < leftBoundary.
    Keep when timestamp == leftBoundary.


12. QUEUE INVARIANTS
-------------------------------------------------------------------------------

INVARIANT 1 — CHRONOLOGICAL ORDER

The queue always stores timestamps in increasing order.

Why?

Calls arrive in increasing order and every new timestamp is pushed at the back.

INVARIANT 2 — OLDEST AT THE FRONT

The front is always the oldest retained timestamp.

INVARIANT 3 — POST-CLEANUP VALIDITY

After the while loop, every timestamp belongs to:

    [t - 3000, t]

INVARIANT 4 — NO NEED TO SCAN THE WHOLE QUEUE

If the front is valid, all timestamps behind it are valid too.

These invariants are the foundation of the solution.


13. WHY THE ALGORITHM IS CORRECT
-------------------------------------------------------------------------------

We need to prove that ping(t) returns exactly the number of requests in
[t - 3000, t].

STEP 1:

    q.push(t);

The current request is included.

STEP 2:

The loop removes timestamps satisfying:

    timestamp < t - 3000

These timestamps are outside the required interval.

STEP 3:

A timestamp equal to t - 3000 is not removed.

Therefore, the inclusive left boundary is preserved.

STEP 4:

Because timestamps are stored in increasing order, once the front is valid,
all later timestamps are valid too.

Also, all timestamps are at most t because t is the latest timestamp.

Thus, after cleanup, the queue contains exactly the timestamps in the window.

STEP 5:

    return q.size();

The queue size is therefore exactly the required count.

The algorithm is correct.


14. TIME COMPLEXITY — AMORTIZED ANALYSIS
-------------------------------------------------------------------------------

Let n be the number of ping calls processed so far.

A. q.push(t)

    O(1)

B. q.front()

    O(1)

C. q.pop()

    O(1)

D. q.size()

    O(1)

IMPORTANT:

One individual ping call may remove many old timestamps.

For example, a large jump in time may cause 100 old timestamps to expire
during a single call.

Therefore, one individual ping can take:

    O(n) worst-case time

But that is not the full performance story.


AMORTIZED ANALYSIS:

Suppose there are m calls.

Every timestamp:

    1. Is pushed exactly once.
    2. Can be popped at most once.
    3. Is never inserted again after being removed.

Across all m calls:

    Total pushes <= m
    Total pops   <= m

Every while-loop iteration performs one pop.

Therefore, total work across m calls is:

    O(m)

Amortized work per call:

    O(m) / m = O(1)


FINAL TIME COMPLEXITY:

    One ping:
        O(n) worst case.

    Amortized per ping:
        O(1).

    Across m calls:
        O(m) total time.

Do not incorrectly claim that every individual ping is guaranteed O(1)
worst-case time.


15. SPACE COMPLEXITY
-------------------------------------------------------------------------------

The queue stores timestamps that are still inside the current time window.

If k timestamps are currently retained:

    O(k) space.

In the worst case, all n timestamps may still be within the active window:

    O(n) worst-case space.

More precisely:

    Space = O(number of currently active timestamps).


16. EDGE CASES
-------------------------------------------------------------------------------

CASE 1 — First ping

    ping(1)

Queue is initially empty.

Insert 1.

Return 1.

CASE 2 — Requests very close together

    ping(10)
    ping(20)
    ping(30)

All requests are inside the window.

Answers:

    1, 2, 3

CASE 3 — Exactly at the left boundary

    t = 3001
    left boundary = 1

Timestamp 1 must remain.

CASE 4 — Just outside the boundary

    t = 3002
    left boundary = 2

Timestamp 1 must be removed.

CASE 5 — Multiple expired timestamps

The while loop removes all expired timestamps.

CASE 6 — Large jump in time

A large time jump may expire many requests in one call.

The while loop handles all of them.

CASE 7 — Many requests within 3000 time units

The queue may become large.

The solution still works because each timestamp is inserted once and removed
at most once.

CASE 8 — Can the result be zero?

No.

The current timestamp is inserted first and belongs to the current interval.

Therefore, at least one timestamp remains.


17. COMMON MISTAKES
-------------------------------------------------------------------------------

MISTAKE 1 — Using <= instead of <

Incorrect:

    while (q.front() <= t - 3000)

Why?

The left endpoint is inclusive.

Correct:

    while (q.front() < t - 3000)


MISTAKE 2 — Using if instead of while

Incorrect:

    if (q.front() < t - 3000) {
        q.pop();
    }

Why?

There may be several expired timestamps.

Correct: use while.


MISTAKE 3 — Forgetting to insert the current timestamp

Why wrong?

The current request must be counted.

Correct:

    q.push(t);


MISTAKE 4 — Returning total calls ever received

Why wrong?

We need only requests in the active time window.

Correct:

    return q.size();


MISTAKE 5 — Removing from the back

Why wrong?

The oldest timestamp is at the front.

Expired timestamps form a prefix of the queue.


MISTAKE 6 — Scanning every timestamp on every call

Why inefficient?

Chronological ordering means we only need to inspect the front.


MISTAKE 7 — Claiming worst-case O(1) for every ping

One ping can remove many old timestamps.

Correct analysis:

    O(1) amortized per ping.


MISTAKE 8 — Accessing front() on an empty queue in a modified implementation

Your exact implementation pushes t before checking the front, so the queue
cannot be empty at that point.

A defensive variation can use:

    while (!q.empty() && q.front() < t - 3000) {
        q.pop();
    }

This guard is useful if the order or surrounding logic changes.


18. WHY THE QUEUE IS BETTER THAN A VECTOR HERE
-------------------------------------------------------------------------------

A vector-based approach could store all timestamps and scan them.

However, removing from the beginning of a vector shifts remaining elements.

That can introduce unnecessary work.

The queue directly supports:

    Insert at back.
    Inspect front.
    Remove front.

It matches the problem's operations.

The deeper optimization is not simply using a queue.

It is using chronological ordering to remove the entire expired prefix
without scanning every timestamp.


19. INTERVIEW-READY EXPLANATION
-------------------------------------------------------------------------------

"I use a queue to maintain the timestamps of requests that are still relevant.

The timestamps arrive in increasing order, so the oldest request is always
at the front.

For each ping(t), I first push the current timestamp into the queue.

Then I remove timestamps from the front while they are strictly less than
t - 3000.

The comparison is strict because the required interval [t - 3000, t] is
inclusive. A timestamp exactly at the left boundary must remain.

After cleanup, every timestamp in the queue belongs to the current window,
so I return the queue size.

Each timestamp is pushed once and popped at most once, giving O(1) amortized
time per ping and O(n) worst-case space."


20. INTERVIEW FOLLOW-UP QUESTIONS
-------------------------------------------------------------------------------

Q1. Why is a queue appropriate?

A. Timestamps arrive chronologically. The oldest request is at the front
   and expires before newer requests.

Q2. Why remove only from the front?

A. Expired timestamps form a prefix of the queue.

Q3. Why use while instead of if?

A. Multiple timestamps can expire during one call.

Q4. Why use '<' rather than '<='?

A. The interval includes its left endpoint.

Q5. What is the worst-case time of one ping?

A. O(n), if it removes many old timestamps.

Q6. What is the amortized time?

A. O(1), because every timestamp is pushed once and popped at most once.

Q7. What is the space complexity?

A. O(k) for k currently active timestamps; O(n) worst case.

Q8. What if timestamps arrive out of order?

A. The queue ordering property no longer holds. An ordered structure or
   another approach would be needed.

Q9. Could we use a deque?

A. Yes. A deque supports the required front and back operations.

Q10. Does the queue store the last 3000 requests?

A. No. It stores requests inside a 3000-unit time interval. The number
   of requests can vary.

Q11. Does the current request count?

A. Yes. It is inserted before cleanup and counting.

Q12. Can the result be zero?

A. No. The current request always remains in the interval.


21. RELATED DSA PATTERNS
-------------------------------------------------------------------------------

This problem reinforces:

    1. Queue / FIFO
    2. Sliding Window
    3. Time-based window
    4. Chronological data processing
    5. Amortized analysis
    6. Removing expired elements

Applications include:

    - Rate limiting
    - Recent event counters
    - Request logs
    - Moving time-window statistics
    - Streaming systems
    - Expiring sessions
    - Queue-based simulations


22. WHAT THIS PROBLEM TEACHES
-------------------------------------------------------------------------------

The important learning outcomes:

    1. Recognize when chronological data can use a queue.
    2. Translate an inclusive interval into the correct condition.
    3. Use while to remove all expired elements.
    4. Maintain only data relevant to the current answer.
    5. Use ordering to avoid scanning every element.
    6. Understand amortized complexity.
    7. Recognize that each element can be processed only a limited number
       of times across the entire sequence.

The deeper lesson:

    Do not repeatedly process information that has already become irrelevant.

As the window moves forward, old timestamps can never become valid again.
Remove them permanently.


23. REVISION CHECKLIST
-------------------------------------------------------------------------------

[ ] What is the exact interval used by ping(t)?
[ ] Why are both endpoints included?
[ ] Why is the comparison '<' and not '<='?
[ ] Why do we insert the current timestamp first?
[ ] Why is a queue suitable?
[ ] Why are expired timestamps always at the front?
[ ] Why do we need while instead of if?
[ ] Why does q.size() give the answer?
[ ] What is the worst-case time of one ping?
[ ] Why is amortized time O(1)?
[ ] Why is every timestamp popped at most once?
[ ] What is the space complexity?
[ ] What breaks if timestamps arrive out of order?


24. FINAL SUMMARY
-------------------------------------------------------------------------------

PROBLEM:
    LeetCode #933 — Number of Recent Calls

PATTERN:
    Queue + Time-Based Sliding Window

DATA STRUCTURE:
    queue<int>

WINDOW:
    [t - 3000, t]

ALGORITHM:

    1. Push current timestamp.
    2. Remove all timestamps < t - 3000.
    3. Return queue size.

MOST IMPORTANT DETAIL:

    Use '<', not '<='.

TIME:

    O(1) amortized per ping.
    O(n) worst case for one ping.
    O(m) total across m calls.

SPACE:

    O(k) for currently retained timestamps.
    O(n) worst case.

CORE INVARIANT:

    After cleanup, the queue contains exactly the timestamps in the
    current inclusive time window.

FINAL TAKEAWAY:

    Because timestamps arrive in increasing order, expired requests are
    always at the front. Remove them until the first valid timestamp appears.
    The remaining queue size is the answer.

===============================================================================
END OF REVISION DOCUMENT
===============================================================================
*/