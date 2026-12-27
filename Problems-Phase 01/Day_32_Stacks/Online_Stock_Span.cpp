/*
===============================================================================
                       LEETCODE #901 - ONLINE STOCK SPAN
===============================================================================

Difficulty: Medium

Topics:
    - Stack
    - Monotonic Stack
    - Design
    - Arrays
    - Data Structures

Data Structures:
    - stack<pair<int, int>>

Approach:
    Monotonic Decreasing Stack + Span Aggregation

Language:
    C++

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

Design a StockSpanner class that collects daily stock prices and returns
the stock span for each day.

The stock span of a day is defined as the maximum number of consecutive
days, ending on the current day, for which the stock price was less than
or equal to the current day's price.

The current day itself is always included in the span.

In simpler words:

    For today's price, look backward at previous days.

    Count consecutive previous days whose prices are less than or equal
    to today's price.

    Stop when you encounter a previous day's price that is greater than
    today's price.

    Include today in the count.

The StockSpanner class must support:

    StockSpanner():
        Initializes the object.

    int next(int price):
        Receives the current day's stock price and returns its stock span.

IMPORTANT:

    The next() function is called repeatedly.

    Every call represents a new day.

    Therefore, we must preserve useful information between function calls.

===============================================================================
2. UNDERSTANDING THE STOCK SPAN
===============================================================================

Let's understand what stock span means with a simple example.

Suppose the stock prices are:

    Day:       1   2   3   4   5
    Price:    100  80  60  70  60

For every day, we calculate the span.

DAY 1:

    Current price = 100

    There are no previous days.

    Span = 1

DAY 2:

    Current price = 80

    Previous price = 100

    Since 100 > 80, we cannot include the previous day.

    Span = 1

DAY 3:

    Current price = 60

    Previous prices:
        80
        100

    Both are greater than 60.

    Span = 1

DAY 4:

    Current price = 70

    Previous prices:
        Day 3 = 60
        Day 2 = 80

    60 <= 70, so we include Day 3.

    80 > 70, so we stop.

    Span = 2

DAY 5:

    Current price = 60

    Previous price = 70

    70 > 60, so we stop immediately.

    Span = 1

Therefore:

    Prices = [100, 80, 60, 70, 60]

    Spans  = [1, 1, 1, 2, 1]

The span always includes the current day.

===============================================================================
3. WHY IS THIS PROBLEM INTERESTING?
===============================================================================

A straightforward solution would check previous prices one by one.

For every new price:

    1. Start from the previous day.
    2. Compare the previous price with the current price.
    3. Continue while the previous price is less than or equal to the
       current price.
    4. Stop when a greater price is found.
    5. Return the number of consecutive days.

This approach is correct, but it can be inefficient.

Consider:

    prices = [10, 20, 30, 40, 50, 60]

For the final price 60, we would need to examine all previous prices.

As the number of days grows, repeatedly checking previous prices can
lead to quadratic time complexity.

Our goal is to avoid repeating work.

This is where the Monotonic Stack becomes useful.

===============================================================================
4. UNDERSTANDING THE MONOTONIC STACK PATTERN
===============================================================================

A Monotonic Stack is a Stack that maintains its elements in a particular
monotonic order.

There are two common types:

1. Monotonic Increasing Stack

   Elements are maintained in increasing order.

2. Monotonic Decreasing Stack

   Elements are maintained in decreasing order.

In this problem, we use a Monotonic Decreasing Stack.

Why?

Because we want to maintain previous prices that are useful as boundaries
for future stock spans.

Whenever a new price arrives, we remove previous entries whose prices
are less than or equal to the current price.

These entries cannot stop the span of the current day.

They also do not need to remain individually in the Stack because their
previously calculated spans can be combined.

After processing the current price, the remaining prices in the Stack
are strictly decreasing from bottom to top.

For example:

    Bottom -> [100, 80, 60] <- Top

The prices decrease as we move toward the top.

If a new price of 90 arrives:

    60 <= 90 -> Remove 60.
    80 <= 90 -> Remove 80.
    100 > 90 -> Stop.

The remaining Stack is:

    Bottom -> [100] <- Top

This is the monotonic property.

IMPORTANT:

    We remove prices that are less than OR EQUAL TO the current price.

    That is why our condition uses:

        s.top().first <= price

Not just:

        s.top().first < price

Equal prices must also be included in the current span.

===============================================================================
5. UNDERSTANDING OUR STACK DECLARATION
===============================================================================

Your code:

    stack<pair<int, int>> s;

This is one of the most important parts of the solution.

We are not storing individual stock prices.

We are storing pairs.

Each pair contains:

    first  = Stock price
    second = Span associated with that price

For example:

    {100, 1}
    {80, 1}
    {60, 1}

This means:

    Price 100 has a span of 1.

    Price 80 has a span of 1.

    Price 60 has a span of 1.

Why do we store the span too?

Because when a new price arrives, we may need to remove several previous
prices from the Stack.

Instead of counting those previous days individually, we can add their
already calculated spans.

This is the key optimization.

Example:

    Stack:

        {100, 1}
        {80, 1}
        {60, 1}

    New price:

        70

We remove:

        {60, 1}

The span contribution of this removed entry is 1.

We cannot remove {80, 1} because 80 > 70.

Therefore:

    New span = 1 + 1 = 2

The first 1 represents today.

The second 1 represents the previous day with price 60.

We then push:

    {70, 2}

This pair stores both the new price and its calculated span.

===============================================================================
6. UNDERSTANDING THE CLASS STRUCTURE
===============================================================================

Your code begins with:

    class StockSpanner {

This defines a class named StockSpanner.

The problem asks us to design an object that processes prices over time.

A class is suitable because it can maintain data between function calls.

PRIVATE SECTION:

    private:
        stack<pair<int, int>> s;

The Stack is declared as a private member.

This means it can be accessed by the member functions of StockSpanner,
but not directly from outside the class.

MOST IMPORTANT CONCEPT:

    The Stack is declared at class level, not inside next().

Why?

Because the Stack must preserve its contents between different calls
to next().

For example:

    StockSpanner obj;

    obj.next(100);
    obj.next(80);
    obj.next(60);
    obj.next(70);

All four calls use the same Stack.

If we declared the Stack inside next():

    int next(int price) {
        stack<pair<int, int>> s;
        ...
    }

A new empty Stack would be created every time next() was called.

We would lose all previously stored information.

Therefore, declaring the Stack as a class member is essential.

===============================================================================
7. UNDERSTANDING THE CONSTRUCTOR
===============================================================================

Your code:

    StockSpanner() {

    }

This is the constructor.

A constructor is automatically called when an object of the class is
created.

For example:

    StockSpanner* obj = new StockSpanner();

When this statement executes, the constructor is called.

Our constructor is empty because we do not need any special initialization.

The class-level Stack is automatically default-constructed as an empty
Stack.

Therefore:

    Initial Stack = []

The constructor could also be written as:

    StockSpanner() = default;

But your original empty constructor is perfectly valid.

===============================================================================
8. UNDERSTANDING THE next() FUNCTION
===============================================================================

Your function:

    int next(int price)

This function receives the current day's stock price.

It must calculate and return the current stock span.

Every call represents one new day.

Let's understand your implementation line by line.

LOCAL VARIABLE 1:

    int val = 0;

This variable accumulates the spans of previous entries that we remove
from the Stack.

For example:

    If we remove:

        {60, 1}
        {50, 2}

    Then:

        val = 1 + 2
        val = 3

These removed spans represent three consecutive previous days that
can be included in the current span.

IMPORTANT:

    val is local to the current next() call.

    It starts from zero for every new stock price.

LOCAL VARIABLE 2:

    int span = 0;

This variable stores the final stock span for the current day.

It is calculated after processing all removable Stack entries.

===============================================================================
9. THE MOST IMPORTANT PART - WHILE LOOP
===============================================================================

Your code:

    while (!s.empty() && s.top().first <= price) {

        val += s.top().second;
        s.pop();

    }

This loop is the heart of the Monotonic Stack solution.

Let's understand its condition.

CONDITION 1:

    !s.empty()

We must ensure that the Stack contains an element before accessing
s.top().

Calling top() on an empty Stack is invalid.

CONDITION 2:

    s.top().first <= price

Remember our pair structure:

    first  = Price
    second = Span

Therefore:

    s.top().first

Accesses the price stored in the top pair.

We compare that previous price with today's price.

If:

    previous price <= current price

Then that previous day can be included in today's stock span.

We remove it and accumulate its span.

WHY DO WE USE <= INSTEAD OF < ?

Consider:

    Previous prices = [100, 80, 80]

    Current price = 80

Both previous prices equal to 80 must be included.

The stock span includes days whose prices are less than OR EQUAL TO
the current price.

Therefore, the condition must be:

    s.top().first <= price

If we used only:

    s.top().first < price

We would incorrectly stop at an equal price.

NOW LOOK AT THE LOOP BODY.

STATEMENT 1:

    val += s.top().second;

This is the key optimization.

Instead of adding 1 for every removed price, we add the stored span
associated with that price.

Why is this valid?

Because the stored span already represents a consecutive group of
previous days that can be included together.

We are effectively combining previously calculated spans.

STATEMENT 2:

    s.pop();

After adding the span contribution, we remove the current top entry.

Why?

Because its price is less than or equal to today's price.

It cannot act as a greater-price boundary for the current day.

The loop then checks the next top element.

This continues until:

    1. The Stack becomes empty, or
    2. The top price is greater than today's price.

At that point, we have accumulated every previous consecutive span
that can be included.

===============================================================================
10. CALCULATING THE FINAL SPAN
===============================================================================

Your code:

    span = 1 + val;

Why do we add 1?

Because the current day must always be included in its own stock span.

The variable val contains the total contribution from previous days.

Therefore:

    Final span = Current day + Previous included days

    span = 1 + val

Example:

    val = 3

    span = 1 + 3

    span = 4

The current day has a stock span of four days.

===============================================================================
11. PUSHING THE CURRENT PRICE AND ITS SPAN
===============================================================================

Your code:

    s.push({price, span});

This inserts a pair into the Stack.

The pair contains:

    first  = Current price
    second = Calculated stock span

Example:

    price = 70
    span = 2

We push:

    {70, 2}

Why must we store this pair?

Because future prices may be greater than or equal to 70.

If that happens, the future stock span can include the entire span
represented by this entry.

We do not need to revisit every day represented by it.

We can simply add its stored span.

This is how the algorithm avoids repeatedly processing previous days.

===============================================================================
12. RETURNING THE ANSWER
===============================================================================

Your code:

    return span;

After calculating the current stock span and pushing the pair into the
Stack, we return the result.

The next() function has now completed processing the current day.

The Stack also contains the information required for future calls.

===============================================================================
13. COMPLETE DRY RUN - EXAMPLE 1
===============================================================================

Let's process the following stock prices:

    [100, 80, 60, 70, 60, 75, 85]

Expected stock spans:

    [1, 1, 1, 2, 1, 4, 6]

We will examine every call to next().

Initially:

    Stack = []

    Format:

        {price, span}

------------------------- DAY 1 -------------------------

    next(100)

Initially:

    Stack = []

    val = 0
    span = 0

While condition:

    !s.empty() = false

The loop does not execute.

Calculate:

    span = 1 + val

    span = 1 + 0

    span = 1

Push:

    s.push({100, 1});

Stack:

    Bottom -> [{100, 1}] <- Top

Return:

    1

------------------------- DAY 2 -------------------------

    next(80)

Initially:

    Stack:

        Bottom -> [{100, 1}] <- Top

    val = 0

Check:

    !s.empty() = true

    s.top().first <= price

    100 <= 80 -> false

The loop does not execute.

Calculate:

    span = 1 + 0

    span = 1

Push:

    {80, 1}

Stack:

    Bottom -> [{100, 1}, {80, 1}] <- Top

Return:

    1

------------------------- DAY 3 -------------------------

    next(60)

Stack:

    Bottom -> [{100, 1}, {80, 1}] <- Top

    val = 0

Check:

    80 <= 60 -> false

No element is removed.

Calculate:

    span = 1 + 0

    span = 1

Push:

    {60, 1}

Stack:

    Bottom -> [{100, 1}, {80, 1}, {60, 1}] <- Top

Return:

    1

------------------------- DAY 4 -------------------------

    next(70)

Stack:

    Bottom -> [{100, 1}, {80, 1}, {60, 1}] <- Top

    val = 0

First while iteration:

    Top price = 60

    60 <= 70 -> true

Accumulate:

    val += 1

    val = 1

Pop:

    Remove {60, 1}

New Stack:

    [{100, 1}, {80, 1}]

Second while check:

    Top price = 80

    80 <= 70 -> false

Stop the loop.

Calculate:

    span = 1 + val

    span = 1 + 1

    span = 2

Push:

    {70, 2}

Stack:

    Bottom -> [{100, 1}, {80, 1}, {70, 2}] <- Top

Return:

    2

------------------------- DAY 5 -------------------------

    next(60)

Stack:

    Bottom -> [{100, 1}, {80, 1}, {70, 2}] <- Top

    val = 0

Check:

    70 <= 60 -> false

No element is removed.

Calculate:

    span = 1 + 0

    span = 1

Push:

    {60, 1}

Stack:

    Bottom -> [{100, 1}, {80, 1}, {70, 2}, {60, 1}] <- Top

Return:

    1

------------------------- DAY 6 -------------------------

    next(75)

Stack:

    Bottom -> [{100, 1}, {80, 1}, {70, 2}, {60, 1}] <- Top

    val = 0

First while iteration:

    Top price = 60

    60 <= 75 -> true

Accumulate:

    val = 0 + 1

    val = 1

Pop:

    Remove {60, 1}

New Stack:

    [{100, 1}, {80, 1}, {70, 2}]

Second while iteration:

    Top price = 70

    70 <= 75 -> true

Accumulate:

    val = 1 + 2

    val = 3

Pop:

    Remove {70, 2}

New Stack:

    [{100, 1}, {80, 1}]

Third while check:

    Top price = 80

    80 <= 75 -> false

Stop the loop.

Calculate:

    span = 1 + val

    span = 1 + 3

    span = 4

Push:

    {75, 4}

Stack:

    Bottom -> [{100, 1}, {80, 1}, {75, 4}] <- Top

Return:

    4

This is an especially important iteration.

We removed two pairs:

    {60, 1}
    {70, 2}

Instead of counting their individual days manually, we added:

    1 + 2 = 3

Then included the current day:

    1 + 3 = 4

------------------------- DAY 7 -------------------------

    next(85)

Stack:

    Bottom -> [{100, 1}, {80, 1}, {75, 4}] <- Top

    val = 0

First while iteration:

    Top price = 75

    75 <= 85 -> true

Accumulate:

    val = 0 + 4

    val = 4

Pop:

    Remove {75, 4}

New Stack:

    [{100, 1}, {80, 1}]

Second while iteration:

    Top price = 80

    80 <= 85 -> true

Accumulate:

    val = 4 + 1

    val = 5

Pop:

    Remove {80, 1}

New Stack:

    [{100, 1}]

Third while check:

    100 <= 85 -> false

Stop.

Calculate:

    span = 1 + 5

    span = 6

Push:

    {85, 6}

Final Stack:

    Bottom -> [{100, 1}, {85, 6}] <- Top

Return:

    6

------------------------- FINAL RESULTS -------------------------

Prices:

    [100, 80, 60, 70, 60, 75, 85]

Spans:

    [1, 1, 1, 2, 1, 4, 6]

The results are correct.

===============================================================================
14. VISUALIZING THE MONOTONIC PROPERTY
===============================================================================

After every next() call, the prices remaining in the Stack are strictly
decreasing from bottom to top.

Example:

    Stack:

        Bottom
          |
          v

        {100, 1}
        {80, 1}
        {75, 4}

          |
          v
         Top

Prices:

    100 > 80 > 75

Now suppose the next price is:

    90

We remove:

    75 <= 90

Then:

    80 <= 90

Then:

    100 <= 90 -> false

The Stack becomes:

    [{100, 1}]

Push:

    {90, 7}

Why span 7?

The removed entries represented:

    {75, 4}
    {80, 1}

Their total span:

    4 + 1 = 5

Include today's price:

    1 + 5 = 6

Correction to the visual example:

    If the previous Stack is exactly [{100, 1}, {80, 1}, {75, 4}],
    then the new span for 90 is:

        1 + 4 + 1 = 6

    So we push:

        {90, 6}

The final Stack is:

    [{100, 1}, {90, 6}]

The remaining prices are strictly decreasing.

===============================================================================
15. WHY DO WE STORE THE PREVIOUS SPAN?
===============================================================================

This is the most important optimization in the entire problem.

Suppose the Stack contains:

    [{100, 1}, {80, 1}, {70, 2}, {60, 1}]

A new price arrives:

    75

We remove:

    {60, 1}
    {70, 2}

Why can we add 1 + 2 directly?

Because the span stored with {70, 2} already represents two consecutive
days ending at that price, all of which are less than or equal to 70.

Since:

    70 <= 75

Those two days are also less than or equal to 75.

The {60, 1} entry represents one additional day.

Therefore:

    Total previous days included = 1 + 2 = 3

    Current day = 1

    New span = 4

The previous spans are reusable summaries of consecutive history.

This avoids revisiting each day individually.

===============================================================================
16. WHY DOES THE STACK REMAIN MONOTONIC?
===============================================================================

Let's establish the invariant.

After processing every price:

    Prices in the Stack are strictly decreasing from bottom to top.

Initially:

    The Stack is empty.

Therefore, the invariant holds.

Now suppose a new price arrives.

We repeatedly pop while:

    s.top().first <= price

After the loop stops, either:

    1. The Stack is empty, or
    2. The top price is greater than the current price.

We then push the current price.

If the Stack is empty, the current price becomes the only element.

Otherwise, the previous top is greater than the current price.

Therefore, pushing the current price preserves the strictly decreasing
order from bottom to top.

Thus, the monotonic property is maintained after every next() call.

===============================================================================
17. WHY IS THE TIME COMPLEXITY AMORTIZED O(1)?
===============================================================================

At first glance, the while loop may appear expensive.

Consider:

    while (!s.empty() && s.top().first <= price) {
        val += s.top().second;
        s.pop();
    }

In one call, it might remove many elements.

For example, if prices arrive in increasing order:

    [10, 20, 30, 40, 50]

The next(50) call can remove several previous Stack entries.

So why do we say each next() call has amortized O(1) time?

Let's analyze the total work.

Every stock price is:

    1. Pushed onto the Stack exactly once.
    2. Popped from the Stack at most once.

A price can never be popped twice because once it is removed, it is
permanently gone.

For n calls:

    Total pushes <= n

    Total pops <= n

Therefore, the total number of Stack operations over n calls is O(n).

The total time for n calls is:

    O(n)

Average amortized time per call:

    O(n) / n = O(1)

IMPORTANT DISTINCTION:

    Worst-case time for one individual next() call: O(n).

    Amortized time per next() call: O(1).

This distinction is very important in technical interviews.

===============================================================================
18. SPACE COMPLEXITY ANALYSIS
===============================================================================

We maintain:

    stack<pair<int, int>> s;

In the worst case, prices arrive in strictly decreasing order.

Example:

    [100, 90, 80, 70, 60]

Every new price is smaller than the previous price.

Therefore, the while loop never removes an existing entry.

The Stack can contain all n prices.

Maximum Stack size:

    n

Each entry contains:

    - One integer price.
    - One integer span.

Therefore:

    SPACE COMPLEXITY = O(n)

The local variables val and span require O(1) additional space.

===============================================================================
19. IMPORTANT EDGE CASES
===============================================================================

CASE 1: ONLY ONE PRICE

    Prices = [100]

    next(100) -> 1

    Explanation:
        The current day is always included.

CASE 2: STRICTLY DECREASING PRICES

    Prices = [100, 90, 80, 70]

    Spans = [1, 1, 1, 1]

    Explanation:
        Every previous price is greater than the current price.

        Nothing is popped.

CASE 3: STRICTLY INCREASING PRICES

    Prices = [10, 20, 30, 40]

    Spans = [1, 2, 3, 4]

    Explanation:
        Every new price removes all previous Stack entries.

CASE 4: EQUAL PRICES

    Prices = [50, 50, 50, 50]

    Spans = [1, 2, 3, 4]

    Explanation:
        Equal prices are included in the span.

        This is why we use <= rather than <.

CASE 5: A HIGHER PRICE AFTER A LONG DECREASE

    Prices = [100, 80, 60, 70, 90]

    Spans = [1, 1, 1, 2, 4]

    Explanation:
        The final price 90 removes the entries representing 70, 60,
        and 80, combining their spans.

CASE 6: A LOWER PRICE AFTER A HIGHER PRICE

    Prices = [100, 50, 75, 40]

    Spans = [1, 1, 2, 1]

    Explanation:
        The final price 40 cannot include the previous price 75.

===============================================================================
20. COMMON MISTAKES TO AVOID
===============================================================================

MISTAKE 1: DECLARING THE STACK INSIDE next()

Incorrect:

    int next(int price) {
        stack<pair<int, int>> s;
        ...
    }

Why is this wrong?

A new Stack would be created for every call.

Previous stock prices would be lost.

Correct:

    private:
        stack<pair<int, int>> s;

The Stack must persist as a class member.

MISTAKE 2: STORING ONLY THE PRICE

Incorrect approach:

    stack<int> s;

This can be used in some alternative implementations, but it does not
directly preserve the previously calculated span.

Our optimization relies on storing:

    {price, span}

MISTAKE 3: USING < INSTEAD OF <=

Incorrect:

    s.top().first < price

Why is this wrong?

A previous day with an equal price must also be included.

Correct:

    s.top().first <= price

MISTAKE 4: ADDING ONE INSTEAD OF THE STORED SPAN

Incorrect:

    val ++;

Why is this insufficient?

A single Stack entry may represent several consecutive days.

We must add:

    val += s.top().second;

MISTAKE 5: FORGETTING TO REMOVE THE PROCESSED ENTRY

If we do not call:

    s.pop();

The same previous price could be processed again during future calls.

MISTAKE 6: PUSHING ONLY THE PRICE

Incorrect:

    s.push({price, 1});

Why is this wrong?

We must preserve the newly calculated span so future prices can reuse it.

Correct:

    s.push({price, span});

MISTAKE 7: CLAIMING EVERY CALL IS STRICTLY O(1)

A single call can pop many entries.

The correct explanation is:

    Amortized O(1) per call.

    O(n) total time across n calls.

===============================================================================
21. INTERVIEW EXPLANATION
===============================================================================

If an interviewer asks you to explain your solution, you can say:

"I use a Monotonic Decreasing Stack that stores pairs of stock price
and previously calculated span.

For every new price, I remove all previous Stack entries whose prices
are less than or equal to the current price.

Whenever I remove an entry, I add its stored span to an accumulator.
This allows me to combine multiple consecutive previous days without
visiting them individually.

I then add one for the current day, calculate the new span, and push
the current price together with that span onto the Stack.

The Stack maintains decreasing prices from bottom to top.

Every price is pushed once and popped at most once. Therefore, although
one individual call may remove several entries, the total time across
n calls is O(n), giving amortized O(1) time per call.

The auxiliary space complexity is O(n)."

===============================================================================
22. RELATED MONOTONIC STACK PROBLEMS
===============================================================================

This problem is an important foundation for several other problems.

1. LeetCode #496 - Next Greater Element I

   Uses a Monotonic Stack to find the next greater element.

2. LeetCode #739 - Daily Temperatures

   Uses a Monotonic Stack to calculate how many days are needed to find
   a warmer temperature.

3. LeetCode #1475 - Final Prices With a Special Discount in a Shop

   Uses a Monotonic Stack to find the next smaller or equal price.

4. LeetCode #735 - Asteroid Collision

   Uses a Stack to simulate collisions between elements.

IMPORTANT DIFFERENCE:

    Stock Spanner:
        Looks backward and combines spans of previous prices.

    Daily Temperatures:
        Looks for the next greater temperature.

    Next Greater Element:
        Finds the next greater value.

These problems share the Stack concept but use different comparison
conditions and processing directions.

===============================================================================
23. FINAL TAKEAWAYS
===============================================================================

1. Stock span includes the current day.

2. Previous prices less than or equal to the current price are included.

3. A Monotonic Decreasing Stack maintains useful previous price boundaries.

4. Each Stack element stores:

       {price, span}

5. The first element of the pair represents the price.

6. The second element represents its previously calculated span.

7. Use <= because equal prices are included.

8. Add the stored span before popping the entry.

9. Calculate the current span using:

       span = 1 + val;

10. Push the current price and its new span.

11. The Stack must be a class member because next() is called repeatedly.

12. Every price is pushed once and popped at most once.

13. Amortized time complexity per call:

       O(1)

14. Total time across n calls:

       O(n)

15. Auxiliary space complexity:

       O(n)

16. The most important optimization:

       Combine previously calculated spans instead of revisiting
       every previous day.

===============================================================================
24. ORIGINAL ACCEPTED SOLUTION
===============================================================================

The following is your original solution from practice.

The implementation and logic are preserved.

===============================================================================
*/

#include <iostream>
#include <stack>
#include <utility>

using namespace std;

class StockSpanner {
private:
    stack<pair<int, int>> s;

public:
    StockSpanner() {

    }

    int next(int price) {
        int val = 0;
        int span = 0;

        while (!s.empty() && s.top().first <= price) {
            val += s.top().second;
            s.pop();
        }

        span = 1 + val;
        s.push({price, span});
        return span;
    }
};

/*
===============================================================================
                         END OF DOCUMENTATION
===============================================================================
*/