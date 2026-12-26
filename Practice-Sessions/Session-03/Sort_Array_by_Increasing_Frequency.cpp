
/*
================================================================================
                         DSA LEARNING RECORD
================================================================================

PROBLEM NUMBER:       1636
PROBLEM NAME:         Sort Array by Increasing Frequency
DIFFICULTY:           Easy
TOPICS:
    - Arrays
    - Hash Maps
    - Frequency Counting
    - Sorting
    - Custom Comparator
    - Lambda Expressions
    - Greedy Ordering

LANGUAGE:             C++
PLATFORM:             LeetCode

================================================================================
1. PROBLEM STATEMENT
================================================================================

We are given an integer array nums.

We need to sort the array according to the following two rules:

RULE 1:

    Sort the elements by increasing frequency.

    Elements that appear fewer times must come first.

RULE 2:

    If two different elements have the same frequency,
    the larger element must come first.

We must return the sorted array.

IMPORTANT:

    The problem does not ask us to sort elements only by
    their numerical values.

    It requires us to consider two things:

        1. Frequency of each element.
        2. Numerical value when frequencies are equal.

--------------------------------------------------------------------------------
EXAMPLE 1:

    Input:

        nums = [1, 1, 2, 2, 2, 3]

    Frequencies:

        1 appears 2 times.
        2 appears 3 times.
        3 appears 1 time.

    According to increasing frequency:

        3 comes first because its frequency is 1.

        1 and 2 have equal frequencies? No.

        1 has frequency 2.
        2 has frequency 3.

    Therefore, the correct order is:

        [3, 1, 1, 2, 2, 2]

    Output:

        [3, 1, 1, 2, 2, 2]

--------------------------------------------------------------------------------
EXAMPLE 2:

    Input:

        nums = [2, 3, 1, 3, 2]

    Frequencies:

        1 appears 1 time.
        2 appears 2 times.
        3 appears 2 times.

    First, 1 comes first because its frequency is lowest.

    Now 2 and 3 have the same frequency.

    According to RULE 2:

        The larger number must come first.

        3 comes before 2.

    Correct output:

        [1, 3, 3, 2, 2]

--------------------------------------------------------------------------------
EXAMPLE 3:

    Input:

        nums = [-1, 1, -6, 4, 5, -6, 1, 4, 1]

    Frequencies:

        -1 appears 1 time.
         5 appears 1 time.
        -6 appears 2 times.
         4 appears 2 times.
         1 appears 3 times.

    First group:

        Frequency = 1

        Elements = -1, 5

        Larger element comes first:

        [5, -1]

    Second group:

        Frequency = 2

        Elements = -6, 4

        Larger element comes first:

        [4, -6]

    Third group:

        Frequency = 3

        Element = 1

        [1, 1, 1]

    Final output:

        [5, -1, 4, 4, -6, -6, 1, 1, 1]

================================================================================
2. UNDERSTANDING THE MAIN CHALLENGE
================================================================================

The main challenge is that we have two sorting conditions.

We cannot simply sort the array in ascending order.

We cannot simply sort it in descending order.

We must first understand how frequently every number appears.

Then we must arrange the elements based on their frequencies.

Consider:

    nums = [4, 4, 6, 6, 2, 2, 2, 6]

Frequency table:

    Number       Frequency

       4             2
       6             3
       2             3

Now apply RULE 1:

    Smaller frequency comes first.

    4 has frequency 2.

    6 has frequency 3.

    2 has frequency 3.

Therefore:

    4 must appear before 6 and 2.

Now apply RULE 2:

    6 and 2 both have frequency 3.

    The larger number must come first.

    6 > 2

Therefore:

    6 comes before 2.

Final sorted array:

    [4, 4, 6, 6, 6, 2, 2, 2]

CENTRAL IDEA:

    First compare frequencies.

    If frequencies are equal, compare the actual numbers
    in descending order.

================================================================================
3. IDENTIFYING THE FIRST PATTERN: FREQUENCY COUNTING
================================================================================

Before sorting, we need to know how many times each number
appears in the array.

This is called FREQUENCY COUNTING.

We use:

    unordered_map<int, int> freqMap;

Let's understand this declaration.

    unordered_map

    A C++ STL container that stores key-value pairs.

In our problem:

    Key   = Number from nums.

    Value = Frequency of that number.

Example:

    nums = [1, 1, 2, 2, 2, 3]

After counting:

    freqMap[1] = 2

    freqMap[2] = 3

    freqMap[3] = 1

The map conceptually stores:

    Key       Value

     1          2
     2          3
     3          1

IMPORTANT:

    unordered_map does not maintain elements in sorted order.

    That is not a problem because we only use it to retrieve
    frequencies.

    We sort the original nums vector separately.

================================================================================
4. UNDERSTANDING freqMap[nums[i]]++
================================================================================

Our code:

    for (int i = 0; i < n; i++) {
        freqMap[nums[i]]++;
    }

Let's understand this expression.

    nums[i]

Accesses the current number in the input array.

    freqMap[nums[i]]

Accesses the frequency associated with that number.

If the key does not already exist, operator[] creates
a new entry with its value initialized to zero.

    ++

Increments that frequency by one.

--------------------------------------------------------------------------------
EXAMPLE:

    nums = [2, 3, 2, 1, 3, 2]

Initially:

    freqMap = {}

ITERATION 1:

    nums[0] = 2

    freqMap[2] = 0 + 1

    Map:

        2 -> 1

ITERATION 2:

    nums[1] = 3

    freqMap[3] = 0 + 1

    Map:

        2 -> 1
        3 -> 1

ITERATION 3:

    nums[2] = 2

    freqMap[2] = 1 + 1

    Map:

        2 -> 2
        3 -> 1

ITERATION 4:

    nums[3] = 1

    freqMap[1] = 0 + 1

    Map:

        2 -> 2
        3 -> 1
        1 -> 1

ITERATION 5:

    nums[4] = 3

    freqMap[3] = 1 + 1

    Map:

        2 -> 2
        3 -> 2
        1 -> 1

ITERATION 6:

    nums[5] = 2

    freqMap[2] = 2 + 1

    Map:

        2 -> 3
        3 -> 2
        1 -> 1

FINAL FREQUENCY TABLE:

    1 -> 1
    2 -> 3
    3 -> 2

The frequency-counting phase is now complete.

================================================================================
5. IDENTIFYING THE SECOND PATTERN: CUSTOM SORTING
================================================================================

After calculating frequencies, we must sort the original array.

Our sorting statement:

    sort(nums.begin(), nums.end(), [&](int a, int b) {
        if (freqMap[a] != freqMap[b]) {
            return freqMap[a] < freqMap[b];
        }

        return a > b;
    });

This is the most important part of our implementation.

We use a custom comparator because ordinary sorting does
not understand our two problem-specific rules.

Let's break it down.

--------------------------------------------------------------------------------
PART 1: sort()

    sort(nums.begin(), nums.end(), comparator);

This sorts the elements of nums.

    nums.begin()

Points to the beginning of the vector.

    nums.end()

Points just after the last element.

The third argument is our custom comparator.

--------------------------------------------------------------------------------
PART 2: LAMBDA EXPRESSION

    [&](int a, int b) {
        ...
    }

This is a C++ lambda expression.

A lambda is an anonymous function.

It allows us to define a small function directly where
we need it.

Here, the sorting algorithm supplies two elements:

    a
    b

Our lambda determines which one should appear first.

--------------------------------------------------------------------------------
PART 3: REFERENCE CAPTURE [&]

The first part:

    [&]

is called the capture list.

It tells the lambda that it can access variables from
the surrounding scope by reference.

In our case, the lambda needs to access:

    freqMap

But freqMap is a local variable inside frequencySort().

The lambda is defined inside that same function.

Using:

    [&]

allows the lambda to access freqMap without passing it
as an explicit parameter.

IMPORTANT:

    a and b are parameters supplied by the sorting algorithm.

    freqMap is captured from the surrounding scope.

    The capture list does not capture a and b.

--------------------------------------------------------------------------------
OTHER CAPTURE EXAMPLES:

    []:

        Captures nothing.

    [&]:

        Captures used surrounding local variables by reference.

    [=]:

        Captures used surrounding local variables by value.

    [&freqMap]:

        Captures only freqMap by reference.

For this problem, we could also write:

    [&freqMap](int a, int b) {
        ...
    }

This explicitly captures only the required variable.

================================================================================
6. UNDERSTANDING THE COMPARATOR LOGIC
================================================================================

Our comparator:

    if (freqMap[a] != freqMap[b]) {
        return freqMap[a] < freqMap[b];
    }

    return a > b;

It implements both problem rules.

Let's understand them separately.

--------------------------------------------------------------------------------
RULE 1: INCREASING FREQUENCY

    if (freqMap[a] != freqMap[b]) {
        return freqMap[a] < freqMap[b];
    }

This condition checks whether the two elements have
different frequencies.

Suppose:

    a = 4
    b = 6

    freqMap[4] = 2
    freqMap[6] = 3

The condition:

    freqMap[a] != freqMap[b]

becomes:

    2 != 3

This is true.

Now evaluate:

    return freqMap[a] < freqMap[b];

Which becomes:

    return 2 < 3;

This is true.

Therefore:

    4 should appear before 6.

WHY?

    Because 4 occurs fewer times than 6.

This implements increasing frequency.

--------------------------------------------------------------------------------
RULE 2: DESCENDING NUMERICAL VALUE WHEN FREQUENCIES MATCH

If the frequencies are equal, the first condition is false.

We execute:

    return a > b;

Suppose:

    a = 6
    b = 2

    freqMap[6] = 3
    freqMap[2] = 3

The frequencies are equal.

Therefore, we reach:

    return a > b;

Which becomes:

    return 6 > 2;

This is true.

Therefore:

    6 should appear before 2.

WHY?

    Because the problem requires larger numbers first
    when frequencies are equal.

--------------------------------------------------------------------------------
COMPLETE COMPARATOR RULE:

    If frequency[a] < frequency[b]:

        a comes first.

    If frequency[a] > frequency[b]:

        b comes first.

    If frequency[a] == frequency[b]:

        Larger numerical value comes first.

Our code expresses exactly these rules.

================================================================================
7. UNDERSTANDING WHAT TRUE AND FALSE MEAN
================================================================================

This is a very important C++ sorting concept.

Our comparator receives:

    a
    b

It returns a Boolean value.

TRUE means:

    a should appear before b.

FALSE means:

    a should not be placed before b.

IMPORTANT:

    The comparator does not return a number.

    It does not manually swap the two elements.

    It does not directly decide the entire array.

    It provides a relative ordering decision to sort().

--------------------------------------------------------------------------------
EXAMPLE 1:

    a = 3
    b = 1

    freqMap[3] = 1
    freqMap[1] = 2

    Compare frequencies:

        1 != 2

    Compare:

        1 < 2

    Result:

        true

    Therefore:

        3 comes before 1.

--------------------------------------------------------------------------------
EXAMPLE 2:

    a = 6
    b = 2

    freqMap[6] = 3
    freqMap[2] = 3

    Frequencies are equal.

    Compare:

        6 > 2

    Result:

        true

    Therefore:

        6 comes before 2.

--------------------------------------------------------------------------------
EXAMPLE 3:

    a = 2
    b = 6

    freqMap[2] = 3
    freqMap[6] = 3

    Frequencies are equal.

    Compare:

        2 > 6

    Result:

        false

    Therefore:

        2 should not come before 6.

This is consistent with the previous comparison.

IMPORTANT:

    sort() controls when and how often the comparator is called.

    We must not assume that it compares all elements in a
    simple left-to-right or adjacent sequence.

================================================================================
8. COMPLETE STEP-BY-STEP DEVELOPMENT
================================================================================

Our solution consists of three main phases.

--------------------------------------------------------------------------------
PHASE 1: INITIALIZATION

    unordered_map<int, int> freqMap;

Creates an empty frequency map.

    int n = nums.size();

Stores the number of elements.

--------------------------------------------------------------------------------
PHASE 2: COUNT FREQUENCIES

    for (int i = 0; i < n; i++) {
        freqMap[nums[i]]++;
    }

Traverses the array and counts the occurrences of every
distinct number.

--------------------------------------------------------------------------------
PHASE 3: CUSTOM SORTING

    sort(nums.begin(), nums.end(), [&](int a, int b) {

        if (freqMap[a] != freqMap[b]) {
            return freqMap[a] < freqMap[b];
        }

        return a > b;

    });

The first condition sorts by increasing frequency.

The second condition sorts by decreasing numerical value
when frequencies are equal.

--------------------------------------------------------------------------------
PHASE 4: RETURN RESULT

    return nums;

The original vector has been sorted directly.

We return it.

IMPORTANT:

    We do not create another result vector.

    We sort nums itself.

================================================================================
9. COMPLETE DRY RUN
================================================================================

Let's use:

    nums = [2, 3, 1, 3, 2]

INITIAL STATE:

    n = 5

    freqMap = {}

--------------------------------------------------------------------------------
PHASE 1: FREQUENCY COUNTING

ITERATION 1:

    i = 0

    nums[0] = 2

    freqMap[2]++;

    Frequency of 2 becomes 1.

    Map:

        2 -> 1

ITERATION 2:

    i = 1

    nums[1] = 3

    freqMap[3]++;

    Frequency of 3 becomes 1.

    Map:

        2 -> 1
        3 -> 1

ITERATION 3:

    i = 2

    nums[2] = 1

    freqMap[1]++;

    Frequency of 1 becomes 1.

    Map:

        2 -> 1
        3 -> 1
        1 -> 1

ITERATION 4:

    i = 3

    nums[3] = 3

    freqMap[3]++;

    Frequency of 3 becomes 2.

    Map:

        2 -> 1
        3 -> 2
        1 -> 1

ITERATION 5:

    i = 4

    nums[4] = 2

    freqMap[2]++;

    Frequency of 2 becomes 2.

    Map:

        2 -> 2
        3 -> 2
        1 -> 1

FINAL FREQUENCY TABLE:

    Number       Frequency

       1             1
       2             2
       3             2

--------------------------------------------------------------------------------
PHASE 2: CUSTOM SORTING

Original array:

    [2, 3, 1, 3, 2]

We need to establish the required ordering.

The number 1 has frequency 1.

Numbers 2 and 3 have frequency 2.

Therefore:

    1 must come before both 2 and 3.

Now compare 2 and 3:

    freqMap[2] = 2
    freqMap[3] = 2

Their frequencies are equal.

Apply the second rule:

    3 > 2

Therefore:

    3 must come before 2.

Required sorted arrangement:

    [1, 3, 3, 2, 2]

--------------------------------------------------------------------------------
PHASE 3: RETURN RESULT

    return nums;

Final output:

    [1, 3, 3, 2, 2]

================================================================================
10. ANOTHER DETAILED DRY RUN
================================================================================

Consider:

    nums = [4, 6, 4, 6, 2, 2, 2, 6]

FREQUENCY COUNTING:

    4 appears 2 times.

    6 appears 3 times.

    2 appears 3 times.

Frequency map:

    4 -> 2
    6 -> 3
    2 -> 3

Now divide the elements into frequency groups.

GROUP 1:

    Frequency = 2

    Element = 4

    Result:

        [4, 4]

GROUP 2:

    Frequency = 3

    Elements = 6 and 2

    Both have equal frequencies.

    Apply descending numerical order:

        6 > 2

    Result:

        [6, 6, 6, 2, 2, 2]

COMBINE GROUPS:

    [4, 4] + [6, 6, 6] + [2, 2, 2]

FINAL RESULT:

    [4, 4, 6, 6, 6, 2, 2, 2]

This example demonstrates both comparator conditions.

================================================================================
11. UNDERSTANDING THE LAMBDA COMPARATOR STEP BY STEP
================================================================================

Let's isolate our comparator:

    [&](int a, int b) {

        if (freqMap[a] != freqMap[b]) {
            return freqMap[a] < freqMap[b];
        }

        return a > b;

    }

Think of it as a decision-making function.

INPUT:

    Two elements:

        a
        b

DECISION 1:

    Do they have different frequencies?

    YES:

        The element with the smaller frequency comes first.

    NO:

        Move to DECISION 2.

DECISION 2:

    Their frequencies are equal.

    Which element is numerically larger?

    The larger element comes first.

This is a priority-based comparator.

First priority:

    Frequency.

Second priority:

    Numerical value.

IMPORTANT:

    The first condition has priority over the second condition.

    Numerical value is considered only when frequencies match.

================================================================================
12. WHY WE SORT THE ORIGINAL ARRAY
================================================================================

We created:

    unordered_map<int, int> freqMap;

This map stores the frequency of each distinct number.

However, we do not sort the map.

Why?

    The map is only used for frequency lookup.

    The actual output must contain every original element,
    including repeated occurrences.

Therefore, we sort:

    nums.begin(), nums.end()

This keeps all original elements and rearranges them.

Example:

    nums = [1, 1, 2, 2, 2, 3]

The map contains only three distinct keys:

    1 -> 2
    2 -> 3
    3 -> 1

But the output must contain all six original elements.

Sorting nums directly accomplishes this.

================================================================================
13. ACTUAL ISSUES ENCOUNTERED DURING DEVELOPMENT
================================================================================

During the learning process, we discussed several important
conceptual and implementation issues.

--------------------------------------------------------------------------------
ISSUE 1: USING THE WRONG COMPARATOR CONDITION

An incorrect first condition was initially considered:

    return a < b;

WHY WAS THIS WRONG?

    The problem's primary rule is increasing frequency.

    Comparing a and b numerically does not tell us which
    number occurs fewer times.

CORRECT VERSION:

    return freqMap[a] < freqMap[b];

LEARNING:

    Always compare the property specified by the problem.

    Here, frequency has higher priority than numerical value.

--------------------------------------------------------------------------------
ISSUE 2: UNDERSTANDING THE SECOND CONDITION

We needed to understand why:

    return a > b;

is used.

The problem says:

    If frequencies are equal, sort numbers in decreasing order.

Therefore:

    Larger number must appear first.

The expression:

    a > b

returns true when a is larger than b.

This implements the required descending order.

--------------------------------------------------------------------------------
ISSUE 3: UNDERSTANDING THE BOOLEAN RETURN VALUE

There was confusion about whether the comparator returns
an element or determines the ordering.

Important clarification:

    return true:

        a should appear before b.

    return false:

        a should not appear before b.

The comparator does not directly return the sorted array
or swap elements.

The sort() algorithm uses its result to organize the vector.

--------------------------------------------------------------------------------
ISSUE 4: UNDERSTANDING SORT'S COMPARISON SEQUENCE

We discussed whether sort() compares elements one after
another in a predictable sequence.

IMPORTANT CLARIFICATION:

    The sorting algorithm decides which pairs to compare
    and in which sequence.

    We cannot assume that every comparison is between
    adjacent elements.

    We should focus on whether the comparator correctly
    defines the desired ordering for any two elements.

--------------------------------------------------------------------------------
ISSUE 5: UNDERSTANDING THE LAMBDA CAPTURE [&]

The lambda needs access to:

    freqMap

But freqMap is a local variable.

The capture list:

    [&]

allows the lambda to access surrounding local variables
by reference.

This makes it possible to use:

    freqMap[a]

and:

    freqMap[b]

inside the comparator.

LEARNING:

    Lambda capture is useful when a comparator needs
    additional information that is not passed through
    its two comparison parameters.

================================================================================
14. FINAL SUBMITTED IMPLEMENTATION
================================================================================

class Solution {
public:
    vector<int> frequencySort(vector<int>& nums) {
        unordered_map<int, int> freqMap;
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            freqMap[nums[i]]++;
        }

        sort(nums.begin(), nums.end(), [&](int a, int b) {
            if (freqMap[a] != freqMap[b]) {
                return freqMap[a] < freqMap[b];
            }

            return a > b;
        });

        return nums;
    }
};

This implementation follows the problem requirements.

It first counts all frequencies and then sorts the original
array using the custom lambda comparator.

================================================================================
15. TIME COMPLEXITY ANALYSIS
================================================================================

Let:

    n = Total number of elements in nums.

    k = Number of distinct elements in nums.

--------------------------------------------------------------------------------
STEP 1: FREQUENCY COUNTING

    for (int i = 0; i < n; i++) {
        freqMap[nums[i]]++;
    }

We visit every array element exactly once.

An unordered_map lookup or insertion takes average O(1) time.

Therefore:

    Average time complexity = O(n)

Worst-case hash-map operations can be more expensive due
to collisions, but average O(1) is the usual assumption.

--------------------------------------------------------------------------------
STEP 2: SORTING

    sort(nums.begin(), nums.end(), comparator);

The sorting algorithm performs:

    O(n log n)

comparisons.

Inside the comparator, we perform frequency lookups:

    freqMap[a]
    freqMap[b]

These take average O(1) time.

The numerical comparison:

    a > b

also takes O(1).

Therefore:

    Average sorting time = O(n log n)

--------------------------------------------------------------------------------
TOTAL TIME COMPLEXITY:

    Frequency counting:

        O(n)

    Sorting:

        O(n log n)

    Total:

        O(n) + O(n log n)

        = O(n log n)

AVERAGE TIME COMPLEXITY:

    O(n log n)

================================================================================
16. SPACE COMPLEXITY ANALYSIS
================================================================================

Our solution creates:

    unordered_map<int, int> freqMap;

The map stores one entry for every distinct number.

If there are k distinct values:

    Map space = O(k)

The sorting algorithm may use additional implementation-dependent
auxiliary memory.

For a typical introsort implementation:

    Sorting stack = O(log n)

We sort the original vector directly, so we do not create
another result vector.

Therefore:

    AUXILIARY SPACE COMPLEXITY:

        O(k + log n)

Since k cannot exceed n:

    Worst-case auxiliary space = O(n)

IMPORTANT:

    The original nums vector is not counted as additional
    auxiliary storage.

================================================================================
17. WHY THIS APPROACH IS EFFICIENT
================================================================================

There are two possible phases:

    1. Count frequencies.
    2. Sort elements using those frequencies.

We do not repeatedly scan the entire array to calculate
the frequency of every element.

Instead, we calculate all frequencies once using a hash map.

After that, frequency lookups are average O(1).

This makes the custom comparator efficient.

We also sort the original vector directly rather than
creating an unnecessary second vector.

The overall average time complexity is:

    O(n log n)

This is an efficient approach for the problem.

================================================================================
18. AN ALTERNATIVE WAY TO WRITE THE COMPARATOR
================================================================================

Our original implementation uses a lambda:

    sort(nums.begin(), nums.end(), [&](int a, int b) {

        if (freqMap[a] != freqMap[b]) {
            return freqMap[a] < freqMap[b];
        }

        return a > b;

    });

We could also define the lambda in a separate variable:

    auto compare = [&](int a, int b) {

        if (freqMap[a] != freqMap[b]) {
            return freqMap[a] < freqMap[b];
        }

        return a > b;
    };

    sort(nums.begin(), nums.end(), compare);

Both approaches are valid.

The first keeps the comparator directly inside sort().

The second gives the comparator a separate name.

The original implementation is concise and perfectly suitable.

================================================================================
19. COMMON MISTAKES TO AVOID
================================================================================

MISTAKE 1:

    Sorting only by numerical value.

WHY WRONG?

    The primary rule is increasing frequency.

--------------------------------------------------------------------------------

MISTAKE 2:

    Sorting frequencies in descending order.

WHY WRONG?

    The problem explicitly requires increasing frequency.

--------------------------------------------------------------------------------

MISTAKE 3:

    Using a < b when frequencies are equal.

WHY WRONG?

    The problem requires larger values first.

    Correct:

        a > b

--------------------------------------------------------------------------------

MISTAKE 4:

    Forgetting the frequency map.

WHY WRONG?

    We need frequency information to implement the first
    sorting condition efficiently.

--------------------------------------------------------------------------------

MISTAKE 5:

    Trying to sort the unordered_map itself.

WHY WRONG?

    The required output is the original array with all
    occurrences preserved.

--------------------------------------------------------------------------------

MISTAKE 6:

    Returning a or b from the comparator.

WHY WRONG?

    A comparator must return a Boolean ordering decision.

--------------------------------------------------------------------------------

MISTAKE 7:

    Forgetting the lambda capture.

WHY WRONG?

    The comparator needs access to the local freqMap variable.

    Correct:

        [&](int a, int b)

--------------------------------------------------------------------------------

MISTAKE 8:

    Assuming sort() compares elements in a fixed order.

WHY WRONG?

    The sorting implementation determines its own
    comparison sequence.

================================================================================
20. INTERVIEW EXPLANATION
================================================================================

If an interviewer asks you to explain your solution,
you can say:

"I will solve this problem using a hash map and custom sorting.

First, I will create an unordered_map where each number
is the key and its frequency is the value.

I will traverse the array once and increment the frequency
of every element.

After calculating the frequencies, I will sort the original
array using a custom lambda comparator.

The comparator follows two rules.

First, if two elements have different frequencies, the
element with the smaller frequency must come first.

Second, if their frequencies are equal, the larger numerical
value must come first.

I can implement these rules by comparing:

    freqMap[a] < freqMap[b]

when frequencies differ, and:

    a > b

when frequencies are equal.

Finally, I return the sorted original array.

The average time complexity is O(n log n).

The auxiliary space complexity is O(k + log n), where
k is the number of distinct elements."

================================================================================
21. IMPORTANT INTERVIEW TAKEAWAYS
================================================================================

1. Use unordered_map when you need to count the frequency
   of elements efficiently.

2. Understand key-value pairs.

3. Use freqMap[value]++ to increment a frequency.

4. Custom comparators are useful when sorting depends on
   multiple conditions.

5. The first comparator condition represents the primary
   sorting priority.

6. The second comparator condition acts as a tie-breaker.

7. Understand the meaning of true and false in a comparator.

8. Understand lambda expressions and capture lists.

9. Use the original vector when you only need to rearrange
   existing elements.

10. Always calculate the time complexity of both frequency
    counting and sorting.

================================================================================
22. CONNECTION WITH OTHER DSA CONCEPTS
================================================================================

This problem combines two useful patterns.

PATTERN 1: FREQUENCY COUNTING

    unordered_map<int, int> freqMap;

    for (int x : nums) {
        freqMap[x]++;
    }

This pattern is useful in:

    - Finding duplicate elements.
    - Finding the most frequent element.
    - Counting occurrences.
    - Grouping elements.
    - Frequency-based sorting.

PATTERN 2: CUSTOM SORTING

    sort(nums.begin(), nums.end(), comparator);

This pattern is useful whenever a problem defines
a special ordering rule.

Examples include:

    - Sorting by frequency.
    - Sorting by multiple properties.
    - Sorting intervals.
    - Sorting strings using custom rules.
    - Greedy scheduling problems.

MOST IMPORTANT LESSON:

    A hash map can provide the information required by
    a custom comparator.

    We can combine data structures and sorting to solve
    problems that cannot be handled by ordinary sorting.

================================================================================
23. FINAL SUMMARY
================================================================================

PROBLEM:

    Sort elements by increasing frequency.

    If frequencies match, sort by decreasing numerical value.

APPROACH:

    Frequency Counting + Custom Sorting.

DATA STRUCTURE:

    unordered_map<int, int>

FREQUENCY COUNTING:

    freqMap[nums[i]]++;

CUSTOM COMPARATOR:

    if (freqMap[a] != freqMap[b]) {
        return freqMap[a] < freqMap[b];
    }

    return a > b;

SORTING:

    sort(nums.begin(), nums.end(), comparator);

TIME COMPLEXITY:

    Average O(n log n)

AUXILIARY SPACE:

    O(k + log n)

    Where k is the number of distinct elements.

FINAL VERDICT:

    The submitted solution correctly implements both
    sorting conditions.

    It uses an efficient frequency map and a custom lambda
    comparator.

    It is an appropriate and efficient solution for
    LeetCode 1636.

================================================================================
                         END OF LEARNING RECORD
================================================================================
*/
