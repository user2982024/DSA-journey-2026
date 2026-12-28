
/*
===============================================================================
LEETCODE #1700 — NUMBER OF STUDENTS UNABLE TO EAT LUNCH
COMPLETE C++ REVISION DOCUMENT
TOPIC: QUEUE | SIMULATION | CIRCULAR ROTATION | TERMINATION CONDITION
===============================================================================


1. PROBLEM STATEMENT
-------------------------------------------------------------------------------

The cafeteria has:

    - n students standing in a queue.
    - n sandwiches arranged in a stack.

Each student has a preference:

    0 = Circular sandwich
    1 = Square sandwich

The sandwiches are also represented using:

    0 = Circular sandwich
    1 = Square sandwich

The students are standing in a queue, so:

    - The student at the FRONT gets the opportunity to take a sandwich.
    - If the student likes the current sandwich, they take it and leave.
    - Otherwise, they move to the BACK of the queue.

The sandwich at the top of the stack is the only sandwich currently
available.

Students continue rotating until either:

    1. All students have taken a sandwich.
    2. Nobody remaining in the queue wants the current sandwich.

We must return the number of students who are unable to eat lunch.


EXAMPLE 1:

    Input:

        students   = [1, 1, 0, 0]
        sandwiches = [0, 1, 0, 1]

    Output:

        0

    Explanation:

        All students eventually receive a sandwich they like.


EXAMPLE 2:

    Input:

        students   = [1, 1, 1, 0, 0, 1]
        sandwiches = [1, 0, 0, 0, 1, 1]

    Output:

        3

    Explanation:

        Three students cannot receive a sandwich they like.


2. UNDERSTANDING THE PROBLEM
-------------------------------------------------------------------------------

Before writing code, we need to understand the two different structures.

A. STUDENTS — QUEUE

Students are standing in a queue.

A queue follows FIFO:

    FIFO = First In, First Out

The student at the front gets the first opportunity.

If that student does not like the current sandwich:

    Remove the student from the front.
    Insert that student at the back.

If the student likes the sandwich:

    Remove the student permanently.
    Move to the next sandwich.

B. SANDWICHES — STACK-LIKE ACCESS

We have an array called sandwiches.

We process it from left to right.

For example:

    sandwiches = [0, 1, 0, 1]

The current sandwich starts at index 0.

After a student takes it, we move to index 1.

We do not need to create another stack because the array and an index
are enough to represent the order of available sandwiches.

IMPORTANT OBSERVATION:

    Students can rotate.
    Sandwiches cannot rotate.

The students move around the queue, but the sandwich order remains fixed.


3. IDENTIFYING THE DSA PATTERN
-------------------------------------------------------------------------------

The primary pattern is:

    QUEUE SIMULATION

Why?

Because the problem describes a process where:

    - We repeatedly examine the front element.
    - We remove the front element.
    - Sometimes we insert that element at the back.
    - Sometimes we permanently remove it.

These operations are exactly what a queue supports.

Relevant queue operations:

    q.front()  -> Access the first element.
    q.pop()    -> Remove the first element.
    q.push(x)  -> Insert an element at the back.
    q.empty()  -> Check whether the queue is empty.
    q.size()   -> Get the current number of elements.

We can simulate the real cafeteria process directly.

SECONDARY CONCEPT:

    TERMINATION DETECTION

We must also determine when to stop rotating.

This is where your rotations variable becomes important.


4. YOUR ACCEPTED SOLUTION
-------------------------------------------------------------------------------

Your original accepted implementation:

class Solution {
public:
    int countStudents(vector<int>& students, vector<int>& sandwiches) {
        queue<int> q;
        int n = students.size();

        for (int i = 0; i < n; i ++) {
            q.push(students[i]);
        }

        int j = 0;
        int rotations = 0;
        int val = 0;

        while (!q.empty() && rotations < q.size()) {
            if (sandwiches[j] == q.front()) {
                q.pop();
                rotations = 0;
                j ++;
            }

            else {
                val = q.front();
                q.pop();
                q.push(val);
                rotations ++;
            }
        }

        return q.size();
    }
};


5. YOUR PROBLEM-SOLVING APPROACH
-------------------------------------------------------------------------------

Let's understand the thinking behind your implementation.

STEP 1 — CREATE A QUEUE

You started with:

    queue<int> q;

This queue represents the students.

Then you inserted all the students:

    int n = students.size();

    for (int i = 0; i < n; i ++) {
        q.push(students[i]);
    }

For example:

    students = [1, 1, 0, 0]

The queue becomes:

    FRONT                         BACK
      |                             |
      v                             v
     [1, 1, 0, 0]

We now have a queue that behaves exactly like the students
in the cafeteria.

STEP 2 — TRACK THE CURRENT SANDWICH

You created:

    int j = 0;

This represents the current sandwich index.

For example:

    sandwiches = [0, 1, 0, 1]

Initially:

    j = 0

Therefore:

    sandwiches[j] = sandwiches[0] = 0

The first sandwich is currently available.

Whenever a student takes the sandwich:

    j ++;

We move to the next sandwich.

STEP 3 — TRACK CONSECUTIVE ROTATIONS

You created:

    int rotations = 0;

This is one of the most important parts of your solution.

It counts how many consecutive students have rejected the current
sandwich and rotated to the back of the queue.

Why do we need this?

Imagine:

    students = [1, 1, 1]

    sandwiches = [0, 1, 1]

The first sandwich is 0.

Every student wants 1.

The queue keeps rotating:

    [1, 1, 1]
    [1, 1, 1]
    [1, 1, 1]

Nothing changes in the queue's visible order because all students
have the same preference.

Without a stopping condition, we would rotate forever.

We need to recognize:

    Every remaining student has rejected the current sandwich.

Your rotations variable does exactly that.

STEP 4 — TEMPORARILY STORE THE FRONT STUDENT

You created:

    int val = 0;

This variable temporarily stores the student at the front before
moving that student to the back.

For example:

    Queue:

        [1, 0, 1]

    val = q.front();

    val = 1

Then:

    q.pop();

Queue:

    [0, 1]

Then:

    q.push(val);

Queue:

    [0, 1, 1]

This simulates the student moving to the back.

STEP 5 — SIMULATE THE PROCESS

Your main loop:

    while (!q.empty() && rotations < q.size())

This is the heart of your solution.

Let's understand it carefully.


6. DETAILED EXPLANATION OF THE WHILE CONDITION
-------------------------------------------------------------------------------

Your condition is:

    while (!q.empty() && rotations < q.size())

It contains two conditions.

CONDITION A:

    !q.empty()

Meaning:

    Continue only while students remain in the queue.

If the queue becomes empty, everyone has received a sandwich.

There is no reason to continue.

CONDITION B:

    rotations < q.size()

Meaning:

    Continue only while the number of consecutive rotations
    is smaller than the number of students currently remaining.

Why?

Suppose the queue currently contains:

    [1, 0, 1, 0]

And the current sandwich is:

    0

Imagine that every student rejects it.

After four rotations:

    rotations = 4

    q.size() = 4

Now:

    rotations < q.size()

becomes:

    4 < 4

    FALSE

The loop stops.

We have discovered that every remaining student has rejected the
current sandwich.

Therefore, nobody in the queue can take the current sandwich.

Since the sandwich is still at the top, the process cannot advance.

All remaining students will be unable to eat.

This is why we return:

    q.size();


7. THE TWO POSSIBLE SITUATIONS INSIDE THE LOOP
-------------------------------------------------------------------------------

Your implementation has two branches.

BRANCH A — THE STUDENT LIKES THE CURRENT SANDWICH

Code:

    if (sandwiches[j] == q.front()) {
        q.pop();
        rotations = 0;
        j ++;
    }

Let's understand each line.

A.1:

    sandwiches[j] == q.front()

Checks whether the current student likes the current sandwich.

For example:

    sandwiches[j] = 1

    q.front() = 1

Both values are equal.

The student likes the sandwich.

A.2:

    q.pop();

The student takes the sandwich and leaves the queue.

They must not be inserted again.

A.3:

    rotations = 0;

This is extremely important.

Why reset rotations?

Because the student has successfully taken the sandwich.

We have made progress.

The queue has changed, and the current sandwich has also changed.

Our consecutive rejection count must start again from zero.

A.4:

    j ++;

Move to the next sandwich.

Example:

    sandwiches = [1, 0, 0, 1]

Before:

    j = 0

Current sandwich:

    sandwiches[0] = 1

After the student takes it:

    j = 1

Next sandwich:

    sandwiches[1] = 0


BRANCH B — THE STUDENT DOES NOT LIKE THE CURRENT SANDWICH

Code:

    else {
        val = q.front();
        q.pop();
        q.push(val);
        rotations ++;
    }

Let's understand each line.

B.1:

    val = q.front();

Store the student at the front.

B.2:

    q.pop();

Remove that student from the front.

B.3:

    q.push(val);

Insert that same student at the back.

This simulates the student rotating.

B.4:

    rotations ++;

Increase the number of consecutive rejections.

We need this count to determine whether everyone has rejected
the current sandwich.

IMPORTANT DIFFERENCE:

When a student likes the sandwich:

    Student permanently leaves.
    Sandwich index increases.
    Rotations resets to zero.

When a student dislikes the sandwich:

    Student moves to the back.
    Sandwich index remains unchanged.
    Rotations increases.


8. COMPLETE DRY RUN — EXAMPLE 1
-------------------------------------------------------------------------------

INPUT:

    students   = [1, 1, 0, 0]
    sandwiches = [0, 1, 0, 1]

INITIALIZATION:

    Queue:

        FRONT                 BACK
          |                     |
          v                     v
         [1, 1, 0, 0]

    j = 0

    rotations = 0

    val = 0

    q.size() = 4


ITERATION 1:

    Current sandwich:

        sandwiches[0] = 0

    Current student:

        q.front() = 1

    Comparison:

        0 == 1 ?

        FALSE

    Student does not like the sandwich.

    Execute:

        val = q.front();

        val = 1

        q.pop();

    Queue:

        [1, 0, 0]

        q.push(val);

    Queue:

        [1, 0, 0, 1]

    rotations ++;

    rotations = 1

    j = 0

    The sandwich has not changed.

    Current state:

        Queue      = [1, 0, 0, 1]
        j          = 0
        rotations  = 1


ITERATION 2:

    Current sandwich:

        sandwiches[0] = 0

    Current student:

        q.front() = 1

    Comparison:

        0 == 1 ?

        FALSE

    Student does not like the sandwich.

    Move the student to the back.

    Queue before:

        [1, 0, 0, 1]

    Queue after:

        [0, 0, 1, 1]

    rotations = 2

    j = 0

    Current state:

        Queue      = [0, 0, 1, 1]
        j          = 0
        rotations  = 2


ITERATION 3:

    Current sandwich:

        sandwiches[0] = 0

    Current student:

        q.front() = 0

    Comparison:

        0 == 0 ?

        TRUE

    Student likes the sandwich.

    Execute:

        q.pop();

    Queue:

        [0, 1, 1]

    Reset:

        rotations = 0

    Move to next sandwich:

        j = 1

    Current sandwich is now:

        sandwiches[1] = 1

    Current state:

        Queue      = [0, 1, 1]
        j          = 1
        rotations  = 0


IMPORTANT OBSERVATION:

    Two students rejected the first sandwich.

    But then one student successfully took it.

    Therefore, we reset rotations.

    The previous rejections cannot be used to conclude that everyone
    remaining rejects the NEW sandwich.


ITERATION 4:

    Current sandwich:

        sandwiches[1] = 1

    Current student:

        q.front() = 0

    Comparison:

        1 == 0 ?

        FALSE

    Rotate the student.

    Queue before:

        [0, 1, 1]

    Queue after:

        [1, 1, 0]

    rotations = 1

    j = 1


ITERATION 5:

    Current sandwich:

        sandwiches[1] = 1

    Current student:

        q.front() = 1

    Comparison:

        1 == 1 ?

        TRUE

    Student takes the sandwich.

    q.pop();

    Queue:

        [1, 0]

    Reset:

        rotations = 0

    Move to next sandwich:

        j = 2


ITERATION 6:

    Current sandwich:

        sandwiches[2] = 0

    Current student:

        q.front() = 1

    Comparison:

        0 == 1 ?

        FALSE

    Rotate.

    Queue:

        [0, 1]

    rotations = 1

    j = 2


ITERATION 7:

    Current sandwich:

        sandwiches[2] = 0

    Current student:

        q.front() = 0

    Comparison:

        0 == 0 ?

        TRUE

    Student takes the sandwich.

    Queue:

        [1]

    rotations = 0

    j = 3


ITERATION 8:

    Current sandwich:

        sandwiches[3] = 1

    Current student:

        q.front() = 1

    Comparison:

        1 == 1 ?

        TRUE

    Student takes the sandwich.

    Queue:

        []

    rotations = 0

    j = 4


Now evaluate the while condition:

    !q.empty() && rotations < q.size()

    FALSE && ...

The loop terminates.

Return:

    q.size() = 0

FINAL OUTPUT:

    0

All students received a sandwich.


9. COMPLETE DRY RUN — EXAMPLE 2
-------------------------------------------------------------------------------

INPUT:

    students   = [1, 1, 1, 0, 0, 1]

    sandwiches = [1, 0, 0, 0, 1, 1]


INITIAL QUEUE:

    [1, 1, 1, 0, 0, 1]

    j = 0

    rotations = 0


ITERATION 1:

    Current sandwich = 1
    Current student  = 1

    They match.

    Remove the student.

    Queue:

        [1, 1, 0, 0, 1]

    j = 1
    rotations = 0


ITERATION 2:

    Current sandwich = 0
    Current student  = 1

    They do not match.

    Rotate.

    Queue:

        [1, 0, 0, 1, 1]

    j = 1
    rotations = 1


ITERATION 3:

    Current sandwich = 0
    Current student  = 1

    They do not match.

    Rotate.

    Queue:

        [0, 0, 1, 1, 1]

    j = 1
    rotations = 2


ITERATION 4:

    Current sandwich = 0
    Current student  = 0

    They match.

    Remove the student.

    Queue:

        [0, 1, 1, 1]

    j = 2
    rotations = 0


ITERATION 5:

    Current sandwich = 0
    Current student  = 0

    They match.

    Remove the student.

    Queue:

        [1, 1, 1]

    j = 3
    rotations = 0


NOW THE IMPORTANT PART:

    Current sandwich:

        sandwiches[3] = 0

    Remaining queue:

        [1, 1, 1]

All remaining students prefer sandwich type 1.

The current sandwich is type 0.

ITERATION 6:

    Student = 1
    Sandwich = 0

    Mismatch.

    Rotate.

    Queue:

        [1, 1, 1]

    rotations = 1


ITERATION 7:

    Student = 1
    Sandwich = 0

    Mismatch.

    Rotate.

    Queue:

        [1, 1, 1]

    rotations = 2


ITERATION 8:

    Student = 1
    Sandwich = 0

    Mismatch.

    Rotate.

    Queue:

        [1, 1, 1]

    rotations = 3


Now evaluate:

    rotations < q.size()

    3 < 3

    FALSE

The while loop terminates.

The queue still contains:

    [1, 1, 1]

Return:

    q.size() = 3

FINAL OUTPUT:

    3

Three students cannot eat lunch.


10. WHY DOES rotations == q.size() MEAN WE SHOULD STOP?
-------------------------------------------------------------------------------

This is the most important conceptual question in this problem.

Let's understand it mathematically.

Suppose the current queue contains n students.

For example:

    Queue = [1, 0, 1, 0]

    q.size() = 4

Current sandwich:

    0

Now suppose all four students reject it.

After the first rejection:

    rotations = 1

After the second rejection:

    rotations = 2

After the third rejection:

    rotations = 3

After the fourth rejection:

    rotations = 4

Now:

    rotations == q.size()

Why is this enough?

Because every student who was in the queue has been given an opportunity
to take the current sandwich.

Every one of them rejected it.

No student was removed.

No student preference changed.

No sandwich changed.

The queue has completed one full rotation.

Therefore, checking the students again cannot produce a different result.

The process is stuck.

There is no reason to continue.

All remaining students will be unable to eat.

IMPORTANT:

    rotations is not the total number of rotations performed during
    the entire algorithm.

    It is the number of consecutive rejections for the CURRENT sandwich.

That distinction is essential.


11. WHY DO WE RESET rotations AFTER A SUCCESSFUL STUDENT?
-------------------------------------------------------------------------------

Consider:

    Queue = [1, 0, 1]

    Current sandwich = 1

Suppose the first student rejects it.

    Queue = [0, 1, 1]

    rotations = 1

The next student also rejects it.

    Queue = [1, 1, 0]

    rotations = 2

Now the next student likes the sandwich.

They leave.

    Queue = [1, 0]

The sandwich is consumed.

We move to the next sandwich.

Why reset rotations?

Because the previous count described how many students rejected
the OLD sandwich.

We are now checking a NEW sandwich.

A student who rejected the old sandwich may like the new one.

Therefore:

    rotations = 0;

is necessary.

If we did not reset it, the loop could terminate too early.

Example:

    q.size() = 3

    rotations = 2

A student takes the sandwich.

The queue becomes:

    q.size() = 2

If rotations were not reset:

    2 < 2

    FALSE

The loop would stop even though two students might happily take
the next sandwich.

Resetting the counter avoids this logical error.


12. WHY DO WE RETURN q.size()?
-------------------------------------------------------------------------------

Your return statement:

    return q.size();

This is a very important detail.

What does the queue contain when the loop terminates?

There are only two possibilities.

CASE 1 — EVERYONE HAS EATEN

The queue is empty.

    q.size() = 0

Return 0.

CASE 2 — EVERY REMAINING STUDENT REJECTS THE CURRENT SANDWICH

The queue contains all students who could not get a sandwich.

For example:

    Queue = [1, 1, 1]

    q.size() = 3

All three students are unable to eat.

Return 3.

Therefore:

    q.size()

directly represents the answer.

We do not need another variable to count students who cannot eat.

The queue itself maintains that information.


13. DETAILED DRY RUN TABLE — EXAMPLE 2
-------------------------------------------------------------------------------

Input:

    students   = [1, 1, 1, 0, 0, 1]

    sandwiches = [1, 0, 0, 0, 1, 1]


| Step | Current sandwich | Student | Action | Queue after action | rotations |
|---|---:|---:|---|---|---:|
| 1 | 1 | 1 | Take | [1,1,0,0,1] | 0 |
| 2 | 0 | 1 | Rotate | [1,0,0,1,1] | 1 |
| 3 | 0 | 1 | Rotate | [0,0,1,1,1] | 2 |
| 4 | 0 | 0 | Take | [0,1,1,1] | 0 |
| 5 | 0 | 0 | Take | [1,1,1] | 0 |
| 6 | 0 | 1 | Rotate | [1,1,1] | 1 |
| 7 | 0 | 1 | Rotate | [1,1,1] | 2 |
| 8 | 0 | 1 | Rotate | [1,1,1] | 3 |

At step 8:

    rotations = 3

    q.size() = 3

The loop terminates.

Answer:

    3


14. TIME COMPLEXITY
-------------------------------------------------------------------------------

Let n represent the number of students.

We need to analyze three main parts.


A. INSERTING STUDENTS INTO THE QUEUE

    for (int i = 0; i < n; i ++) {
        q.push(students[i]);
    }

We insert n students.

Each queue insertion takes O(1) time.

Total:

    O(n)


B. SIMULATION LOOP

    while (!q.empty() && rotations < q.size())

At first, this may look like an O(n^2) algorithm because students
can rotate multiple times.

However, let's analyze it more carefully.

For each sandwich:

    At most q.size() consecutive rejections can occur before either:

        1. A student takes the sandwich.
        2. Every remaining student rejects it.

There are at most n sandwiches.

Therefore, a simple worst-case upper bound for this simulation is:

    O(n^2)

This is because there can be up to O(n) rotations for each of O(n)
sandwiches.

Each individual queue operation is O(1).

C. RETURN STATEMENT

    return q.size();

Queue size retrieval is O(1).

TOTAL TIME COMPLEXITY:

    O(n) + O(n^2) + O(1)

    O(n^2)


FINAL TIME COMPLEXITY:

    O(n^2) worst case.


15. SPACE COMPLEXITY
-------------------------------------------------------------------------------

We create:

    queue<int> q;

The queue can contain up to n students.

Therefore:

    O(n)

Other variables:

    n
    j
    rotations
    val

Each requires constant space.

    O(1)

FINAL SPACE COMPLEXITY:

    O(n)

The queue is the main additional data structure.


16. IMPORTANT EDGE CASES
-------------------------------------------------------------------------------

CASE 1 — EVERY STUDENT LIKES THE FIRST SANDWICH

    students   = [1, 1, 1]

    sandwiches = [1, 0, 0]

The first student takes the first sandwich.

The process continues normally.

The remaining students may or may not be able to eat.

CASE 2 — NO STUDENT LIKES THE FIRST SANDWICH

    students   = [1, 1, 1]

    sandwiches = [0, 1, 1]

Every student rejects the first sandwich.

rotations reaches q.size().

Return 3.

CASE 3 — ALL STUDENTS PREFER TYPE 0

    students   = [0, 0, 0, 0]

    sandwiches = [0, 0, 0, 0]

Every student takes a sandwich.

Return 0.

CASE 4 — ALL STUDENTS PREFER TYPE 1

    students   = [1, 1, 1, 1]

    sandwiches = [1, 1, 1, 1]

Every student takes a sandwich.

Return 0.

CASE 5 — ONE STUDENT

    students   = [1]

    sandwiches = [0]

The student rejects the sandwich.

    rotations = 1

    q.size() = 1

The loop terminates.

Return 1.

CASE 6 — ONE STUDENT WITH A MATCHING SANDWICH

    students   = [0]

    sandwiches = [0]

The student takes the sandwich.

The queue becomes empty.

Return 0.

CASE 7 — EVERYONE REMAINING REJECTS A LATER SANDWICH

    students   = [1, 0, 1, 0]

    sandwiches = [1, 0, 1, 1]

The first few students may successfully eat.

Eventually, the queue may contain only students who reject the
current sandwich.

The rotations condition handles this correctly.


17. COMMON MISTAKES AND HOW TO AVOID THEM
-------------------------------------------------------------------------------

MISTAKE 1 — FORGETTING TO ROTATE THE STUDENT

Incorrect:

    q.pop();

This removes the student permanently.

But a student who rejects the sandwich should move to the back.

Correct:

    val = q.front();
    q.pop();
    q.push(val);


MISTAKE 2 — INCREASING j AFTER A REJECTION

Incorrect:

    else {
        // rotate student
        j ++;
    }

Why wrong?

The sandwich has not been taken.

The next student must still face the same sandwich.

Correct:

    Increase j only when a student takes the sandwich.


MISTAKE 3 — NOT RESETTING rotations

Incorrect:

    if (sandwiches[j] == q.front()) {
        q.pop();
        j ++;
    }

Why wrong?

The previous consecutive rejections were for the old sandwich.

We must start counting again for the new sandwich.

Correct:

    rotations = 0;


MISTAKE 4 — USING TOTAL ROTATIONS INSTEAD OF CONSECUTIVE ROTATIONS

Suppose two students reject a sandwich, then one student takes it.

The old rejection count is no longer relevant.

If we keep accumulating rotations across sandwiches, the stopping
condition may trigger incorrectly.

Correct:

    Track only consecutive rejections for the current sandwich.


MISTAKE 5 — USING rotations <= q.size()

Your condition is:

    rotations < q.size()

This is correct.

Why?

The loop should stop when:

    rotations == q.size()

If we used <=, we would permit another iteration after every student
has already rejected the current sandwich.

That would be unnecessary and could break the stopping logic.


MISTAKE 6 — RETURNING rotations

Incorrect:

    return rotations;

Why wrong?

rotations represents how many consecutive students rejected the current
sandwich.

It does not represent the total number of students unable to eat.

Correct:

    return q.size();


MISTAKE 7 — RETURNING j

Incorrect:

    return j;

Why wrong?

j represents the current sandwich index.

It does not necessarily equal the number of students who cannot eat.

Correct:

    return q.size();


MISTAKE 8 — NOT CHECKING WHETHER THE QUEUE IS EMPTY

The queue can become empty after everyone takes a sandwich.

Correct:

    !q.empty()

prevents us from trying to access a front element when no students remain.


MISTAKE 9 — CREATING AN UNNECESSARY SECOND STACK

The sandwiches are already stored in an array.

We can use j to access the current sandwich.

A separate stack is unnecessary.


18. IMPORTANT LOOP INVARIANTS
-------------------------------------------------------------------------------

A loop invariant is a property that remains true while the algorithm runs.

INVARIANT 1 — QUEUE CONTENTS

    The queue contains exactly the students who have not yet received
    a sandwich.

Students who successfully take a sandwich are permanently removed.

Students who reject the sandwich remain in the queue.


INVARIANT 2 — SANDWICH INDEX

    sandwiches[j] is always the current sandwich being offered.

The index increases only when a student takes that sandwich.


INVARIANT 3 — ROTATION COUNTER

    rotations counts consecutive rejections of the current sandwich
    since the last successful student.

It resets to zero after every successful match.


INVARIANT 4 — STUDENT ORDER

    When a student rejects the sandwich, their relative queue position
    changes according to FIFO rotation.

The student is moved from the front to the back.


INVARIANT 5 — STOPPING CONDITION

    If rotations equals q.size(), every remaining student has rejected
    the current sandwich.

No further progress is possible.


19. CORRECTNESS PROOF
-------------------------------------------------------------------------------

We want to prove that the algorithm returns the exact number of students
who cannot eat lunch.

BASE CASE:

    Initially, all students are inserted into the queue.

    No student has eaten yet.

    j = 0, so the first sandwich is current.

    rotations = 0.

    The algorithm correctly represents the initial cafeteria state.


INDUCTIVE STEP:

    Assume the queue correctly represents all students who have not
    yet eaten, and sandwiches[j] represents the current sandwich.

    There are two possibilities.

    CASE A — STUDENT LIKES THE SANDWICH

        The student takes the sandwich and leaves.

        q.pop() correctly removes that student.

        j++ correctly advances to the next sandwich.

        rotations = 0 correctly resets the consecutive rejection count.

        The queue and sandwich index remain accurate.

    CASE B — STUDENT DOES NOT LIKE THE SANDWICH

        The student moves to the back.

        q.pop() followed by q.push(val) correctly performs this rotation.

        The sandwich remains unchanged.

        rotations++ correctly records one additional consecutive rejection.

        The queue and sandwich index remain accurate.


TERMINATION:

    The algorithm terminates in one of two situations.

    CASE A:

        The queue becomes empty.

        Every student has taken a sandwich.

        The number unable to eat is zero.

    CASE B:

        rotations == q.size().

        Every remaining student has rejected the current sandwich.

        Since the queue has completed one full rotation without a successful
        match, the current sandwich cannot be taken by anyone remaining.

        Therefore, every student still in the queue is unable to eat.

In both cases:

    q.size()

is exactly the number of students unable to eat.

Therefore, the algorithm is correct.


20. INTERVIEW-READY EXPLANATION
-------------------------------------------------------------------------------

If an interviewer asks you to explain your solution, you can say:

"I use a queue to simulate the students standing in the cafeteria.

I insert all students into the queue and use an index to track the
current sandwich.

For every iteration, I compare the front student's preference with
the current sandwich.

If they match, I remove that student, advance the sandwich index,
and reset my consecutive rotation counter.

If they do not match, I move that student from the front to the back
of the queue and increment the rotation counter.

The important part is the stopping condition.

If the number of consecutive rotations becomes equal to the current
queue size, it means every remaining student has rejected the current
sandwich.

Therefore, no further progress is possible.

At that point, the number of students unable to eat is simply the
remaining queue size.

The worst-case time complexity is O(n^2), and the space complexity
is O(n)."


21. POSSIBLE INTERVIEW FOLLOW-UP QUESTIONS
-------------------------------------------------------------------------------

Q1. Why did you choose a queue?

A. Because the students follow FIFO order. We repeatedly process the
   front student and move rejected students to the back.

Q2. Why do you use a separate index j?

A. It tracks the current sandwich in the sandwiches array. The index
   advances only when a student takes the sandwich.

Q3. Why do you need rotations?

A. To detect when every remaining student has rejected the current
   sandwich and prevent infinite rotation.

Q4. Why is the condition rotations < q.size()?

A. It allows at most one complete rotation of the current queue.
   Once every student has rejected the sandwich, the process is stuck.

Q5. Why reset rotations after a successful match?

A. Because a new sandwich is now being offered, so previous rejections
   are no longer relevant.

Q6. Why do you return q.size()?

A. The queue contains exactly the students who have not received a
   sandwich. At termination, all of them are unable to eat.

Q7. What is the worst-case time complexity?

A. O(n^2), because up to O(n) students can rotate for each of O(n)
   sandwiches.

Q8. What is the space complexity?

A. O(n), because the queue can store up to n students.

Q9. Could you solve the problem without simulating the queue?

A. Yes. Since there are only two sandwich types, we can count how many
   students prefer each type. Then we can compare the counts with the
   sandwich sequence.

Q10. Is the queue approach still useful if a counting approach exists?

A. Yes. It directly simulates the problem and develops understanding
   of queue operations, state changes, and termination conditions.

Q11. What happens if all students reject the current sandwich?

A. After one complete rotation, rotations equals q.size(), and the
   algorithm terminates.

Q12. Does rotations represent total rotations?

A. No. It represents consecutive rejections for the current sandwich.


22. AN ALTERNATIVE OPTIMIZATION — FREQUENCY COUNTING
-------------------------------------------------------------------------------

There is another interesting way to solve this problem.

Because there are only two sandwich types:

    0 and 1

We can count how many students prefer each type.

For example:

    students = [1, 1, 1, 0, 0, 1]

Counts:

    preference[0] = 2

    preference[1] = 4

Now process sandwiches in order.

    sandwiches = [1, 0, 0, 0, 1, 1]

For each sandwich:

    If nobody wants its type, stop.

    Otherwise, one student takes it and the preference count decreases.

C++ IMPLEMENTATION:

class Solution {
public:
    int countStudents(vector<int>& students, vector<int>& sandwiches) {

        int count[2] = {0, 0};

        for (int student : students) {
            count[student] ++;
        }

        for (int sandwich : sandwiches) {

            if (count[sandwich] == 0) {
                break;
            }

            count[sandwich] --;
        }

        return count[0] + count[1];
    }
};


COMPLEXITY:

    Time: O(n)

    Space: O(1)

WHY IS SPACE O(1)?

Because we only maintain two counters.

We do not need a queue.

IMPORTANT DISTINCTION:

    Your queue implementation is a simulation-based solution.

    This alternative uses the limited number of preference types
    to avoid simulating every rotation.

Both are correct.

For your current learning topic, the queue simulation is especially
valuable because it teaches how to translate a real-world process
into queue operations.


23. WHEN SHOULD YOU THINK ABOUT THIS PATTERN?
-------------------------------------------------------------------------------

Recognize queue simulation when a problem describes:

    1. People or objects waiting in a line.
    2. Processing the first element.
    3. Removing an element from the front.
    4. Moving an element from the front to the back.
    5. Repeating a process until a condition is satisfied.

Examples of similar concepts:

    - Circular queue simulation.
    - Round-robin scheduling.
    - Ticket counters.
    - CPU task scheduling.
    - Josephus-style elimination.
    - Repeated processing of queue elements.

A particularly important lesson:

    Whenever a problem says that an element moves from the front
    to the back, immediately consider a queue.


24. WHAT THIS PROBLEM TAUGHT YOU
-------------------------------------------------------------------------------

This problem reinforced several concepts.

1. QUEUE OPERATIONS

   You practised:

       q.front()
       q.pop()
       q.push()
       q.empty()
       q.size()

2. SIMULATION

   You translated the real cafeteria process into code.

3. STATE MANAGEMENT

   You maintained:

       j
       rotations
       val
       q

   Each variable represents a different part of the process.

4. TERMINATION CONDITIONS

   You learned how to detect when repeated operations cannot produce
   further progress.

5. LOOP INVARIANTS

   You learned to reason about what the queue represents at every stage.

6. OPTIMIZATION AWARENESS

   You can now compare a direct simulation with a frequency-counting
   approach.

7. EDGE-CASE THINKING

   You handled the possibility that everyone rejects the current sandwich.


25. FINAL REVISION CHECKLIST
-------------------------------------------------------------------------------

Before considering this problem fully mastered, make sure you can explain:

[ ] Why is a queue the appropriate data structure?

[ ] What does FIFO mean?

[ ] Why do rejected students move to the back?

[ ] Why do successful students leave the queue permanently?

[ ] What does j represent?

[ ] When should j increase?

[ ] What does rotations represent?

[ ] Why does rotations reset after a successful match?

[ ] Why does rotations == q.size() mean the process is stuck?

[ ] Why is !q.empty() necessary?

[ ] Why do we return q.size()?

[ ] Why is the worst-case time complexity O(n^2)?

[ ] Why is the space complexity O(n)?

[ ] How does frequency counting optimize the solution to O(n) time?

[ ] Can you explain the entire algorithm without looking at the code?


26. FINAL SUMMARY
-------------------------------------------------------------------------------

PROBLEM:

    LeetCode #1700 — Number of Students Unable to Eat Lunch

PRIMARY DATA STRUCTURE:

    queue<int>

IMPORTANT VARIABLES:

    n          = Number of students.
    j          = Current sandwich index.
    rotations  = Consecutive rejections for current sandwich.
    val        = Temporarily stores the front student.

MAIN LOOP:

    while (!q.empty() && rotations < q.size())

IF STUDENT LIKES SANDWICH:

    q.pop();
    rotations = 0;
    j ++;

IF STUDENT DOES NOT LIKE SANDWICH:

    val = q.front();
    q.pop();
    q.push(val);
    rotations ++;

RETURN:

    q.size();

TIME COMPLEXITY:

    O(n^2) worst case.

SPACE COMPLEXITY:

    O(n).

MOST IMPORTANT CONCEPT:

    One complete rotation without a successful match means
    no remaining student wants the current sandwich.

FINAL TAKEAWAY:

    A queue is not just a data structure for inserting and removing
    elements.

    It is also a powerful tool for simulating real-world processes
    involving waiting lines, rotations, and repeated processing.

===============================================================================
END OF REVISION DOCUMENT
===============================================================================
*/
