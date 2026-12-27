/*
================================================================================
                  LEETCODE #347 — TOP K FREQUENT ELEMENTS
================================================================================

Topic:
    Arrays
    Hashing
    Frequency Counting
    Priority Queue
    Heap
    Min Heap
    Pairs
    Top-K Problems

Difficulty:
    Medium

Language:
    C++

Primary Patterns:
    1. Frequency Counting using unordered_map.
    2. Top-K Selection using a Min Heap.
    3. Maintaining a heap of fixed maximum size K.

Core Data Structures:
    unordered_map<int, int>
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>>

Problem Link:
    https://leetcode.com/problems/top-k-frequent-elements/


================================================================================
1. PROBLEM STATEMENT — UNDERSTANDING THE REQUIREMENT
================================================================================

We are given:

    1. An integer array nums.
    2. An integer k.

Our task is to return the k most frequent elements from the array.

In simpler words:

    - Count how many times every distinct number appears.
    - Identify the numbers with the highest frequencies.
    - Return the k numbers that occur most frequently.

IMPORTANT:

We are returning the ORIGINAL ARRAY ELEMENTS.

We are NOT returning their frequencies.


EXAMPLE 1:

Input:

    nums = [1, 1, 1, 2, 2, 3]
    k = 2

Frequency calculation:

    1 -> 3
    2 -> 2
    3 -> 1

The two most frequent elements are:

    1 and 2

Output:

    [1, 2]

The output order does not matter.


EXAMPLE 2:

Input:

    nums = [1]
    k = 1

Frequency:

    1 -> 1

Only one distinct element exists.

Output:

    [1]


EXAMPLE 3:

Input:

    nums = [4, 4, 4, 5, 5, 6, 6, 6, 6, 7]
    k = 2

Frequency calculation:

    4 -> 3
    5 -> 2
    6 -> 4
    7 -> 1

The two most frequent elements are:

    6 and 4

Output:

    [6, 4]

IMPORTANT LEETCODE GUARANTEE:

The problem guarantees that the answer is unique.

We do not need to handle ambiguity about which element to select when
frequencies are tied at the Kth position.


================================================================================
2. INITIAL OBSERVATION — HOW WE APPROACHED THE PROBLEM
================================================================================

The problem naturally divides into two separate tasks.

TASK A:

    Calculate the frequency of every distinct element.

TASK B:

    Find the K elements with the highest frequencies.

For TASK A, we immediately identified:

    unordered_map<int, int>

For TASK B, we needed a data structure that could efficiently maintain
the K most frequent elements.

This led us to:

    priority_queue

More specifically:

    MIN HEAP


WHY NOT JUST SORT EVERYTHING?

We could calculate all frequencies, store the frequency-element pairs,
sort them, and select the first K elements.

That would work.

However, sorting all M distinct elements requires:

    O(M log M)

time.

We only need the K most frequent elements.

We do not necessarily need to sort every distinct element.

Instead, we can maintain a Min Heap containing at most K elements.

This is the key optimization.


OUR FINAL STRATEGY:

    1. Build a frequency map.
    2. Create a Min Heap of pairs.
    3. Traverse the frequency map.
    4. Insert each frequency-element pair into the heap.
    5. If heap size exceeds K, remove the smallest frequency.
    6. After processing all distinct elements, the heap contains
       the K most frequent elements.
    7. Extract the elements from the heap and return them.


================================================================================
3. PHASE ONE — FREQUENCY COUNTING USING unordered_map
================================================================================

Before selecting the K most frequent elements, we need to know how often
each distinct number occurs.

We use:

    unordered_map<int, int> freqMap;


WHAT DOES THIS MAP STORE?

    Key   = Original array element.
    Value = Frequency of that element.


EXAMPLE:

    nums = [1, 1, 1, 2, 2, 3]

After counting:

    1 -> 3
    2 -> 2
    3 -> 1


HOW DO WE BUILD THE MAP?

    for (int i = 0; i < n; i ++) {
        freqMap[nums[i]] ++;
    }


UNDERSTANDING THE STATEMENT:

    freqMap[nums[i]]++;

If the element does not exist in the map:

    - operator[] creates a new entry.
    - Its integer value is initially zero.
    - ++ increases it to one.

If the element already exists:

    - Its existing frequency is incremented.

After this loop, we know the frequency of every distinct element.


WHY unordered_map?

Because we need:

    - Fast average insertion.
    - Fast average lookup.
    - Efficient frequency counting.

Average time per operation:

    O(1)


================================================================================
4. PHASE TWO — INTRODUCTION TO priority_queue
================================================================================

This is one of the most important C++ concepts we learned in this problem.

We needed a data structure that could efficiently give us access to
the smallest frequency while maintaining only K candidates.

That data structure is a priority queue.


WHAT IS A PRIORITY QUEUE?

A priority_queue is a container adaptor in C++.

Unlike a normal queue:

    Normal queue:
        First In, First Out (FIFO).

A priority_queue:

    The element with the highest priority is available at the top.

By default, C++ priority_queue behaves as a MAX HEAP.

This means:

    The largest element is available at top().


DEFAULT MAX HEAP:

    priority_queue<int> pq;


Example:

    pq.push(10);
    pq.push(30);
    pq.push(20);

The top element is:

    pq.top() = 30


IMPORTANT OPERATIONS:

    push(value):
        Inserts an element into the priority queue.

    top():
        Returns a reference to the top element.

    pop():
        Removes the top element.

    empty():
        Checks whether the priority queue is empty.

    size():
        Returns the number of stored elements.


VERY IMPORTANT:

    pop() does NOT return the removed element.

If we need the top element, we must first access:

    pq.top();

Then remove it:

    pq.pop();


================================================================================
5. MAX HEAP VS MIN HEAP
================================================================================

There are two important types of heaps.


A. MAX HEAP
-----------

A Max Heap keeps the largest element at the top.

Declaration:

    priority_queue<int> maxHeap;


Example:

    Insert:

        10
        30
        20

    Top:

        30


B. MIN HEAP
-----------

A Min Heap keeps the smallest element at the top.

Declaration:

    priority_queue<int, vector<int>, greater<int>> minHeap;


Example:

    Insert:

        10
        30
        20

    Top:

        10


WHY DOES THE DECLARATION LOOK DIFFERENT?

Because the priority_queue template accepts three main parameters.

    priority_queue<
        DataType,
        UnderlyingContainer,
        Comparator
    >


Let's understand them separately.


FIRST PARAMETER — DataType
--------------------------

This tells the priority_queue what type of elements it will store.

For a normal integer heap:

    int

For our problem:

    pair<int, int>


SECOND PARAMETER — UnderlyingContainer
--------------------------------------

This specifies the container used internally to store the elements.

For a priority_queue, the standard default container is:

    vector<int>

For our pair heap:

    vector<pair<int, int>>


THIRD PARAMETER — Comparator
----------------------------

This controls the priority ordering.

For a Max Heap of integers:

    less<int>

For a Min Heap of integers:

    greater<int>

Therefore:

    priority_queue<int, vector<int>, greater<int>>

creates a Min Heap of integers.


================================================================================
6. UNDERSTANDING PAIRS IN A PRIORITY QUEUE
================================================================================

Our problem does not require us to store only frequencies.

We need both:

    1. Frequency.
    2. Original element.

Therefore, we use:

    pair<int, int>


WHAT DOES OUR PAIR REPRESENT?

We decided to store:

    {frequency, element}


For example:

    {3, 1}

Means:

    Element 1 appears 3 times.


ANOTHER EXAMPLE:

    {2, 5}

Means:

    Element 5 appears 2 times.


WHY STORE FREQUENCY FIRST?

Because we want the heap to prioritize frequency.

C++ pairs are compared lexicographically.

This means:

    1. First compare .first.
    2. If .first values are equal, compare .second.


EXAMPLE:

    pair A = {3, 10}
    pair B = {5, 20}

Comparison:

    First values:

        3 and 5

    Since 5 is greater than 3, pair B is greater.


ANOTHER EXAMPLE:

    pair A = {3, 10}
    pair B = {3, 20}

First values are equal.

Therefore, compare second values:

    10 and 20

Pair B is greater.


IMPORTANT:

Because our frequency is stored in .first, the heap ordering is primarily
based on frequency.

The element is stored in .second so we can retrieve it when building
the answer.


================================================================================
7. UNDERSTANDING OUR EXACT MIN HEAP DECLARATION
================================================================================

OUR CODE:

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > minHeap;


Let's understand every part.


PART 1:

    pair<int, int>

The heap stores pairs.

Each pair represents:

    {frequency, element}


PART 2:

    vector<pair<int, int>>

This is the underlying container used by the priority_queue.

It stores our pairs internally.


PART 3:

    greater<pair<int, int>>

This comparator makes the priority queue behave as a Min Heap.

The smallest pair according to pair comparison is placed at the top.

Since the first pair value represents frequency:

    The smallest frequency is at the top.

If frequencies are equal:

    The smaller element value is at the top.


COMPLETE MEANING:

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > minHeap;


This creates a Min Heap of:

    {frequency, element}

with the smallest frequency at the top.


================================================================================
8. WHY DID WE CHOOSE A MIN HEAP INSTEAD OF A MAX HEAP?
================================================================================

This is the most important reasoning behind our solution.


OUR REQUIREMENT:

We need the K MOST FREQUENT elements.

Suppose:

    k = 2

And our frequency pairs are:

    {5, 10}
    {3, 20}
    {2, 30}
    {1, 40}


The two most frequent elements should be:

    {5, 10}
    {3, 20}


We need to remove:

    {2, 30}
    {1, 40}


A Min Heap keeps the smallest frequency at its top.

This allows us to efficiently remove the weakest candidate whenever
we have more than K candidates.


THE FIXED-SIZE HEAP IDEA:

We maintain:

    Heap size <= K


Whenever we insert a new pair:

    If heap size becomes greater than K:

        Remove the smallest frequency.

This means we continuously discard the weakest candidate.

After processing every distinct element:

    The heap contains the K largest frequencies.


WHY NOT USE A MAX HEAP?

A Max Heap gives us the largest frequency at the top.

But our selection strategy needs to remove the smallest frequency
whenever the heap exceeds K.

A Min Heap makes that operation immediately available through top().

Therefore, a Min Heap is the natural choice for this fixed-size
Top-K approach.


================================================================================
9. PHASE THREE — INSERTING FREQUENCIES INTO THE MIN HEAP
================================================================================

OUR CODE:

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {

        minHeap.push({it->second, it->first});

        if (minHeap.size() > k) {
            minHeap.pop();
        }
    }


Let's understand the most important statement:

    minHeap.push({it->second, it->first});


We know:

    it->first  = Original element.
    it->second = Frequency.


But our pair format is:

    {frequency, element}


Therefore, we write:

    {it->second, it->first}


Example:

    freqMap contains:

        10 -> 3
        20 -> 5
        30 -> 2

We insert:

    {3, 10}
    {5, 20}
    {2, 30}


WHY NOT WRITE:

    minHeap.push({it->first, it->second});

Because that would store:

    {element, frequency}

The heap would prioritize the element values instead of frequencies.

Our desired priority would be lost.


================================================================================
10. UNDERSTANDING THE MOST IMPORTANT CONDITION
================================================================================

OUR CODE:

    if (minHeap.size() > k) {
        minHeap.pop();
    }


Let's break it down.


WHY CHECK minHeap.size() > k?

Because we only want to maintain K candidates.

Suppose:

    k = 2


FIRST INSERTION:

    minHeap contains one element.

    size = 1

Since:

    1 > 2

is false, we do not remove anything.


SECOND INSERTION:

    minHeap contains two elements.

    size = 2

Since:

    2 > 2

is false, we do not remove anything.


THIRD INSERTION:

    minHeap contains three elements.

    size = 3

Since:

    3 > 2

is true, we remove the smallest pair.

Now:

    size = 2


WHY REMOVE THE TOP?

Because our heap is a Min Heap.

Therefore:

    minHeap.top()

contains the pair with the smallest frequency.

By removing it, we discard the weakest candidate.


WHAT HAPPENS AFTER EVERY INSERTION?

The heap never contains more than K elements after the condition finishes.

Its size is always:

    min(K, number of processed distinct elements)


This is the fixed-size heap technique.


================================================================================
11. COMPLETE DRY RUN — EXAMPLE 1
================================================================================

INPUT:

    nums = [1, 1, 1, 2, 2, 3]
    k = 2


INITIAL STATE:

    freqMap = {}
    minHeap = {}
    ans = {}


----------------------------------------
PHASE A — BUILD THE FREQUENCY MAP
----------------------------------------

Read nums[0] = 1:

    freqMap[1] = 1


Read nums[1] = 1:

    freqMap[1] = 2


Read nums[2] = 1:

    freqMap[1] = 3


Read nums[3] = 2:

    freqMap[2] = 1


Read nums[4] = 2:

    freqMap[2] = 2


Read nums[5] = 3:

    freqMap[3] = 1


FINAL FREQUENCY MAP:

    1 -> 3
    2 -> 2
    3 -> 1


----------------------------------------
PHASE B — INSERT PAIRS INTO THE MIN HEAP
----------------------------------------

We are using:

    k = 2


IMPORTANT:

unordered_map does not guarantee iteration order.

For this dry run, we assume the entries are visited in the order:

    1 -> 3
    2 -> 2
    3 -> 1

The actual order may be different.


INSERTION 1:

Current map entry:

    1 -> 3

Pair inserted:

    {3, 1}

Heap:

    {3, 1}

Heap size:

    1

Check:

    1 > 2

False.

No removal.


INSERTION 2:

Current map entry:

    2 -> 2

Pair inserted:

    {2, 2}

Heap logically contains:

    {2, 2}
    {3, 1}

Top:

    {2, 2}

Why?

Because this is a Min Heap and frequency 2 is smaller than frequency 3.

Heap size:

    2

Check:

    2 > 2

False.

No removal.


INSERTION 3:

Current map entry:

    3 -> 1

Pair inserted:

    {1, 3}

Heap logically contains:

    {1, 3}
    {3, 1}
    {2, 2}

Top:

    {1, 3}

Why?

Because frequency 1 is the smallest.

Heap size:

    3

Check:

    3 > 2

TRUE.

Therefore:

    minHeap.pop();


The smallest pair is removed:

    {1, 3}


Heap after removal:

    {2, 2}
    {3, 1}

Heap size:

    2


FINAL HEAP:

    {2, 2}
    {3, 1}


INTERPRETATION:

    {2, 2} means element 2 has frequency 2.

    {3, 1} means element 1 has frequency 3.


The heap now contains the two most frequent elements.


----------------------------------------
PHASE C — BUILDING THE ANSWER VECTOR
----------------------------------------

OUR CODE:

    while (!minHeap.empty()) {
        ans.push_back(minHeap.top().second);
        minHeap.pop();
    }


CURRENT HEAP:

    {2, 2}
    {3, 1}


FIRST EXTRACTION:

    minHeap.top() = {2, 2}

We access:

    minHeap.top().second

This gives:

    2

Push into ans:

    ans = [2]

Remove the top pair.


SECOND EXTRACTION:

    minHeap.top() = {3, 1}

We access:

    minHeap.top().second

This gives:

    1

Push into ans:

    ans = [2, 1]

Remove the top pair.


Heap is now empty.

Final answer:

    [2, 1]


Expected answer:

    [1, 2]

Both are correct because the problem allows any output order.


================================================================================
12. DRY RUN TABLE — COMPLETE HEAP PROCESS
================================================================================

Input:

    nums = [1, 1, 1, 2, 2, 3]
    k = 2


    +-------------+----------------+----------------+-------------------+
    | Operation   | Inserted Pair  | Heap Size      | Action            |
    +-------------+----------------+----------------+-------------------+
    | Insert 1    | {3, 1}         | 1              | Keep              |
    | Insert 2    | {2, 2}         | 2              | Keep              |
    | Insert 3    | {1, 3}         | 3              | Remove {1, 3}     |
    +-------------+----------------+----------------+-------------------+


Final retained pairs:

    {2, 2}
    {3, 1}


Extracted elements:

    [2, 1]


================================================================================
13. WHY DOES THE FIXED-SIZE MIN HEAP WORK?
================================================================================

This is the correctness foundation of our approach.


OUR GOAL:

We need to retain the K largest frequencies.


MIN HEAP PROPERTY:

The smallest frequency among the retained candidates is always available
at the top.


IMPORTANT INVARIANT:

After processing each frequency-map entry, the heap contains the K largest
frequencies seen so far, or all frequencies seen so far if fewer than K
have been processed.


LET'S UNDERSTAND THIS.


INITIAL CONDITION:

Before processing anything:

    Heap is empty.

It correctly contains the largest zero frequencies.


WHEN A NEW PAIR ARRIVES:

There are two possibilities.


CASE 1 — HEAP HAS FEWER THAN K ELEMENTS AFTER INSERTION

We keep the new pair.

There are not yet K+1 candidates, so nothing needs to be removed.


CASE 2 — HEAP HAS K+1 ELEMENTS AFTER INSERTION

We remove the smallest pair.

Why is this correct?

Because among K+1 candidates, the smallest frequency cannot belong
to the K largest frequencies.

Removing it leaves exactly the K largest frequencies among all
elements processed so far.


REPEATING THIS PROCESS:

Every new pair is considered.

The weakest candidate is discarded whenever necessary.

Therefore, after all M distinct elements are processed, the heap contains
the K largest frequencies among all distinct elements.


CONCLUSION:

The final heap contains the K most frequent elements.

Our extraction loop returns their original values.

Therefore, the algorithm is correct.


================================================================================
14. WHY DO WE USE .second WHEN BUILDING ans?
================================================================================

This is a very important detail in our implementation.


OUR PAIR FORMAT:

    {frequency, element}


Therefore:

    .first  = Frequency
    .second = Original element


WHEN WE WRITE:

    minHeap.top().first

We obtain the frequency.


WHEN WE WRITE:

    minHeap.top().second

We obtain the original number.


OUR ANSWER MUST CONTAIN:

    Original numbers.

Not frequencies.


THEREFORE, THIS IS CORRECT:

    ans.push_back(minHeap.top().second);


A COMMON MISTAKE WOULD BE:

    ans.push_back(minHeap.top().first);


That would return frequencies instead of array elements.

Always remember the pair structure we selected.


================================================================================
15. WHY IS THE OUTPUT ORDER NOT GUARANTEED?
================================================================================

Our final extraction loop is:

    while (!minHeap.empty()) {
        ans.push_back(minHeap.top().second);
        minHeap.pop();
    }


Because we use a Min Heap, the elements are extracted in increasing
frequency order among the retained K elements.

For example:

    Heap contains:

        {2, 10}
        {5, 20}
        {8, 30}

Extraction order:

    10
    20
    30


This is not descending frequency order.

However, LeetCode #347 allows the answer to be returned in any order.

Therefore, we do not need to reverse or sort the answer.


IMPORTANT:

The heap is used to SELECT the correct K elements.

It is not being used to produce a specially ordered final vector.


================================================================================
16. TIME COMPLEXITY ANALYSIS — DETAILED
================================================================================

Let:

    n = Total number of elements in nums.

    M = Number of distinct elements in nums.

    k = Number of elements we need to return.

Since:

    M <= n


PHASE A — BUILDING THE FREQUENCY MAP
-------------------------------------

Code:

    for (int i = 0; i < n; i ++) {
        freqMap[nums[i]] ++;
    }


The loop visits all n elements.

Each unordered_map access and update takes O(1) average time.

Therefore:

    Average time = O(n)


PHASE B — BUILDING THE MIN HEAP
--------------------------------

Code:

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {

        minHeap.push({it->second, it->first});

        if (minHeap.size() > k) {
            minHeap.pop();
        }
    }


The map contains M distinct elements.

Therefore, the loop executes M times.


HEAP PUSH:

Each insertion into a heap of size at most K takes:

    O(log K)


HEAP POP:

Each removal from a heap of size at most K takes:

    O(log K)


In each iteration:

    - One push is performed.
    - At most one pop is performed.

Therefore:

    O(log K) per iteration.

Across M iterations:

    O(M log K)


PHASE C — EXTRACTING THE ANSWER
--------------------------------

Code:

    while (!minHeap.empty()) {
        ans.push_back(minHeap.top().second);
        minHeap.pop();
    }


The heap contains at most K elements.

Each pop takes:

    O(log K)

There are at most K extractions.

Therefore:

    O(K log K)


TOTAL TIME COMPLEXITY
---------------------

Frequency counting:

    O(n)

Heap processing:

    O(M log K)

Answer extraction:

    O(K log K)


Total:

    O(n + M log K + K log K)


Since:

    K <= M

We can simplify:

    O(n + M log K)


FINAL AVERAGE TIME COMPLEXITY:

    O(n + M log K)


Since M <= n, it is also bounded by:

    O(n log K)

for K >= 2, although O(n + M log K) is the more informative expression.


IMPORTANT SPECIAL CASE:

When K = 1:

    log(1) = 0 mathematically, but heap insertion/removal still has
    constant cost for a heap of bounded size.

A more precise practical expression is:

    O(n + M log(K + 1))

or simply:

    O(n + M log K) with the conventional understanding that the
    heap operations are constant when K = 1.


HASH TABLE WORST-CASE NOTE:

unordered_map operations are O(1) on average.

Under pathological hash collisions, the frequency-map phase can
degrade substantially.

The usual expected complexity assumes normal hash-table behavior.


================================================================================
17. SPACE COMPLEXITY ANALYSIS — DETAILED
================================================================================

Our solution uses several data structures.


A. FREQUENCY MAP
----------------

    unordered_map<int, int> freqMap;

It stores one entry per distinct number.

Number of distinct numbers:

    M

Space:

    O(M)


B. MIN HEAP
-----------

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > minHeap;


We maintain:

    Heap size <= K

Space:

    O(K)


C. ANSWER VECTOR
----------------

    vector<int> ans;

The answer contains exactly K elements.

Space:

    O(K)


TOTAL AUXILIARY SPACE
---------------------

    O(M) + O(K) + O(K)

Since K <= M:

    O(M)


FINAL SPACE COMPLEXITY:

    O(M)


Since M <= n:

    O(n)


IMPORTANT:

The answer vector is technically output storage. If we count all additional
storage including the returned answer, total space is O(M).

If discussing auxiliary working storage excluding the returned answer:

    O(M + K) = O(M)


================================================================================
18. COMPARISON WITH THE SORTING APPROACH
================================================================================

There is another common solution for this problem.


SORTING APPROACH:

    1. Build the frequency map.
    2. Store {frequency, element} pairs in a vector.
    3. Sort the vector in descending frequency order.
    4. Return the first K elements.


COMPLEXITY:

    Frequency counting:

        O(n)

    Sorting M pairs:

        O(M log M)

    Extracting K elements:

        O(K)

Total:

    O(n + M log M)


OUR MIN HEAP APPROACH:

    Frequency counting:

        O(n)

    Maintaining K elements:

        O(M log K)

    Extracting K elements:

        O(K log K)


Total:

    O(n + M log K)


WHEN IS OUR APPROACH BETTER?

When K is much smaller than M.

For example:

    M = 100,000
    K = 5

Sorting all 100,000 entries is unnecessary if we only need five.

A Min Heap allows us to maintain only five candidates.


WHEN M AND K ARE SIMILAR?

If K is close to M, the heap may offer less advantage over sorting.

The best approach depends on the relationship between K and M.


================================================================================
19. OTHER POSSIBLE APPROACH — BUCKET SORT
================================================================================

There is another interesting solution to Top K Frequent Elements.

It uses bucket sorting.


CORE IDEA:

The maximum possible frequency of an element is n.

We can create buckets indexed by frequency.

For example:

    nums = [1, 1, 1, 2, 2, 3]

Frequencies:

    1 -> 3
    2 -> 2
    3 -> 1


Buckets:

    Frequency 1: [3]
    Frequency 2: [2]
    Frequency 3: [1]


Then traverse the buckets from highest frequency to lowest frequency.

Collect elements until we have K elements.


COMPLEXITY:

    Frequency counting:

        O(n)

    Building buckets:

        O(n)

    Traversing buckets:

        O(n)

Total:

    O(n)


Space:

    O(n)


WHY DID WE NOT USE IT TODAY?

Because our goal was to learn and implement the heap-based Top-K pattern.

The Min Heap solution is particularly valuable for interview preparation
because the same fixed-size heap technique applies to many other problems.


================================================================================
20. COMMON MISTAKES AND THINGS TO AVOID
================================================================================

MISTAKE 1 — USING A MAX HEAP INSTEAD OF A MIN HEAP
--------------------------------------------------

Our strategy is:

    Insert a new candidate.

    If size exceeds K:

        Remove the smallest frequency.

A Min Heap gives us the smallest frequency at top().

A Max Heap would put the largest frequency at the top, which is not what
we want to remove.

Therefore, we use a Min Heap.


MISTAKE 2 — STORING THE PAIR IN THE WRONG ORDER
-----------------------------------------------

Correct:

    {frequency, element}

Incorrect for our intended ordering:

    {element, frequency}

The heap prioritizes pair.first.

Therefore, frequency must be stored in .first.


MISTAKE 3 — USING THE WRONG COMPARATOR
--------------------------------------

Correct:

    greater<pair<int, int>>

This produces a Min Heap.

Using the default comparator would create a Max Heap.


MISTAKE 4 — FORGETTING TO LIMIT THE HEAP SIZE
---------------------------------------------

If we only push every frequency pair without removing anything:

    The heap will contain all M distinct elements.

Then we are no longer using the fixed-size K optimization.

We must include:

    if (minHeap.size() > k) {
        minHeap.pop();
    }


MISTAKE 5 — RETURNING THE FREQUENCY INSTEAD OF THE ELEMENT
----------------------------------------------------------

Correct:

    ans.push_back(minHeap.top().second);


Because:

    .second = Original element.


MISTAKE 6 — THINKING pop() RETURNS THE REMOVED ELEMENT
------------------------------------------------------

It does not.

Correct:

    int value = pq.top();
    pq.pop();


MISTAKE 7 — ASSUMING HEAP EXTRACTION IS DESCENDING
-------------------------------------------------

Our Min Heap extracts pairs in increasing pair order.

The answer does not need to be sorted for LeetCode #347.

Do not add unnecessary sorting or reversing.


MISTAKE 8 — CONFUSING N AND M
-----------------------------

Remember:

    n = Total number of array elements.

    M = Number of distinct array elements.

The frequency map and heap are processed over M entries, not n entries.


================================================================================
21. IMPORTANT C++ HEAP OPERATIONS — QUICK REFERENCE
================================================================================

MAX HEAP OF INTEGERS:

    priority_queue<int> pq;


MIN HEAP OF INTEGERS:

    priority_queue<int, vector<int>, greater<int>> pq;


MAX HEAP OF PAIRS:

    priority_queue<pair<int, int>> pq;


MIN HEAP OF PAIRS:

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;


INSERT:

    pq.push(value);


ACCESS TOP:

    pq.top();


REMOVE TOP:

    pq.pop();


CHECK EMPTY:

    pq.empty();


GET SIZE:

    pq.size();


IMPORTANT PAIR ACCESS:

    pq.top().first
    pq.top().second


FOR OUR PROBLEM:

    pq.top().first:

        Frequency.


    pq.top().second:

        Original element.


================================================================================
22. INTERVIEW EXPLANATION — HOW TO PRESENT THIS SOLUTION
================================================================================

If an interviewer asks:

"How would you find the K most frequent elements?"

A strong explanation would be:


"I would first use an unordered_map to calculate the frequency of every
distinct element in the array.

After building the frequency map, I would use a Min Heap containing pairs
of the form {frequency, element}.

The heap would maintain at most K elements.

For every entry in the frequency map, I would insert its frequency-element
pair into the heap.

If the heap size becomes greater than K, I would remove the top element.

Because this is a Min Heap, the top contains the smallest frequency among
the currently retained candidates.

By removing it, we discard the weakest candidate and preserve the K largest
frequencies seen so far.

After processing all distinct elements, the heap contains the K most
frequent elements.

Finally, I would extract the original elements using the second member
of each pair and return them.

Let n be the total number of input elements and M be the number of distinct
elements.

The expected time complexity is O(n + M log K), and the auxiliary working
space complexity is O(M)."


================================================================================
23. WHEN SHOULD WE RECOGNIZE THIS PATTERN?
================================================================================

This problem teaches a very important interview pattern:

    TOP-K ELEMENTS USING A FIXED-SIZE MIN HEAP


Look for this pattern when a problem asks for:

    - K largest elements.
    - K smallest elements.
    - K most frequent elements.
    - K least frequent elements.
    - K elements closest to a target.
    - K elements with the highest scores.
    - Top K records based on some metric.


GENERAL TEMPLATE:

    Create a Min Heap.

    For every candidate:

        Push candidate.

        If heap size > K:

            Pop the smallest candidate.


At the end:

    Heap contains the K largest candidates according to the chosen
    comparison rule.


WHY A MIN HEAP FOR K LARGEST?

Because the smallest among the selected candidates must be easy to remove.

WHY A MAX HEAP FOR K SMALLEST?

Because the largest among the selected candidates must be easy to remove.


THIS IS A VERY IMPORTANT INTERVIEW RULE.


================================================================================
24. FINAL LEARNING TAKEAWAYS
================================================================================

1. unordered_map is useful for frequency counting.

2. priority_queue is a C++ container adaptor that maintains priority order.

3. The default priority_queue is a Max Heap.

4. greater<int> can be used to create a Min Heap of integers.

5. A priority_queue of pairs can store two related values together.

6. C++ pairs are compared lexicographically.

7. In our solution, the pair format is:

       {frequency, element}

8. The first pair member determines the primary heap ordering.

9. greater<pair<int, int>> creates a Min Heap of pairs.

10. A Min Heap gives access to the smallest frequency at top().

11. Maintaining heap size K allows us to discard weak candidates.

12. After processing all distinct elements, the heap contains the K largest
    frequencies.

13. We use .second to retrieve original elements.

14. The output order does not matter for this problem.

15. The average time complexity is:

       O(n + M log K)

16. The auxiliary working space complexity is:

       O(M)

17. The fixed-size heap pattern is useful for many interview problems.


MOST IMPORTANT PATTERN TO REMEMBER:

    FREQUENCY MAP + FIXED-SIZE MIN HEAP

    Step 1:
        Count frequencies.

    Step 2:
        Push {frequency, element} into the Min Heap.

    Step 3:
        If heap size > K, pop the smallest frequency.

    Step 4:
        Extract the original elements.


================================================================================
25. PERSONAL PRACTICE RECORD
================================================================================

Problem:
    LeetCode #347 — Top K Frequent Elements

Topic:
    Hashing, Frequency Counting, Priority Queue, Min Heap

Difficulty:
    Medium

Initial Understanding:
    Frequency counting using unordered_map.

New Concept Learned:
    C++ priority_queue.

Concepts Studied in Depth:

    1. Default Max Heap.
    2. Min Heap.
    3. priority_queue template parameters.
    4. Underlying vector container.
    5. greater comparator.
    6. Pair storage.
    7. Lexicographical pair comparison.
    8. push(), top(), pop(), empty(), size().
    9. Fixed-size heap technique.
    10. Top-K optimization.

Final Approach:
    unordered_map + Min Heap of pairs.

Pair Representation:

    {frequency, element}

Implementation:
    Independently developed by the learner.

Result:
    Accepted on LeetCode.

Key Achievement:

    Successfully combined frequency counting with a fixed-size Min Heap
    to solve a Medium-level Top-K problem.

Most Important Learning:

    A Min Heap of size K allows us to maintain the K largest values
    without sorting all M candidates.


================================================================================
26. ORIGINAL ACCEPTED SOLUTION — PRESERVED
================================================================================

The following is the original solution submitted by the learner.

Its logic and structure are preserved.


================================================================================
*/

#include <vector>
#include <unordered_map>
#include <queue>
#include <functional>
using namespace std;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freqMap;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
        vector<int> ans;
        int n = nums.size();

        for (int i = 0; i < n; i ++) {
            freqMap[nums[i]] ++;
        }

        for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {
            minHeap.push({it->second, it->first});

            if (minHeap.size() > k) {
                minHeap.pop();
            }
        }

        while (!minHeap.empty()) {
            ans.push_back(minHeap.top().second);
            minHeap.pop();
        }

        return ans;
    }
};

/*
================================================================================
                    END OF LEETCODE #347 DOCUMENTATION
================================================================================
*/