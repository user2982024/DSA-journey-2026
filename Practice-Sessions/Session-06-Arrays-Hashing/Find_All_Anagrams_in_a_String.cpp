
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

/*
====================================================================
             LEETCODE 438 — FIND ALL ANAGRAMS IN A STRING
====================================================================

PROBLEM LINK:
https://leetcode.com/problems/find-all-anagrams-in-a-string/

TOPIC:
- Sliding Window
- Fixed-Size Sliding Window
- Frequency Counting
- Hashing / Character Frequency
- String Processing

DIFFICULTY:
Medium

--------------------------------------------------------------------
1. PROBLEM UNDERSTANDING
--------------------------------------------------------------------

We are given two strings:

    string s
    string p

We need to find ALL starting indices in s where a substring
of s is an anagram of p.

An anagram is a rearrangement of the same characters.

For two strings to be anagrams:
- They must have the same length.
- They must contain exactly the same characters.
- Each character must appear the same number of times.

IMPORTANT:

The order of characters does NOT matter.

For example:

    p = "abc"

All of these are anagrams of "abc":

    "abc"
    "acb"
    "bac"
    "bca"
    "cab"
    "cba"

But:

    "abb" is NOT an anagram of "abc"

Because:
- "abb" contains two occurrences of 'b'.
- "abc" contains only one occurrence of 'b'.
- The character frequencies are different.

Our task is to find every substring of s whose frequency
distribution is exactly equal to the frequency distribution of p.

--------------------------------------------------------------------
2. UNDERSTANDING THE EXAMPLE
--------------------------------------------------------------------

Example 1:

    s = "cbaebabacd"
    p = "abc"

Expected output:

    [0, 6]

Let's understand why.

The length of p is 3.

Therefore, we only consider substrings of s having length 3.

Our windows are:

    Index:       0 1 2 3 4 5 6 7 8 9
    String:      c b a e b a b a c d

Possible windows:

    Index 0: "cba"
    Index 1: "bae"
    Index 2: "aeb"
    Index 3: "eba"
    Index 4: "bab"
    Index 5: "aba"
    Index 6: "bac"
    Index 7: "acd"

Now compare their character frequencies with p = "abc".

    "cba" -> Anagram
    "bae" -> Not anagram
    "aeb" -> Not anagram
    "eba" -> Not anagram
    "bab" -> Not anagram
    "aba" -> Not anagram
    "bac" -> Anagram
    "acd" -> Not anagram

Therefore:

    Answer = [0, 6]

Notice that we return the STARTING INDEX of each matching window,
not the substring itself.

--------------------------------------------------------------------
3. THE FIRST IMPORTANT OBSERVATION
--------------------------------------------------------------------

Let:

    m = s.length()
    n = p.length()

Every anagram of p must have exactly n characters.

Why?

Because an anagram is simply a rearrangement of the original
characters. Rearranging characters never changes the length.

Therefore:

    WINDOW SIZE = p.length() = n

This is the most important observation in this problem.

We do NOT need to consider windows of different sizes.

We only need to slide a window of fixed size n across s.

This immediately tells us that we should use:

    FIXED-SIZE SLIDING WINDOW

Another important observation:

If:

    p.length() > s.length()

Then no substring of s can possibly contain all the characters
of p.

Therefore, immediately return an empty vector.

    if (n > m) {
        return {};
    }

This is an early termination optimization.

--------------------------------------------------------------------
4. WHY FREQUENCY COUNTING?
--------------------------------------------------------------------

We need to determine whether two strings are anagrams.

A straightforward approach would be:

1. Generate every substring of length n.
2. Sort that substring.
3. Sort p.
4. Compare both sorted strings.

But this would repeatedly perform sorting.

Sorting a string of length n takes O(n log n) time.

For approximately m possible windows, this approach takes:

    O(m * n log n)

We can do better.

Instead of comparing character order, we can compare character
frequencies.

For example:

    p = "abc"

Frequency distribution:

    a -> 1
    b -> 1
    c -> 1

Now consider:

    window = "bca"

Frequency distribution:

    a -> 1
    b -> 1
    c -> 1

Both distributions are identical.

Therefore, the strings are anagrams.

We can store these frequencies in two arrays.

    vector<int> freq1(26, 0);
    vector<int> freq2(26, 0);

WHY SIZE 26?

Because the problem guarantees lowercase English letters.

There are exactly 26 lowercase English characters:

    a, b, c, d, ..., z

We map each character to an array index:

    'a' - 'a' = 0
    'b' - 'a' = 1
    'c' - 'a' = 2
    ...
    'z' - 'a' = 25

For example:

    freq['a' - 'a']++;
    freq['b' - 'a']++;

In actual C++:

    freq1[s[j] - 'a']++;

This increments the frequency of the character s[j].

IMPORTANT:

This 26-element array approach is suitable because the problem
restricts the input to lowercase English letters.

For arbitrary character sets, we would need a different
frequency representation.

--------------------------------------------------------------------
5. UNDERSTANDING THE TWO FREQUENCY ARRAYS
--------------------------------------------------------------------

Your implementation uses:

    vector<int> freq1(26, 0);
    vector<int> freq2(26, 0);

Let's understand their responsibilities.

freq2:

Stores the frequency of every character in p.

This is our REFERENCE FREQUENCY ARRAY.

It remains unchanged throughout the algorithm.

freq1:

Stores the frequency of characters in the CURRENT WINDOW of s.

This is our SLIDING WINDOW FREQUENCY ARRAY.

It changes whenever the window moves.

Our condition for an anagram is:

    if (freq1 == freq2)

C++ allows direct comparison of vectors.

This checks whether:
- Both vectors have the same size.
- Every corresponding element has the same value.

Since both vectors have 26 elements, equality means that every
lowercase character has exactly the same frequency.

Therefore:

    freq1 == freq2

means:

    CURRENT WINDOW IS AN ANAGRAM OF p

This is the central condition of the entire solution.

--------------------------------------------------------------------
6. INITIALIZING THE FREQUENCY ARRAYS
--------------------------------------------------------------------

Your code:

    for (int i = 0; i < n; i++) {
        freq2[p[i] - 'a']++;
    }

    for (int j = 0; j < n; j++) {
        freq1[s[j] - 'a']++;
    }

Let's understand both loops.

FIRST LOOP:

We traverse p and calculate its character frequencies.

Example:

    p = "abc"

Initially:

    freq2 = [0, 0, 0, 0, ..., 0]

After processing 'a':

    freq2[a] = 1

After processing 'b':

    freq2[b] = 1

After processing 'c':

    freq2[c] = 1

Conceptually:

    a -> 1
    b -> 1
    c -> 1

SECOND LOOP:

We process the first n characters of s.

Why only n characters?

Because our first sliding window must have exactly the same
length as p.

Suppose:

    s = "cbaebabacd"
    p = "abc"

Our first window is:

    "cba"

Its frequency distribution is:

    a -> 1
    b -> 1
    c -> 1

Therefore:

    freq1 == freq2

The first window is an anagram.

We store its starting index:

    ans.push_back(0);

IMPORTANT:

We initialize the first window separately.

After that, we do NOT rebuild the frequency array for every
new window.

Instead, we update it incrementally.

That is what makes sliding window efficient.

--------------------------------------------------------------------
7. UNDERSTANDING THE SLIDING WINDOW
--------------------------------------------------------------------

This is the most important part of the solution.

Your variables:

    int left = 0;
    int right = n - 1;

Represent the boundaries of our current window.

Initially:

    left = 0
    right = n - 1

The window size is:

    right - left + 1

Substituting:

    (n - 1) - 0 + 1 = n

Therefore, the first window has exactly n characters.

For:

    s = "cbaebabacd"
    p = "abc"

We have:

    left = 0
    right = 2

Our window is:

    c b a
    ^   ^
    L   R

Now we need to move the window one position to the right.

The old window:

    c b a

The new window:

      b a e

What changed?

- The leftmost character 'c' left the window.
- The next character 'e' entered the window.

This is the fundamental sliding window operation.

We do NOT need to recalculate the entire frequency array.

We only need two updates.

STEP 1: REMOVE THE OUTGOING CHARACTER

    freq1[s[left] - 'a']--;

This decreases the frequency of the character that is leaving.

In our example:

    'c' leaves the window.

Therefore:

    freq1['c' - 'a']--;

STEP 2: ADD THE INCOMING CHARACTER

    freq1[s[right + 1] - 'a']++;

Why right + 1?

Because right currently points to the last character of the
old window.

The next character is located at:

    right + 1

In our example:

    right = 2

Therefore:

    right + 1 = 3

And:

    s[3] = 'e'

So we add 'e' to the frequency array.

STEP 3: MOVE BOTH POINTERS

    left++;
    right++;

After these operations, our window moves one position forward.

The new window is:

    "bae"

Its size remains n.

This is the complete fixed-size sliding window operation.

--------------------------------------------------------------------
8. WHY DO WE REMOVE BEFORE ADDING?
--------------------------------------------------------------------

Your code:

    freq1[s[left] - 'a']--;
    freq1[s[right + 1] - 'a']++;

This is a logical way to update the frequency distribution.

First, we remove the character that is no longer part of
the window.

Then, we add the character that has entered the window.

The order is important for understanding the window's membership,
although for these independent frequency updates, swapping the
two statements would also produce the same final frequencies.

The important rule is:

    REMOVE OUTGOING CHARACTER
    ADD INCOMING CHARACTER

After both operations, freq1 represents exactly the new window.

--------------------------------------------------------------------
9. WHY DO WE USE THIS WHILE CONDITION?
--------------------------------------------------------------------

Your code:

    while (right < m - 1)

Let's understand it carefully.

Initially:

    right = n - 1

The last valid index of s is:

    m - 1

We can move the window only when another character exists
after the current right boundary.

That means:

    right + 1 < m

Rearranging:

    right < m - 1

This is exactly your condition.

The loop stops when right reaches m - 1.

At that point, the current window already includes the final
character of s.

There is no character left to enter the window.

Therefore, no more sliding is possible.

This condition prevents out-of-bounds access.

--------------------------------------------------------------------
10. COMPLETE DRY RUN
--------------------------------------------------------------------

Let's take:

    s = "cbaebabacd"
    p = "abc"

Values:

    m = 10
    n = 3

Reference frequency:

    freq2:
    a = 1
    b = 1
    c = 1

All other characters = 0.

INITIAL WINDOW:

    left = 0
    right = 2

    Window = "cba"

    freq1:
    a = 1
    b = 1
    c = 1

Comparison:

    freq1 == freq2

    TRUE

Therefore:

    ans = [0]

Now we start sliding.

------------------------------------------------------------
WINDOW 1
------------------------------------------------------------

Old window:

    "cba"

Outgoing character:

    s[left] = s[0] = 'c'

Incoming character:

    s[right + 1] = s[3] = 'e'

Operations:

    freq1['c' - 'a']--;
    freq1['e' - 'a']++;

Move pointers:

    left = 1
    right = 3

New window:

    "bae"

Frequency:

    a = 1
    b = 1
    e = 1

Comparison:

    freq1 != freq2

Not an anagram.

ans = [0]

------------------------------------------------------------
WINDOW 2
------------------------------------------------------------

Old window:

    "bae"

Outgoing:

    s[1] = 'b'

Incoming:

    s[4] = 'b'

The character 'b' leaves and another 'b' enters.

Therefore, its frequency remains unchanged.

New window:

    "aeb"

Frequency:

    a = 1
    b = 1
    e = 1

Comparison:

    freq1 != freq2

Not an anagram.

ans = [0]

------------------------------------------------------------
WINDOW 3
------------------------------------------------------------

Old window:

    "aeb"

Outgoing:

    s[2] = 'a'

Incoming:

    s[5] = 'a'

Again, the same character leaves and enters.

New window:

    "eba"

Frequency:

    a = 1
    b = 1
    e = 1

Comparison:

    freq1 != freq2

Not an anagram.

ans = [0]

------------------------------------------------------------
WINDOW 4
------------------------------------------------------------

Old window:

    "eba"

Outgoing:

    s[3] = 'e'

Incoming:

    s[6] = 'b'

New window:

    "bab"

Frequency:

    a = 1
    b = 2

Comparison:

    freq1 != freq2

Not an anagram.

ans = [0]

------------------------------------------------------------
WINDOW 5
------------------------------------------------------------

Old window:

    "bab"

Outgoing:

    s[4] = 'b'

Incoming:

    s[7] = 'a'

New window:

    "aba"

Frequency:

    a = 2
    b = 1

Comparison:

    freq1 != freq2

Not an anagram.

ans = [0]

------------------------------------------------------------
WINDOW 6
------------------------------------------------------------

Old window:

    "aba"

Outgoing:

    s[5] = 'a'

Incoming:

    s[8] = 'c'

New window:

    "bac"

Frequency:

    a = 1
    b = 1
    c = 1

Comparison:

    freq1 == freq2

TRUE!

Therefore:

    ans.push_back(left);

Current left:

    left = 6

So:

    ans = [0, 6]

------------------------------------------------------------
WINDOW 7
------------------------------------------------------------

Old window:

    "bac"

Outgoing:

    s[6] = 'b'

Incoming:

    s[9] = 'd'

New window:

    "acd"

Frequency:

    a = 1
    c = 1
    d = 1

Comparison:

    freq1 != freq2

Not an anagram.

ans = [0, 6]

Now:

    right = 9
    m - 1 = 9

Condition:

    right < m - 1

    9 < 9

    FALSE

Loop terminates.

FINAL ANSWER:

    [0, 6]

--------------------------------------------------------------------
11. DRY RUN SUMMARY TABLE
--------------------------------------------------------------------

Input:

    s = "cbaebabacd"
    p = "abc"

    Reference frequency = {a:1, b:1, c:1}

    +-------+--------+----------+-------------+
    | Index | Window | Anagram? | Answer      |
    +-------+--------+----------+-------------+
    | 0     | cba    | Yes      | [0]         |
    | 1     | bae    | No       | [0]         |
    | 2     | aeb    | No       | [0]         |
    | 3     | eba    | No       | [0]         |
    | 4     | bab    | No       | [0]         |
    | 5     | aba    | No       | [0]         |
    | 6     | bac    | Yes      | [0, 6]      |
    | 7     | acd    | No       | [0, 6]      |
    +-------+--------+----------+-------------+

Final output:

    [0, 6]

--------------------------------------------------------------------
12. WHY DO WE COMPARE THE FREQUENCY ARRAYS AFTER EVERY SLIDE?
--------------------------------------------------------------------

Your code:

    if (freq1 == freq2) {
        ans.push_back(left);
    }

Every time we move the window, its character distribution changes.

We need to check whether the new window is an anagram of p.

If both frequency arrays match, the current window contains
exactly the same character frequencies as p.

Therefore, its starting index is a valid answer.

Notice that we do not return immediately after finding a match.

WHY?

Because the problem asks for ALL anagram starting indices.

We must continue sliding until we have examined every possible
window.

This is the key difference from LeetCode 567.

In LeetCode 567:

    if (freq1 == freq2) {
        return true;
    }

In LeetCode 438:

    if (freq1 == freq2) {
        ans.push_back(left);
    }

One problem asks whether a match exists.

The other asks us to collect every match.

--------------------------------------------------------------------
13. WHY IS THE SOLUTION EFFICIENT?
--------------------------------------------------------------------

Let's analyze the algorithm.

PHASE 1: BUILD FREQUENCY ARRAY OF p

    for (int i = 0; i < n; i++) {
        freq2[p[i] - 'a']++;
    }

This takes:

    O(n)

PHASE 2: BUILD FIRST WINDOW

    for (int j = 0; j < n; j++) {
        freq1[s[j] - 'a']++;
    }

This takes:

    O(n)

PHASE 3: SLIDE THE WINDOW

The window moves at most:

    m - n

times.

Each movement performs:

- One decrement.
- One increment.
- Two pointer increments.
- One frequency-array comparison.

The frequency-array comparison checks 26 elements.

Because 26 is a constant:

    O(26) = O(1)

Therefore, each window movement takes constant time.

Total sliding cost:

    O(m)

OVERALL TIME COMPLEXITY:

    O(n) + O(n) + O(m)

    O(m + n)

Since n <= m after the early check:

    O(m)

SPACE COMPLEXITY:

We use:

    freq1 -> 26 integers
    freq2 -> 26 integers
    ans   -> output vector

The two frequency arrays require constant auxiliary space.

    O(26 + 26) = O(1)

The answer vector can contain up to:

    m - n + 1

indices.

Therefore:

    Auxiliary space excluding output = O(1)

    Total space including output = O(m - n + 1)

This distinction is important in interviews.

--------------------------------------------------------------------
14. EDGE CASES
--------------------------------------------------------------------

Let's consider some important edge cases.

CASE 1: p IS LONGER THAN s

    s = "ab"
    p = "abc"

Since:

    n > m

Return:

    []

Your early return handles this perfectly.

CASE 2: THE ENTIRE STRING IS AN ANAGRAM

    s = "abc"
    p = "abc"

Only one window exists.

It matches.

Output:

    [0]

CASE 3: NO ANAGRAM EXISTS

    s = "abcdef"
    p = "xyz"

No window can match.

Output:

    []

CASE 4: REPEATED CHARACTERS

    s = "abab"
    p = "aab"

No substring of length 3 contains two 'a' characters.

Output:

    []

This case demonstrates why frequency counting is important.

We cannot simply check whether the characters exist.
Their exact frequencies must match.

CASE 5: MULTIPLE MATCHES

    s = "abab"
    p = "ab"

Windows:

    Index 0 -> "ab"
    Index 1 -> "ba"
    Index 2 -> "ab"

All three are anagrams.

Output:

    [0, 1, 2]

CASE 6: ALL CHARACTERS ARE THE SAME

    s = "aaaaa"
    p = "aa"

Every window is an anagram.

Output:

    [0, 1, 2, 3]

CASE 7: MATCH ONLY AT THE END

    s = "xyzabc"
    p = "abc"

The final window is "abc".

Output:

    [3]

This verifies that our loop examines the final possible window.

--------------------------------------------------------------------
15. COMMON MISTAKES TO AVOID
--------------------------------------------------------------------

MISTAKE 1: USING THE WRONG WINDOW SIZE

The window must always have:

    p.length()

characters.

Do not use a variable-size window here.

MISTAKE 2: REBUILDING THE FREQUENCY ARRAY FOR EVERY WINDOW

Recounting every character in every substring would be inefficient.

Instead:

    Remove one outgoing character.
    Add one incoming character.

MISTAKE 3: FORGETTING TO REMOVE THE OUTGOING CHARACTER

If we only add incoming characters, our frequency array will
keep accumulating characters.

It will no longer represent the current window.

MISTAKE 4: USING right INSTEAD OF right + 1

The incoming character is immediately after the current window.

Its index is:

    right + 1

MISTAKE 5: RETURNING AFTER THE FIRST MATCH

The problem asks for all matches.

Collect every matching starting index.

MISTAKE 6: COMPARING ONLY CHARACTER PRESENCE

For example:

    "aab"
    "abb"

Both contain 'a' and 'b'.

But their frequencies differ.

They are not anagrams.

MISTAKE 7: USING A WINDOW OF THE WRONG LENGTH

Two strings can have identical character presence but different
lengths and frequencies.

Frequency equality of the entire 26-element arrays guarantees
both the correct character counts and the correct length here.

--------------------------------------------------------------------
16. CONNECTION WITH LEETCODE 567
--------------------------------------------------------------------

You have now practiced two closely related problems.

LEETCODE 567 — PERMUTATION IN STRING

Question:

    Does s2 contain any permutation of s1?

Return:

    true / false

LEETCODE 438 — FIND ALL ANAGRAMS IN A STRING

Question:

    Find all starting positions in s where an anagram of p exists.

Return:

    vector<int>

Shared algorithm:

    1. Create two frequency arrays.
    2. Count characters in the pattern.
    3. Build the first fixed-size window.
    4. Compare the frequency arrays.
    5. Remove the outgoing character.
    6. Add the incoming character.
    7. Compare again.

Only the action after finding a match changes.

567:

    Return true.

438:

    Store the starting index and continue.

This is an excellent example of recognizing a reusable pattern
instead of learning each problem independently.

--------------------------------------------------------------------
17. A REUSABLE FIXED-SIZE SLIDING WINDOW TEMPLATE
--------------------------------------------------------------------

For problems involving character frequencies and a fixed window:

    int windowSize = pattern.length();

    if (windowSize > s.length()) {
        return appropriate_empty_result;
    }

    vector<int> required(26, 0);
    vector<int> window(26, 0);

    // Build required frequency.
    for (char ch : pattern) {
        required[ch - 'a']++;
    }

    // Build first window.
    for (int i = 0; i < windowSize; i++) {
        window[s[i] - 'a']++;
    }

    // Check first window.
    // Then slide one character at a time.

    for (int right = windowSize; right < s.length(); right++) {

        // Remove outgoing character.
        window[s[right - windowSize] - 'a']--;

        // Add incoming character.
        window[s[right] - 'a']++;

        // Check the current window.
    }

This alternative template uses a slightly different pointer
representation.

Your implementation uses left and right boundaries.

Both approaches are correct.

The important thing is to maintain the invariant:

    FREQUENCY ARRAY = FREQUENCIES OF THE CURRENT WINDOW

--------------------------------------------------------------------
18. INTERVIEW QUESTIONS AND ANSWERS
--------------------------------------------------------------------

Q1. Why is this a fixed-size sliding window problem?

Because every anagram of p must have exactly the same length
as p. Therefore, every candidate substring has a fixed length.

Q2. Why do we use frequency arrays instead of sorting?

Sorting every window repeatedly would cost O(n log n) per window.
Frequency arrays let us update a window in O(1) and compare
26 character counts in O(1).

Q3. Why are the frequency arrays of size 26?

Because the problem guarantees lowercase English letters.
Each character maps to an index from 0 to 25.

Q4. Why do we need two frequency arrays?

One stores the fixed required frequencies of p.
The other stores the frequencies of the current window in s.

Q5. Why do we remove and add only one character per slide?

Two consecutive windows of equal size overlap in n - 1
characters. Only one character leaves and one enters.

Q6. Why do we continue after finding an anagram?

Because the problem asks for every starting index, not just
whether an anagram exists.

Q7. What is the time complexity?

O(m + n), which simplifies to O(m) because n <= m after
the initial length check.

Q8. What is the auxiliary space complexity?

O(1), because we use two arrays of 26 integers.

The output vector can take O(m - n + 1) additional space.

Q9. What happens if p contains repeated characters?

The frequency array stores exact character counts, so repeated
characters are handled naturally.

Q10. Can this approach work with uppercase letters?

Yes, but the mapping must be adjusted, or a suitable frequency
structure must be used.

Q11. Why is comparing two vectors acceptable?

Because each vector contains only 26 elements. Comparing them
takes constant time with respect to the input length.

Q12. What is the most important invariant?

At every comparison:

    freq1 represents exactly the current window of s.

If this invariant is maintained, equality with freq2 correctly
identifies an anagram.

--------------------------------------------------------------------
19. FINAL IMPLEMENTATION — YOUR SOLUTION
--------------------------------------------------------------------

Your implementation is correct and accepted in principle.

I have kept your original variable names and overall logic.

The only changes below are formatting and explanatory comments.

--------------------------------------------------------------------
*/

class Solution {
public:
    vector<int> findAnagrams(string s, string p) {

        // Length of the source string.
        int m = s.length();

        // Length of the pattern string.
        int n = p.length();

        // Every anagram must have the same length as p.
        // If p is longer than s, no valid window can exist.
        if (n > m) {
            return {};
        }

        // Stores character frequencies of the current window.
        vector<int> freq1(26, 0);

        // Stores the required character frequencies of p.
        vector<int> freq2(26, 0);

        // Stores starting indices of all matching windows.
        vector<int> ans;

        // Left and right boundaries of the current window.
        int left = 0;
        int right = n - 1;

        // Build the required frequency array using p.
        for (int i = 0; i < n; i++) {
            freq2[p[i] - 'a']++;
        }

        // Build the frequency array for the first window of s.
        for (int j = 0; j < n; j++) {
            freq1[s[j] - 'a']++;
        }

        // Check whether the first window is an anagram.
        if (freq1 == freq2) {
            ans.push_back(0);
        }

        // Slide the window until it reaches the end of s.
        while (right < m - 1) {

            // Remove the character leaving the current window.
            freq1[s[left] - 'a']--;

            // Add the next character entering the window.
            freq1[s[right + 1] - 'a']++;

            // Move both boundaries one position forward.
            left++;
            right++;

            // Check whether the updated window is an anagram.
            if (freq1 == freq2) {

                // Store the starting index of the matching window.
                ans.push_back(left);
            }
        }

        // Return every matching starting index.
        return ans;
    }
};

/*
--------------------------------------------------------------------
20. FINAL COMPLEXITY ANALYSIS
--------------------------------------------------------------------

Let:

    m = s.length()
    n = p.length()

TIME COMPLEXITY:

Building freq2:

    O(n)

Building freq1:

    O(n)

Sliding the window:

    O(m)

Each frequency-array comparison:

    O(26) = O(1)

Overall:

    O(m + n)

Since n <= m:

    O(m)

AUXILIARY SPACE:

    Two arrays of 26 integers.

    O(1)

OUTPUT SPACE:

    At most m - n + 1 starting indices.

    O(m - n + 1)

--------------------------------------------------------------------
21. REVISION CHECKLIST
--------------------------------------------------------------------

Before considering this problem fully mastered, make sure
you can explain these points without looking at the solution:

[ ] Why must the window size equal p.length()?

[ ] Why is this a fixed-size sliding window problem?

[ ] Why do we need two frequency arrays?

[ ] Why are the arrays of size 26?

[ ] How does character-to-index mapping work?

[ ] Why do we build the first window separately?

[ ] Why do we decrement the outgoing character?

[ ] Why do we increment s[right + 1]?

[ ] Why do both pointers move forward together?

[ ] Why is the condition right < m - 1 correct?

[ ] Why does vector equality identify an anagram?

[ ] Why do we push left instead of returning immediately?

[ ] Why is the total time complexity O(m)?

[ ] Why is the auxiliary space complexity O(1)?

[ ] What is the difference between LeetCode 567 and 438?

--------------------------------------------------------------------
22. THE MOST IMPORTANT TAKEAWAY
--------------------------------------------------------------------

The biggest lesson from this problem is not the code.

It is recognizing this pattern:

    FIXED WINDOW SIZE
          +
    CHARACTER FREQUENCY
          +
    INCREMENTAL WINDOW UPDATE
          +
    FREQUENCY COMPARISON

Whenever a problem asks you to find substrings of a fixed length
that satisfy a character-frequency condition, this pattern
should immediately come to mind.

Remember the sliding window invariant:

    THE FREQUENCY ARRAY MUST ALWAYS REPRESENT THE CURRENT WINDOW.

Once you maintain that invariant, the rest becomes straightforward.

====================================================================
                  ALPHA'S DSA REVISION NOTES
                    LEETCODE 438 — COMPLETE
====================================================================
*/
