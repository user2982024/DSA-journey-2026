
/*
================================================================================
                         DSA LEARNING RECORD
================================================================================

PROBLEM NUMBER:       179
PROBLEM NAME:         Largest Number
DIFFICULTY:           Medium
TOPICS:
    - Arrays
    - Strings
    - Sorting
    - Custom Comparator
    - Greedy Approach
    - Lambda / Static Comparator
    - Lexicographical Comparison

LANGUAGE:             C++
PLATFORM:             LeetCode

================================================================================
1. PROBLEM STATEMENT
================================================================================

We are given an array of non-negative integers called nums.

Our task is to arrange these integers in such a way that when
we concatenate them together, they form the largest possible number.

We must return this largest number as a STRING.

IMPORTANT:

    We cannot simply sort the integers in ascending or descending
    numerical order.

    We must determine the order in which numbers should be placed
    to produce the largest concatenated result.

--------------------------------------------------------------------------------
EXAMPLE 1:

    Input:

        nums = [10, 2]

    Possible arrangements:

        10 followed by 2:

            "102"

        2 followed by 10:

            "210"

    Since:

        210 > 102

    Output:

        "210"

--------------------------------------------------------------------------------
EXAMPLE 2:

    Input:

        nums = [3, 30, 34, 5, 9]

    We need to arrange the numbers to produce the largest result.

    Correct order:

        [9, 5, 34, 3, 30]

    Concatenation:

        "9" + "5" + "34" + "3" + "30"

    Result:

        "9534330"

    Output:

        "9534330"

--------------------------------------------------------------------------------
EXAMPLE 3:

    Input:

        nums = [0, 0]

    Concatenation:

        "00"

    But the problem expects:

        "0"

    Output:

        "0"

    This is an important special case that we handle separately.

================================================================================
2. UNDERSTANDING THE MAIN CHALLENGE
================================================================================

The main challenge is deciding which number should come first.

A normal descending numerical sort may appear reasonable.

However, it does not always produce the largest concatenated number.

Consider:

    nums = [3, 30]

If we sort numerically in descending order:

    [30, 3]

Concatenation:

    "303"

But consider the opposite arrangement:

    [3, 30]

Concatenation:

    "330"

Clearly:

    330 > 303

Therefore, numerical descending order is not sufficient.

We need a different sorting rule.

The correct question is:

    Given two numbers a and b, which arrangement produces
    the larger concatenated result?

There are only two possible arrangements:

    Arrangement 1:

        a + b

    Arrangement 2:

        b + a

We compare these two strings.

If:

    a + b > b + a

Then a should come before b.

Otherwise, b should come before a.

THIS IS THE CENTRAL IDEA OF THE PROBLEM.

================================================================================
3. WHY WE CONVERT INTEGERS INTO STRINGS
================================================================================

The problem requires concatenation.

Concatenation means joining the digits of two numbers.

For example:

    12 + 34

As arithmetic addition:

    12 + 34 = 46

But we do not want arithmetic addition.

We want:

    "12" + "34" = "1234"

Therefore, we convert every integer into a string.

In C++:

    to_string(nums[i])

Example:

    nums = [3, 30, 34, 5, 9]

After conversion:

    v = ["3", "30", "34", "5", "9"]

Now we can concatenate strings and compare the resulting
combinations.

We use:

    vector<string> v;

This allows us to store the string representation of every
number.

================================================================================
4. UNDERSTANDING THE CUSTOM COMPARATOR
================================================================================

This is the most important concept in the entire problem.

Our comparator:

    static bool compare(string a, string b) {
        return a + b > b + a;
    }

Let's understand every part.

--------------------------------------------------------------------------------
PART 1: COMPARATOR FUNCTION

    static bool compare(string a, string b)

The function receives two strings:

    a
    b

It returns a Boolean value:

    true
    false

The comparator tells the sorting algorithm which of the two
elements should appear first.

IMPORTANT:

    A comparator does not return the larger number.

    It returns true or false to describe the required ordering.

--------------------------------------------------------------------------------
PART 2: CONCATENATION a + b

Suppose:

    a = "3"
    b = "30"

Then:

    a + b = "330"

This represents placing a before b.

--------------------------------------------------------------------------------
PART 3: CONCATENATION b + a

Using the same values:

    b = "30"
    a = "3"

Then:

    b + a = "303"

This represents placing b before a.

--------------------------------------------------------------------------------
PART 4: COMPARISON

Our comparator evaluates:

    return a + b > b + a;

In this example:

    "330" > "303"

This is true.

Therefore:

    a should appear before b.

The sorting algorithm uses this Boolean result to organize
the elements.

--------------------------------------------------------------------------------
GENERAL RULE:

    If a + b > b + a:

        Place a before b.

    Otherwise:

        Place b before a.

This rule ensures that the ordering is based on the largest
possible concatenation rather than ordinary numerical value.

================================================================================
5. DETAILED COMPARATOR EXAMPLES
================================================================================

EXAMPLE 1:

    a = "3"
    b = "30"

    a + b = "330"

    b + a = "303"

    "330" > "303"

    Result:

        true

    Therefore:

        3 comes before 30.

--------------------------------------------------------------------------------
EXAMPLE 2:

    a = "30"
    b = "34"

    a + b = "3034"

    b + a = "3430"

    "3034" > "3430"

    Result:

        false

    Therefore:

        34 comes before 30.

--------------------------------------------------------------------------------
EXAMPLE 3:

    a = "5"
    b = "9"

    a + b = "59"

    b + a = "95"

    "59" > "95"

    Result:

        false

    Therefore:

        9 comes before 5.

--------------------------------------------------------------------------------
EXAMPLE 4:

    a = "34"
    b = "3"

    a + b = "343"

    b + a = "334"

    "343" > "334"

    Result:

        true

    Therefore:

        34 comes before 3.

--------------------------------------------------------------------------------
EXAMPLE 5:

    a = "12"
    b = "121"

    a + b = "12121"

    b + a = "12112"

    "12121" > "12112"

    Result:

        true

    Therefore:

        12 comes before 121.

IMPORTANT OBSERVATION:

    We are not comparing the original integer values.

    We are comparing the two possible concatenations.

================================================================================
6. UNDERSTANDING LEXICOGRAPHICAL COMPARISON
================================================================================

The expressions:

    a + b > b + a

use string comparison.

In C++, strings can be compared lexicographically.

Lexicographical comparison examines characters from left
to right until it finds a difference.

For example:

    "953" > "934"

Compare the characters:

    First character:

        9 = 9

    Second character:

        5 > 3

Therefore:

    "953" > "934"

Another example:

    "303" < "330"

Compare:

    First character:

        3 = 3

    Second character:

        0 < 3

Therefore:

    "303" < "330"

This is why string comparison is useful in this problem.

We want to compare the complete concatenated arrangements,
not perform arithmetic addition.

================================================================================
7. WHY WE USE sort() WITH A CUSTOM COMPARATOR
================================================================================

The C++ STL provides:

    sort()

We can use it to sort a vector.

Basic syntax:

    sort(v.begin(), v.end());

This sorts elements using the default ordering.

But this problem requires a special ordering.

Therefore, we provide our comparator:

    sort(v.begin(), v.end(), compare);

This tells the sorting algorithm:

    Sort the elements using the rules defined in compare().

The comparator is called internally by sort() whenever
the algorithm needs to determine the relative ordering
of two elements.

IMPORTANT:

    We must not assume that sort() compares every element
    in simple adjacent order.

    We also cannot predict a guaranteed sequence of
    comparator calls.

    The sorting algorithm controls the comparison sequence.

Our responsibility is to provide a correct comparator.

================================================================================
8. WHY THE COMPARATOR IS STATIC
================================================================================

Our implementation:

    static bool compare(string a, string b) {
        return a + b > b + a;
    }

During development, an important compilation issue occurred.

Initially, the comparator was written as a non-static
member function.

The sorting call produced an error similar to:

    reference to non-static member function must be called

WHY?

A non-static member function belongs to an object of the class.

It requires an object instance to be called.

However, the standard sorting algorithm expects a callable
comparator that it can invoke directly.

A static member function does not require an object instance.

Therefore, we can pass it directly:

    sort(v.begin(), v.end(), compare);

Making the comparator static resolves this issue.

IMPORTANT:

    static means the function belongs to the class rather
    than requiring an individual object.

    It does not mean that the function's local variables
    or parameters become shared.

================================================================================
9. STEP-BY-STEP DEVELOPMENT OF THE SOLUTION
================================================================================

We divided the solution into five main steps.

--------------------------------------------------------------------------------
STEP 1: CREATE A VECTOR OF STRINGS

    vector<string> v;

WHY?

    We need to convert integers into strings so that we
    can concatenate them.

--------------------------------------------------------------------------------
STEP 2: GET THE ARRAY SIZE

    int n = nums.size();

This stores the number of integers.

--------------------------------------------------------------------------------
STEP 3: CONVERT EVERY INTEGER INTO A STRING

    for (int i = 0; i < n; i++) {
        v.push_back(to_string(nums[i]));
    }

Let's understand:

    nums[i]

Accesses the current integer.

    to_string(nums[i])

Converts that integer into a string.

    v.push_back(...)

Inserts the converted string into our vector.

Example:

    nums = [3, 30, 34, 5, 9]

After conversion:

    v = ["3", "30", "34", "5", "9"]

--------------------------------------------------------------------------------
STEP 4: SORT USING THE CUSTOM COMPARATOR

    sort(v.begin(), v.end(), compare);

The comparator:

    static bool compare(string a, string b) {
        return a + b > b + a;
    }

It determines the correct order for producing the largest
concatenated number.

After sorting:

    v = ["9", "5", "34", "3", "30"]

--------------------------------------------------------------------------------
STEP 5: HANDLE THE ALL-ZERO CASE

    if (v[0] == "0") {
        return "0";
    }

WHY IS THIS NECESSARY?

Consider:

    nums = [0, 0, 0]

After conversion:

    v = ["0", "0", "0"]

After sorting:

    v = ["0", "0", "0"]

If we concatenate everything:

    "000"

But the expected answer is:

    "0"

Since the comparator places the largest arrangement first,
if the first sorted element is "0", every element must also
be "0".

Therefore, we can safely return a single zero.

--------------------------------------------------------------------------------
STEP 6: CONCATENATE ALL SORTED STRINGS

    string ans = "";

    for (int i = 0; i < n; i++) {
        ans += v[i];
    }

This joins every sorted string into one final result.

Finally:

    return ans;

================================================================================
10. COMPLETE DRY RUN
================================================================================

Let's use the most important example:

    nums = [3, 30, 34, 5, 9]

INITIALIZATION:

    vector<string> v;

    n = 5

--------------------------------------------------------------------------------
PHASE 1: INTEGER TO STRING CONVERSION

    i = 0:

        to_string(3) = "3"

        v = ["3"]

    i = 1:

        to_string(30) = "30"

        v = ["3", "30"]

    i = 2:

        to_string(34) = "34"

        v = ["3", "30", "34"]

    i = 3:

        to_string(5) = "5"

        v = ["3", "30", "34", "5"]

    i = 4:

        to_string(9) = "9"

        v = ["3", "30", "34", "5", "9"]

BEFORE SORTING:

    ["3", "30", "34", "5", "9"]

--------------------------------------------------------------------------------
PHASE 2: CUSTOM SORTING

The comparator determines the relative ordering.

Consider these comparisons:

    "9" and "5":

        "95" > "59"

        9 should come before 5.

    "5" and "34":

        "534" > "345"

        5 should come before 34.

    "34" and "3":

        "343" > "334"

        34 should come before 3.

    "3" and "30":

        "330" > "303"

        3 should come before 30.

The complete sorted order is:

    ["9", "5", "34", "3", "30"]

IMPORTANT:

    These comparisons illustrate the comparator's decision.

    They are not a guaranteed chronological sequence of calls
    made by the C++ sorting algorithm.

--------------------------------------------------------------------------------
PHASE 3: CHECK THE ZERO CONDITION

    if (v[0] == "0")

Here:

    v[0] = "9"

Therefore:

    "9" == "0" is false.

We continue to concatenation.

--------------------------------------------------------------------------------
PHASE 4: CONCATENATION

Initially:

    ans = ""

Iteration 1:

    ans = "" + "9"

    ans = "9"

Iteration 2:

    ans = "9" + "5"

    ans = "95"

Iteration 3:

    ans = "95" + "34"

    ans = "9534"

Iteration 4:

    ans = "9534" + "3"

    ans = "95343"

Iteration 5:

    ans = "95343" + "30"

    ans = "9534330"

FINAL RESULT:

    return "9534330";

OUTPUT:

    "9534330"

================================================================================
11. UNDERSTANDING THE SORTING PROCESS MORE DEEPLY
================================================================================

One important concept we discussed during problem-solving was
how sort() uses a comparator.

Suppose we have:

    v = ["2", "3", "10"]

Our comparator is:

    return a + b > b + a;

Consider a comparison between:

    a = "2"
    b = "3"

We calculate:

    a + b = "23"

    b + a = "32"

Since:

    "23" > "32"

is false, the comparator returns false.

This means a should not be placed before b.

Now reverse the arguments:

    a = "3"
    b = "2"

We calculate:

    "32" > "23"

This is true.

Therefore, 3 should come before 2.

IMPORTANT:

    The comparator defines a relative ordering.

    It does not manually move elements.

    The sort() algorithm uses the comparator to decide
    how elements should be arranged.

We should never assume that sort() performs comparisons
in the exact sequence we imagine.

================================================================================
12. IMPORTANT SPECIAL CASE: ALL NUMBERS ARE ZERO
================================================================================

Consider:

    nums = [0, 0, 0, 0]

After conversion:

    v = ["0", "0", "0", "0"]

Comparator:

    "00" > "00"

This is false.

All values are equivalent under this comparison rule.

After sorting, the vector still contains zeros.

Now:

    v[0] == "0"

This condition is true.

Therefore:

    return "0";

Without this condition, the program would return:

    "0000"

That would not be the required normalized representation.

IMPORTANT:

    The check works because the comparator places a largest
    possible arrangement first.

    If the first element is zero, no positive number can
    exist later in the sorted vector.

================================================================================
13. ACTUAL ISSUES ENCOUNTERED DURING DEVELOPMENT
================================================================================

During the implementation, we encountered three genuine
development issues.

--------------------------------------------------------------------------------
ISSUE 1: NON-STATIC MEMBER COMPARATOR

Initial idea:

    bool compare(string a, string b) {
        return a + b > b + a;
    }

When passing it directly to sort():

    sort(v.begin(), v.end(), compare);

A compilation error occurred:

    reference to non-static member function must be called

WHY?

    A non-static member function requires an object instance.

    The sorting algorithm needs a callable comparator.

SOLUTION:

    Make the comparator static.

    static bool compare(string a, string b) {
        return a + b > b + a;
    }

Now it can be passed directly to sort().

LEARNING:

    Understand the difference between static and non-static
    member functions in C++.

--------------------------------------------------------------------------------
ISSUE 2: INCORRECT IF CONDITION SYNTAX

An incorrect condition was written:

    if (v[0]) == "0" {

This is invalid C++ syntax.

The complete condition must be inside the parentheses
following if.

CORRECT VERSION:

    if (v[0] == "0") {
        return "0";
    }

LEARNING:

    In C++, the comparison expression must be placed
    inside the if parentheses.

--------------------------------------------------------------------------------
ISSUE 3: ACCESSING AN EMPTY VECTOR USING AN INDEX

An initial attempt used:

    vector<string> v;

    for (int i = 0; i < n; i++) {
        v[i] = to_string(nums[i]);
    }

This caused a runtime error.

WHY?

    The vector was initially empty.

    Its size was zero.

    Therefore, v[0], v[1], and other indexed positions
    did not exist.

    Accessing them was invalid.

SOLUTION 1: USE push_back()

    vector<string> v;

    for (int i = 0; i < n; i++) {
        v.push_back(to_string(nums[i]));
    }

SOLUTION 2: PREALLOCATE THE VECTOR

    vector<string> v(n);

    for (int i = 0; i < n; i++) {
        v[i] = to_string(nums[i]);
    }

Both approaches are correct.

LEARNING:

    An empty vector does not automatically contain n elements.

    push_back() increases its size.

    Index assignment requires the index to already exist.

================================================================================
14. FINAL SUBMITTED IMPLEMENTATION
================================================================================

class Solution {
public:
    static bool compare(string a, string b) {
        return a + b > b + a;
    }

    string largestNumber(vector<int>& nums) {
        vector<string> v;
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            v.push_back(to_string(nums[i]));
        }

        sort(v.begin(), v.end(), compare);

        if (v[0] == "0") {
            return "0";
        }

        string ans = "";

        for (int i = 0; i < n; i++) {
            ans += v[i];
        }

        return ans;
    }
};

This is the user's submitted implementation.

It follows the correct custom sorting strategy and handles
the all-zero special case.

================================================================================
15. TIME COMPLEXITY ANALYSIS
================================================================================

Let:

    n = Number of integers in nums.

    k = Maximum number of digits in any input integer.

    D = Total number of digits across all input integers.

--------------------------------------------------------------------------------
STEP 1: CONVERT INTEGERS TO STRINGS

We convert every integer using:

    to_string(nums[i])

There are n integers.

The total number of characters stored is D.

Conversion takes time proportional to the number of digits.

Total:

    O(D)

--------------------------------------------------------------------------------
STEP 2: CUSTOM SORTING

We use:

    sort(v.begin(), v.end(), compare);

Comparison between two strings:

    a + b

and:

    b + a

creates and compares concatenated strings.

Each comparison takes O(k) time because each input string
contains at most k digits.

The sorting algorithm performs:

    O(n log n)

comparisons.

Therefore, sorting takes:

    O(n log n * k)

--------------------------------------------------------------------------------
STEP 3: FINAL CONCATENATION

We concatenate every sorted string:

    ans += v[i];

The total number of characters appended is D.

Total:

    O(D)

--------------------------------------------------------------------------------
OVERALL TIME COMPLEXITY:

    O(D) + O(n log n * k) + O(D)

    O(n log n * k + D)

A commonly used simplified expression is:

    O(n log n * k)

when k represents the maximum number of digits per number.

Under the usual bounded-integer constraints, k is small.

Therefore, this is often described as:

    O(n log n)

with string-comparison cost understood.

IMPORTANT:

    The more precise analysis includes the cost of
    concatenating and comparing strings.

================================================================================
16. SPACE COMPLEXITY ANALYSIS
================================================================================

Our implementation creates:

    vector<string> v;

It stores the string representation of every input number.

Total string storage:

    O(D)

We also create:

    string ans;

This stores the final concatenated result.

Its size is also:

    O(D)

The sorting algorithm may use additional implementation-dependent
stack or auxiliary storage.

For a typical introsort implementation, auxiliary sorting
space is O(log n).

Therefore:

    Auxiliary space, excluding the returned result:

        O(D + log n)

    Including the output string:

        O(D + log n)

The dominant storage is the collection of strings and the
final answer.

IMPORTANT:

    The original input vector is not counted as additional
    auxiliary storage.

================================================================================
17. WHY THIS IS A GREEDY APPROACH
================================================================================

The solution makes a local ordering decision for every
pair of elements.

For two strings a and b, we choose the order that gives
the larger concatenation:

    a + b > b + a

If this is true, a comes before b.

Otherwise, b comes before a.

We apply this rule through sorting to arrange all elements.

This is a greedy ordering strategy.

The comparator is consistent with the optimal global ordering.

It is not simply a heuristic based on which number looks
larger.

The concatenation comparison directly measures which
pairwise arrangement contributes to a larger final result.

================================================================================
18. COMMON MISTAKES TO AVOID
================================================================================

MISTAKE 1:

    Sorting integers in descending numerical order.

WHY WRONG?

    Numerical ordering does not always maximize concatenation.

    Example:

        [3, 30]

    Numerical descending:

        [30, 3]

    Result:

        "303"

    Correct order:

        [3, 30]

    Result:

        "330"

--------------------------------------------------------------------------------

MISTAKE 2:

    Returning a + b directly from the comparator.

WHY WRONG?

    A sorting comparator must return a Boolean value.

    It must tell sort() whether a should come before b.

    Correct:

        return a + b > b + a;

--------------------------------------------------------------------------------

MISTAKE 3:

    Comparing only a and b.

WHY WRONG?

    We need to compare the complete possible concatenations,
    not the original values.

--------------------------------------------------------------------------------

MISTAKE 4:

    Forgetting to convert integers into strings.

WHY WRONG?

    Integer addition and string concatenation are different.

--------------------------------------------------------------------------------

MISTAKE 5:

    Forgetting the all-zero case.

WHY WRONG?

    It can produce "00", "000", or other unnecessary leading zeros.

--------------------------------------------------------------------------------

MISTAKE 6:

    Assigning values to indices of an empty vector.

WHY WRONG?

    Those indices do not exist until the vector is resized
    or elements are inserted.

--------------------------------------------------------------------------------

MISTAKE 7:

    Assuming sort() compares elements in a fixed sequence.

WHY WRONG?

    The sorting algorithm determines the sequence of
    comparisons internally.

    We only define the ordering rule.

================================================================================
19. INTERVIEW EXPLANATION
================================================================================

If an interviewer asks you to explain your approach,
you can say:

"I will solve this problem using custom sorting.

First, I will convert all integers into strings because
the problem requires concatenation rather than arithmetic
addition.

Then I will define a custom comparator.

For any two strings a and b, I will compare:

    a + b

with:

    b + a

If a + b is lexicographically greater, a should come
before b. Otherwise, b should come before a.

I will use this comparator with the C++ sort() function
to arrange the strings in the optimal order.

After sorting, I will check whether the first element
is zero. If it is, all numbers must be zero, so I return
a single '0'.

Otherwise, I concatenate all sorted strings and return
the result.

The sorting complexity is O(n log n * k), where k is
the maximum number of digits in a number, accounting
for string comparison costs.

The additional string storage is O(D), where D is the
total number of digits."

================================================================================
20. IMPORTANT INTERVIEW TAKEAWAYS
================================================================================

1. Never assume numerical descending order is sufficient
   when the problem asks for the largest concatenation.

2. Convert numbers into strings when concatenation is required.

3. Custom comparators allow us to define our own sorting rules.

4. Always understand what true and false mean inside a comparator.

5. A comparator returns a Boolean ordering decision.

6. C++ sort() controls the sequence of comparator calls.

7. Use static member functions when passing a suitable
   class-level comparator directly to sort().

8. Use push_back() when inserting elements into an empty vector.

9. Always consider special cases such as all zeros.

10. Distinguish arithmetic addition from string concatenation.

================================================================================
21. KEY LEARNINGS FROM THIS PROBLEM
================================================================================

NEW CONCEPTS PRACTISED:

    - Converting integers into strings.
    - String concatenation.
    - Lexicographical comparison.
    - Custom sorting.
    - Comparator functions.
    - Static member functions.
    - C++ STL sort().
    - Greedy ordering.
    - Handling special cases.
    - String-related complexity analysis.

MOST IMPORTANT FORMULA:

    compare(a, b):

        return a + b > b + a;

This single comparison rule is the heart of the solution.

MOST IMPORTANT CONCEPTUAL LESSON:

    When arranging elements to maximize a concatenated result,
    compare the two possible arrangements of each pair.

    Do not simply compare their original numerical values.

================================================================================
22. FINAL PERFORMANCE SUMMARY
================================================================================

PROBLEM:

    Arrange integers to create the largest possible number.

APPROACH:

    Convert to strings + Custom Sorting + Concatenation.

CUSTOM COMPARATOR:

    return a + b > b + a;

SPECIAL CASE:

    If v[0] == "0", return "0".

TIME COMPLEXITY:

    O(n log n * k + D)

    Where:
        n = Number of integers.
        k = Maximum number of digits in an integer.
        D = Total number of digits.

AUXILIARY SPACE:

    O(D + log n), including the final output string.
    O(D + log n) is also a practical bound for the
    additional string storage and typical sorting stack.

FINAL VERDICT:

    The submitted solution uses the correct custom comparator,
    correctly arranges the numbers, and handles the all-zero case.

    It is an efficient and appropriate solution for this problem.

================================================================================
                         END OF LEARNING RECORD
================================================================================
*/
