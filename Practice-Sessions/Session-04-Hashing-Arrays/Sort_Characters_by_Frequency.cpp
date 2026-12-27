/*
===============================================================================
                  LEETCODE #451 - SORT CHARACTERS BY FREQUENCY
===============================================================================

Difficulty: Medium

Topics:
    - String
    - Hash Table
    - Greedy
    - Sorting
    - Heap / Priority Queue

Data Structures:
    - unordered_map<char, int>
    - priority_queue<pair<int, char>>

Approach:
    Frequency Counting + Max Heap

Language:
    C++

===============================================================================
1. PROBLEM STATEMENT
===============================================================================

Given a string s, sort it in decreasing order based on the frequency of
the characters.

The frequency of a character is the number of times it appears in the
string.

Return the sorted string.

If multiple answers are possible, return any of them.

Example 1:

    Input:
        s = "tree"

    Possible Output:
        "eert"

    Explanation:

        Character     Frequency

            t             1
            r             1
            e             2

        The character 'e' appears twice, while 't' and 'r' appear once.

        Therefore, characters with higher frequency must appear first.

        "eert" is a valid answer.

        "eetr" is also valid.

Example 2:

    Input:
        s = "cccaaa"

    Possible Output:
        "cccaaa"

    Explanation:

        Character     Frequency

            c             3
            a             3

        Both characters have the same frequency.

        Either order is acceptable.

Example 3:

    Input:
        s = "Aabb"

    Possible Output:
        "bbAa"

    Explanation:

        Character     Frequency

            A             1
            a             1
            b             2

        The character 'b' must appear first because it has the highest
        frequency.

        The relative order of characters having equal frequency does not
        matter.

IMPORTANT:

    We do not need to sort characters alphabetically.

    We only need to arrange them according to their frequency in
    descending order.

===============================================================================
2. UNDERSTANDING THE CORE REQUIREMENT
===============================================================================

Before writing code, we need to understand exactly what the problem asks.

Suppose:

    s = "aaabbcccc"

Let's count the occurrences:

    Character       Frequency

        a                3
        b                2
        c                4

The required order is:

    c -> a -> b

Because:

    frequency(c) = 4
    frequency(a) = 3
    frequency(b) = 2

Therefore, a valid output is:

    "ccccaaabb"

Notice that we are not sorting individual characters.

We are sorting GROUPS of characters according to their frequencies.

This observation is important because it suggests a better strategy:

    1. Count every character.
    2. Arrange characters by frequency.
    3. Append each character as many times as its frequency.

This is exactly what our solution does.

===============================================================================
3. OUR APPROACH: HASH MAP + MAX HEAP
===============================================================================

Our solution has three main phases.

PHASE 1:
    Count the frequency of every character using unordered_map.

PHASE 2:
    Insert every character and its frequency into a Max Heap.

PHASE 3:
    Repeatedly extract the character with the highest frequency and append
    it to the answer.

Let's understand each phase in detail.

===============================================================================
4. PHASE 1 - FREQUENCY COUNTING USING unordered_map
===============================================================================

Our declaration:

    unordered_map<char, int> freqMap;

This Hash Map stores:

    Key   = Character
    Value = Frequency of that character

For example:

    freqMap['a'] = 3;
    freqMap['b'] = 2;
    freqMap['c'] = 4;

The declaration:

    unordered_map<char, int> freqMap;

means that every character is associated with an integer frequency.

Now look at our first loop:

    for (int i = 0; i < n; i ++) {
        freqMap[s[i]] ++;
    }

Let's understand it.

First:

    int n = s.length();

This stores the length of the input string.

Then:

    s[i]

Accesses the character at index i.

For every character, we increment its frequency:

    freqMap[s[i]] ++;

IMPORTANT C++ CONCEPT:

When we access a key using operator[] and that key does not already
exist, unordered_map inserts the key with a default-initialized value.

For an int, that initial value is zero.

Therefore:

    freqMap[s[i]] ++;

works even when the character appears for the first time.

It automatically:

    - Creates the key if it does not exist.
    - Initializes its frequency to zero.
    - Increments the frequency by one.

EXAMPLE:

    s = "banana"

Initially:

    freqMap = {}

Iteration 1:

    i = 0
    s[0] = 'b'

    freqMap['b'] ++;

    Map:
        b -> 1

Iteration 2:

    i = 1
    s[1] = 'a'

    freqMap['a'] ++;

    Map:
        b -> 1
        a -> 1

Iteration 3:

    i = 2
    s[2] = 'n'

    freqMap['n'] ++;

    Map:
        b -> 1
        a -> 1
        n -> 1

Iteration 4:

    i = 3
    s[3] = 'a'

    freqMap['a'] ++;

    Map:
        b -> 1
        a -> 2
        n -> 1

Iteration 5:

    i = 4
    s[4] = 'n'

    freqMap['n'] ++;

    Map:
        b -> 1
        a -> 2
        n -> 2

Iteration 6:

    i = 5
    s[5] = 'a'

    freqMap['a'] ++;

    Map:
        b -> 1
        a -> 3
        n -> 2

FINAL FREQUENCY MAP:

    Character       Frequency

        b                1
        a                3
        n                2

Frequency counting is complete.

We now know exactly how many times each distinct character appears.

===============================================================================
5. PHASE 2 - UNDERSTANDING priority_queue
===============================================================================

This is one of the most important concepts in this problem.

Our declaration:

    priority_queue<pair<int, char>> maxHeap;

Let's break it down carefully.

First, what is a Priority Queue?

A priority_queue is a C++ container adapter that gives us access to the
element with the highest priority.

By default, C++ priority_queue uses a Max Heap.

A Max Heap ensures that the largest element is available at the top.

For example:

    priority_queue<int> pq;

    pq.push(10);
    pq.push(30);
    pq.push(20);

The top element is:

    pq.top() = 30

Even though we inserted 10 first, 30 is at the top because it is the
largest element.

The priority queue internally maintains its heap structure.

We do not need to manually sort the elements every time we insert one.

IMPORTANT PRIORITY QUEUE OPERATIONS:

    push(value):
        Inserts an element into the heap.

    top():
        Returns a reference to the highest-priority element.

    pop():
        Removes the highest-priority element.

    empty():
        Checks whether the heap is empty.

    size():
        Returns the number of elements currently in the heap.

IMPORTANT:

    pop() does not return the removed element.

    If we want to access an element before removing it, we must first
    use top(), store its value, and then call pop().

===============================================================================
6. UNDERSTANDING OUR SPECIFIC MAX HEAP DECLARATION
===============================================================================

Our code:

    priority_queue<pair<int, char>> maxHeap;

We are not storing individual integers.

We are storing pairs.

The pair contains:

    first  = frequency
    second = character

For example:

    {3, 'a'}
    {2, 'b'}
    {4, 'c'}

These pairs represent:

    Character       Frequency

        a                3
        b                2
        c                4

Why are we using pair<int, char>?

Because we need to store two related pieces of information together:

    1. How frequently does the character appear?
    2. Which character has that frequency?

The frequency determines the priority.

The character is the actual value we need to append to our answer.

The declaration:

    pair<int, char>

means:

    first  -> int
    second -> char

For example:

    pair<int, char> p = {5, 'x'};

    p.first  = 5
    p.second = 'x'

===============================================================================
7. HOW DOES C++ COMPARE PAIRS INSIDE THE MAX HEAP?
===============================================================================

This is a very important C++ concept.

When we use:

    priority_queue<pair<int, char>> maxHeap;

C++ uses the default comparison behavior for pairs.

Pairs are compared lexicographically.

That means:

    1. First, compare the .first values.
    2. If the .first values are equal, compare the .second values.

Example:

    pair<int, char> p1 = {5, 'a'};
    pair<int, char> p2 = {3, 'z'};

Comparison:

    p1 > p2

Because:

    5 > 3

The first value decides the comparison.

Another example:

    pair<int, char> p1 = {3, 'a'};
    pair<int, char> p2 = {3, 'z'};

Their frequencies are equal.

C++ compares their second values:

    'z' > 'a'

Therefore, the pair {3, 'z'} has higher priority in this Max Heap.

IMPORTANT FOR OUR PROBLEM:

    The primary priority is frequency.

    The character is only used as a tie-breaker when two frequencies
    are equal.

The problem allows any valid ordering among characters with equal
frequency.

Therefore, this tie-breaking behavior is completely acceptable.

===============================================================================
8. PHASE 2 - INSERTING PAIRS INTO THE MAX HEAP
===============================================================================

Our code:

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {
        maxHeap.push({it->second, it->first});
    }

Let's understand this loop.

First:

    freqMap.begin()

Returns an iterator pointing to the first element in the Hash Map.

Second:

    freqMap.end()

Returns the past-the-end iterator.

Third:

    auto it

Allows C++ to automatically determine the iterator type.

Now look at:

    it->first

This represents the key of the current map entry.

In our map:

    Key = Character

Therefore:

    it->first = character

And:

    it->second

Represents the mapped value.

In our map:

    Value = Frequency

Therefore:

    it->second = frequency

Now look at:

    maxHeap.push({it->second, it->first});

We insert:

    {frequency, character}

Notice the order carefully.

We are intentionally placing the frequency first.

WHY?

Because the Max Heap prioritizes the first value of the pair.

We want the character with the highest frequency to appear first.

Therefore, the frequency must be the first element.

EXAMPLE:

Suppose:

    freqMap:

        a -> 3
        b -> 2
        c -> 4

The loop inserts:

    {3, 'a'}
    {2, 'b'}
    {4, 'c'}

After all insertions, the Max Heap ensures that:

    maxHeap.top() = {4, 'c'}

The highest-frequency character is now available at the top.

IMPORTANT:

    unordered_map does not maintain a predictable iteration order.

    That does not matter here because the priority queue organizes
    the inserted pairs according to their priority.

We do not depend on the order in which the Hash Map provides its entries.

===============================================================================
9. PHASE 3 - EXTRACTING CHARACTERS FROM THE MAX HEAP
===============================================================================

Our code:

    while (!maxHeap.empty()) {

        int frequency = maxHeap.top().first;
        char character = maxHeap.top().second;

        while (frequency > 0) {
            ans.push_back(character);
            frequency --;
        }

        maxHeap.pop();
    }

This is the final and most important phase.

Let's break it down.

CONDITION:

    while (!maxHeap.empty())

This loop continues until every character-frequency pair has been
processed.

STEP 1:

    int frequency = maxHeap.top().first;

The top pair contains the character with the highest remaining frequency.

We extract its frequency.

STEP 2:

    char character = maxHeap.top().second;

We extract the corresponding character.

For example:

    maxHeap.top() = {4, 'c'}

Then:

    frequency = 4
    character = 'c'

STEP 3:

    while (frequency > 0) {

        ans.push_back(character);
        frequency --;
    }

This inner loop appends the current character exactly as many times as
its frequency.

For example:

    frequency = 4
    character = 'c'

The loop performs:

    First iteration:
        ans = "c"
        frequency = 3

    Second iteration:
        ans = "cc"
        frequency = 2

    Third iteration:
        ans = "ccc"
        frequency = 1

    Fourth iteration:
        ans = "cccc"
        frequency = 0

Now the character has been appended four times.

STEP 4:

    maxHeap.pop();

We remove the processed pair from the heap.

This is important because we do not want to process the same character
again.

After removing it, the next highest-frequency character becomes the
new top element.

The outer loop repeats until the heap becomes empty.

===============================================================================
10. COMPLETE DRY RUN - EXAMPLE
===============================================================================

Input:

    s = "tree"

Initially:

    freqMap = {}
    maxHeap = empty
    ans = ""

------------------------- PHASE 1 -------------------------

Count the frequency of every character.

Input:

    t r e e

After counting:

    freqMap:

        t -> 1
        r -> 1
        e -> 2

------------------------- PHASE 2 -------------------------

Insert pairs into the Max Heap.

Our insertion:

    maxHeap.push({it->second, it->first});

The pairs are:

    {1, 't'}
    {1, 'r'}
    {2, 'e'}

The highest-frequency pair is:

    {2, 'e'}

Therefore:

    maxHeap.top() = {2, 'e'}

------------------------- PHASE 3 -------------------------

First outer-loop iteration:

    frequency = 2
    character = 'e'

Inner loop:

    Append 'e':
        ans = "e"
        frequency = 1

    Append 'e':
        ans = "ee"
        frequency = 0

Now remove the processed pair:

    maxHeap.pop();

The remaining highest frequency is 1.

Second outer-loop iteration:

    frequency = 1
    character = 't'

Inner loop:

    Append 't':
        ans = "eet"
        frequency = 0

Remove the processed pair.

    maxHeap.pop();

Third outer-loop iteration:

    frequency = 1
    character = 'r'

Inner loop:

    Append 'r':
        ans = "eetr"
        frequency = 0

Remove the processed pair.

    maxHeap.pop();

Now:

    maxHeap.empty() = true

The loop terminates.

FINAL ANSWER:

    "eetr"

This is a valid answer because:

    e appears twice.
    t appears once.
    r appears once.

The characters are arranged in decreasing order of frequency.

===============================================================================
11. ANOTHER DRY RUN - UNDERSTANDING TIES
===============================================================================

Input:

    s = "cccaaa"

Frequency Map:

    c -> 3
    a -> 3

Heap receives:

    {3, 'c'}
    {3, 'a'}

Both pairs have the same frequency.

Since we use a default Max Heap of pairs, C++ compares the second
values as a tie-breaker.

The pair containing 'c' has higher priority than the pair containing 'a'
because:

    'c' > 'a'

Therefore, one possible extraction order is:

    {3, 'c'}
    {3, 'a'}

Processing:

    Append 'c' three times:

        ans = "ccc"

    Append 'a' three times:

        ans = "cccaaa"

Final output:

    "cccaaa"

This is valid.

The opposite order would also be valid.

Remember:

    The problem does not require a particular order for equal frequencies.

===============================================================================
12. WHY DO WE USE A MAX HEAP INSTEAD OF A MIN HEAP?
===============================================================================

The problem asks for characters in DECREASING order of frequency.

That means:

    Highest frequency first.
    Lowest frequency last.

A Max Heap gives us the largest pair at the top.

For example:

    {5, 'a'}
    {2, 'b'}
    {4, 'c'}

The extraction order is:

    {5, 'a'}
    {4, 'c'}
    {2, 'b'}

This is exactly what we need.

If we used a Min Heap instead, the lowest-frequency character would be
processed first.

That would produce increasing order of frequency, which is the opposite
of the requirement.

Therefore:

    Decreasing order -> Max Heap

    Increasing order -> Min Heap

This is a useful pattern to remember in DSA.

===============================================================================
13. WHY DOES OUR SOLUTION USE TWO LOOPS?
===============================================================================

There are two different jobs to perform.

FIRST JOB:

    Count the characters.

    for (int i = 0; i < n; i ++) {
        freqMap[s[i]] ++;
    }

This loop processes the original string.

SECOND JOB:

    Process the distinct characters in descending frequency order.

    while (!maxHeap.empty()) {
        ...
    }

The outer heap loop processes each distinct character once.

The inner frequency loop appends that character multiple times.

Suppose:

    s = "aaabbc"

Frequencies:

    a -> 3
    b -> 2
    c -> 1

The heap outer loop runs three times because there are three distinct
characters.

The inner loop runs:

    3 times for 'a'
    2 times for 'b'
    1 time for 'c'

Total append operations:

    3 + 2 + 1 = 6

That is exactly the original string length.

Every character is added to the answer exactly as many times as it
appeared in the input.

===============================================================================
14. CORRECTNESS REASONING
===============================================================================

Why does this algorithm always return a valid answer?

We can prove it through three observations.

OBSERVATION 1: CORRECT FREQUENCY COUNTING

The first loop visits every character in the input string exactly once.

For every character c, it increments:

    freqMap[c]

Therefore, after the first loop:

    freqMap[c] = frequency of c in the original string.

OBSERVATION 2: CORRECT PRIORITY

For every distinct character, we insert:

    {frequency, character}

into a Max Heap.

The Max Heap always provides the largest pair at the top.

Because frequency is stored in the first component of the pair, the
character with the highest frequency is extracted first.

OBSERVATION 3: CORRECT NUMBER OF APPENDS

When a pair is extracted, we store its frequency and append its character
exactly that many times.

Therefore, every character appears in the output exactly as many times
as it appeared in the original input.

Since the heap extracts pairs in non-increasing frequency order, the
characters are grouped in decreasing order of frequency.

Thus:

    - No character is lost.
    - No character is added extra times.
    - Every character is grouped by frequency.
    - Higher-frequency groups appear before lower-frequency groups.

Therefore, the algorithm produces a valid answer.

===============================================================================
15. TIME COMPLEXITY ANALYSIS
===============================================================================

Let:

    n = length of the input string

    k = number of distinct characters in the string

Notice:

    k <= n

PHASE 1: FREQUENCY COUNTING

    for (int i = 0; i < n; i ++) {
        freqMap[s[i]] ++;
    }

We visit every character once.

Average time complexity:

    O(n)

PHASE 2: BUILDING THE HEAP

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {
        maxHeap.push({it->second, it->first});
    }

There are k distinct characters.

Each push operation takes O(log k) time.

Therefore:

    O(k log k)

PHASE 3: EXTRACTING FROM THE HEAP

The heap contains k pairs.

Each pair is removed exactly once.

Each pop operation takes O(log k).

Total heap removal cost:

    O(k log k)

PHASE 4: BUILDING THE ANSWER

The inner loop appends every original character exactly once.

Total number of push_back operations:

    n

Amortized time:

    O(n)

TOTAL TIME COMPLEXITY:

    O(n) + O(k log k) + O(k log k) + O(n)

    O(n + k log k)

Therefore:

    TIME COMPLEXITY = O(n + k log k)

Since k <= n, the overall upper bound can also be expressed as:

    O(n log n)

However, O(n + k log k) is the more informative expression because
it distinguishes the total string length from the number of distinct
characters.

===============================================================================
16. SPACE COMPLEXITY ANALYSIS
===============================================================================

We use three additional structures.

1. unordered_map<char, int>

   Stores k distinct characters and their frequencies.

   Space:

       O(k)

2. priority_queue<pair<int, char>>

   Stores k character-frequency pairs.

   Space:

       O(k)

3. string ans

   Stores the final result containing n characters.

   Space:

       O(n)

TOTAL AUXILIARY SPACE:

    O(k)

If we include the returned answer string:

    O(n + k)

Since k <= n:

    O(n)

Therefore:

    Auxiliary space excluding output = O(k)

    Total space including output = O(n)

===============================================================================
17. IMPORTANT C++ CONCEPTS LEARNED
===============================================================================

CONCEPT 1: unordered_map<char, int>

    unordered_map<char, int> freqMap;

Stores each character and its frequency.

CONCEPT 2: auto iterator

    for (auto it = freqMap.begin(); it != freqMap.end(); it ++)

Allows automatic type deduction for the map iterator.

CONCEPT 3: Iterator access

    it->first

Accesses the key.

    it->second

Accesses the value.

CONCEPT 4: pair<int, char>

    pair<int, char> p = {3, 'a'};

Stores frequency and character together.

CONCEPT 5: Max Heap

    priority_queue<pair<int, char>> maxHeap;

Keeps the largest pair at the top.

CONCEPT 6: priority_queue::top()

    maxHeap.top()

Accesses the highest-priority element without removing it.

CONCEPT 7: priority_queue::pop()

    maxHeap.pop()

Removes the highest-priority element.

It does not return that element.

CONCEPT 8: priority_queue::empty()

    maxHeap.empty()

Checks whether the heap has any remaining elements.

CONCEPT 9: string::push_back()

    ans.push_back(character);

Appends a character to the end of a string.

CONCEPT 10: Nested loops

    while (!maxHeap.empty()) {

        while (frequency > 0) {
            ans.push_back(character);
            frequency --;
        }

        maxHeap.pop();
    }

The outer loop processes distinct characters.

The inner loop appends each character according to its frequency.

===============================================================================
18. COMMON MISTAKES TO AVOID
===============================================================================

MISTAKE 1: STORING THE PAIR IN THE WRONG ORDER

Incorrect:

    maxHeap.push({it->first, it->second});

This would attempt to place the character first and the frequency second,
which does not match our pair<int, char> declaration.

Correct:

    maxHeap.push({it->second, it->first});

Remember:

    first  = frequency
    second = character

MISTAKE 2: USING A MIN HEAP

A Min Heap processes the lowest frequency first.

Our problem requires decreasing frequency order.

Therefore, use a Max Heap.

MISTAKE 3: FORGETTING TO PROCESS ALL FREQUENCY OCCURRENCES

Incorrect:

    ans.push_back(character);

This would add each distinct character only once.

Correct:

    while (frequency > 0) {
        ans.push_back(character);
        frequency --;
    }

We must append each character exactly as many times as its frequency.

MISTAKE 4: POPPING BEFORE READING THE TOP

Incorrect:

    maxHeap.pop();
    int frequency = maxHeap.top().first;

This removes the element before we read it.

Correct:

    int frequency = maxHeap.top().first;
    char character = maxHeap.top().second;

    maxHeap.pop();

Read the top element first, then remove it.

MISTAKE 5: EXPECTING A FIXED ORDER FOR EQUAL FREQUENCIES

The problem allows any valid ordering when frequencies are equal.

Do not assume that characters with equal frequencies must appear
alphabetically or in their original input order.

MISTAKE 6: DEPENDING ON unordered_map ITERATION ORDER

An unordered_map does not guarantee a predictable iteration order.

Our solution is safe because the Max Heap determines the processing order
after all pairs are inserted.

===============================================================================
19. ALTERNATIVE APPROACHES
===============================================================================

APPROACH 1: SORTING

We can count the frequency of every character and then sort the distinct
characters by their frequencies.

The sorting comparator would arrange higher frequencies first.

Complexity:

    Frequency counting: O(n)

    Sorting k distinct characters: O(k log k)

    Building the answer: O(n)

Total:

    O(n + k log k)

This has the same asymptotic time complexity as our heap solution.

APPROACH 2: MAX HEAP (OUR SOLUTION)

We count frequencies, insert pairs into a Max Heap, and repeatedly extract
the character with the highest frequency.

Complexity:

    O(n + k log k)

This is the approach we implemented.

APPROACH 3: BUCKET SORT

The maximum possible frequency of a character is n.

We can create buckets where:

    bucket[f] = characters that appear f times.

For example:

    s = "aaabbc"

    a -> 3
    b -> 2
    c -> 1

Buckets:

    bucket[3] = ['a']
    bucket[2] = ['b']
    bucket[1] = ['c']

We then traverse the buckets from frequency n down to 1.

This avoids heap operations.

Time complexity:

    O(n)

Space complexity:

    O(n)

Bucket sort can be especially efficient when we want a linear-time
solution.

IMPORTANT:

Our Max Heap solution is still a strong and commonly used interview
approach because it teaches an important combination of Hash Maps and
Priority Queues.

===============================================================================
20. WHEN SHOULD WE RECOGNIZE THIS PATTERN?
===============================================================================

This problem teaches a reusable pattern:

    FREQUENCY COUNTING + PRIORITY QUEUE

Whenever a problem asks you to:

    - Find the most frequent elements.
    - Process elements according to their frequency.
    - Return the top K frequent elements.
    - Arrange characters by frequency.
    - Repeatedly select the largest or smallest frequency.

Think about:

    1. Can a Hash Map count frequencies?
    2. Can a Heap organize the frequencies?
    3. Should I use a Max Heap or a Min Heap?

Examples of related problems:

    LeetCode #347 - Top K Frequent Elements

        Hash Map + Min Heap.

        Keep only the K highest-frequency elements.

    LeetCode #451 - Sort Characters By Frequency

        Hash Map + Max Heap.

        Process all characters from highest to lowest frequency.

The key difference:

    #347:
        We need only the K most frequent elements.

    #451:
        We need every distinct character arranged by frequency.

===============================================================================
21. INTERVIEW EXPLANATION
===============================================================================

If an interviewer asks you to explain your solution, you can say:

"First, I use an unordered_map to calculate the frequency of each
character in the input string.

Then I insert each character-frequency pair into a Max Heap.

I store the frequency as the first element of the pair, so the priority
queue automatically gives me the character with the highest frequency.

Next, I repeatedly extract the top pair, append its character to the
answer as many times as its frequency, and remove that pair from the heap.

This guarantees that characters are grouped in decreasing order of
frequency.

If n is the length of the string and k is the number of distinct
characters, the time complexity is O(n + k log k), and the auxiliary
space complexity is O(k), excluding the output string."

===============================================================================
22. FINAL TAKEAWAYS
===============================================================================

1. Frequency counting is one of the most useful Hash Map patterns.

2. unordered_map<char, int> is ideal for counting character occurrences.

3. A Max Heap gives access to the largest-priority element.

4. priority_queue<pair<int, char>> stores frequency and character together.

5. C++ compares pairs lexicographically:
       First compare .first.
       If equal, compare .second.

6. Store frequency first when frequency determines priority.

7. maxHeap.top() reads the highest-priority element.

8. maxHeap.pop() removes it but does not return it.

9. Use an inner loop to append a character according to its frequency.

10. The number of distinct characters determines the heap size.

11. The heap approach takes O(n + k log k) time.

12. Always identify whether the problem requires:
        - Highest frequency first.
        - Lowest frequency first.
        - Only the top K elements.
        - All elements in frequency order.

13. This pattern is useful in many interview problems involving
    frequency, ranking, and priority-based processing.

===============================================================================
23. ORIGINAL ACCEPTED SOLUTION
===============================================================================

The following is your original solution from practice.

Its logic has been preserved.

===============================================================================
*/

#include <iostream>
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>

using namespace std;

class Solution {
public:
    string frequencySort(string s) {
        unordered_map<char, int> freqMap;
        priority_queue<pair<int, char>> maxHeap;
        string ans = "";
        int n = s.length();

        for (int i = 0; i < n; i ++) {
            freqMap[s[i]] ++;
        }

        for (auto it = freqMap.begin(); it != freqMap.end(); it ++) {
            maxHeap.push({it->second, it->first});
        }

        while (!maxHeap.empty()) {
            int frequency = maxHeap.top().first;
            char character = maxHeap.top().second;

            while (frequency > 0) {
                ans.push_back(character);
                frequency --;
            }

            maxHeap.pop();
        }

        return ans;
    }
};

/*
===============================================================================
                         END OF DOCUMENTATION
===============================================================================
*/