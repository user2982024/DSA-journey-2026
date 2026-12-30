
/*
===============================================================================
PROBLEM: 567. PERMUTATION IN STRING
PLATFORM: LEETCODE
TOPIC: SLIDING WINDOW + FREQUENCY COUNTING
APPROACH: FIXED-SIZE SLIDING WINDOW
DIFFICULTY: MEDIUM
===============================================================================


1. PROBLEM UNDERSTANDING
-------------------------------------------------------------------------------

We are given two strings:

    s1 = a pattern string
    s2 = a text string

We need to determine whether s2 contains any permutation of s1.

A permutation means that the characters can appear in any order, but their
frequencies must remain exactly the same.

For example:

    s1 = "ab"
    s2 = "eidbaooo"

Possible permutations of s1:

    "ab"
    "ba"

Since "ba" appears as a substring inside s2, the answer is TRUE.

Another example:

    s1 = "ab"
    s2 = "eidboaoo"

Neither "ab" nor "ba" appears as a substring, so the answer is FALSE.


IMPORTANT OBSERVATION:

We are NOT looking for the exact arrangement of characters in s1.

We are looking for a substring of s2 that contains exactly the same
characters with exactly the same frequencies as s1.

For example:

    s1 = "aab"
    s2 = "eidbaaooo"

The substring "baa" is a permutation of "aab".

Both strings contain:

    a -> 2
    b -> 1

Therefore, their frequency distributions are identical.


2. CONSTRAINT-BASED OBSERVATION
-------------------------------------------------------------------------------

The problem guarantees that both strings contain lowercase English letters.

Therefore, the possible characters are:

    a, b, c, d, e, ..., z

There are exactly 26 possible characters.

Instead of using an unordered_map<char, int>, we can use a fixed-size
frequency vector:

    vector<int> freq(26, 0);

This gives us constant auxiliary space.

To map a character to its corresponding vector index, we use:

    s[i] - 'a'

Examples:

    'a' - 'a' = 0
    'b' - 'a' = 1
    'c' - 'a' = 2
    'z' - 'a' = 25

This allows us to maintain character frequencies efficiently.


3. THINKING PROCESS / HOW WE DERIVED THE SOLUTION
-------------------------------------------------------------------------------

Let's understand how to approach this problem.

Suppose:

    s1 = "ab"
    s2 = "eidbaooo"

Let:

    m = s1.length()
    n = s2.length()

Our first important observation is that every permutation of s1 has
exactly the same length as s1.

Therefore, we do not need to examine substrings of different lengths.

We only need to examine windows of size m inside s2.

This is the key observation that leads us to FIXED-SIZE SLIDING WINDOW.

For example:

    s1 = "ab"
    m = 2

Every possible window inside s2 must contain exactly two characters.

The windows are:

    ei
    id
    db
    ba
    ao
    oo
    oo

We need to determine whether at least one of these windows has the same
character frequencies as s1.

Instead of generating all possible substrings and sorting them, we can
maintain their frequencies using two vectors.


4. DATA STRUCTURES USED
-------------------------------------------------------------------------------

We use two frequency vectors:

    vector<int> freq1(26, 0);
    vector<int> freq2(26, 0);

PURPOSE OF freq1:

It stores the frequency of every character in s1.

PURPOSE OF freq2:

It stores the frequency of every character in the current window of s2.

We also use two pointers:

    int left = 0;
    int right = m - 1;

These pointers represent the boundaries of our current window.

IMPORTANT:

The initial window must have exactly m characters.

Since indexing starts from zero, the last index of a window of size m is:

    m - 1

Therefore:

    right = m - 1;

NOT:

    right = n - 1;


5. STEP-BY-STEP ALGORITHM
-------------------------------------------------------------------------------

STEP 1: GET THE LENGTHS

    int m = s1.length();
    int n = s2.length();

We store the lengths of both strings.

STEP 2: HANDLE AN IMPOSSIBLE CASE

    if (m > n) {
        return false;
    }

If s1 is longer than s2, there is no possibility that s2 contains
a substring with the same length as s1.

Therefore, we immediately return false.

This also prevents unnecessary frequency calculations.

STEP 3: INITIALIZE FREQUENCY VECTORS

    vector<int> freq1(26, 0);
    vector<int> freq2(26, 0);

Both vectors initially contain 26 zeroes.

STEP 4: COUNT FREQUENCIES IN s1

    for (int i = 0; i < m; i++) {
        freq1[s1[i] - 'a']++;
    }

We traverse s1 and increment the corresponding character frequency.

For:

    s1 = "ab"

We obtain:

    a -> 1
    b -> 1

All other character frequencies remain zero.

STEP 5: COUNT FREQUENCIES IN THE INITIAL WINDOW OF s2

    for (int j = 0; j < m; j++) {
        freq2[s2[j] - 'a']++;
    }

We only traverse the first m characters of s2.

Why?

Because our window must have the same length as s1.

For:

    s2 = "eidbaooo"
    m = 2

The initial window is:

    "ei"

Its frequency distribution is:

    e -> 1
    i -> 1

STEP 6: COMPARE THE INITIAL WINDOW

    if (freq1 == freq2) {
        return true;
    }

C++ vectors support direct equality comparison.

This compares all 26 frequency values.

If both frequency distributions are identical, the current window is
a permutation of s1.

We immediately return true.

Otherwise, we move the sliding window.

STEP 7: SLIDE THE WINDOW

This is the most important part of the algorithm.

Instead of rebuilding the frequency vector from scratch for every
new window, we update only two characters.

When the window moves one position to the right:

    1. The character at the left boundary leaves the window.
    2. The next character enters the window.
    3. The left pointer moves one position forward.
    4. The right pointer moves one position forward.

The outgoing character's frequency must decrease:

    freq2[s2[left] - 'a']--;

The incoming character's frequency must increase:

    freq2[s2[right + 1] - 'a']++;

Then we move both pointers:

    left++;
    right++;

Finally, we compare the frequency vectors again.

If they match, we return true.

STEP 8: RETURN FALSE

If we examine every possible window and none of them matches s1,
there is no permutation of s1 in s2.

Therefore:

    return false;


6. COMPLETE DRY RUN
-------------------------------------------------------------------------------

INPUT:

    s1 = "ab"
    s2 = "eidbaooo"

LENGTHS:

    m = 2
    n = 8

INITIAL FREQUENCIES:

    freq1:

        a -> 1
        b -> 1

    freq2 for initial window "ei":

        e -> 1
        i -> 1

INITIAL WINDOW:

    s2 = e i d b a o o o
         ^
         left = 0
           ^
           right = 1

COMPARISON:

    freq1 != freq2

Therefore, we continue.

-------------------------------------------
WINDOW MOVEMENT 1
-------------------------------------------

Current window:

    "ei"

Outgoing character:

    e

Incoming character:

    d

Frequency updates:

    freq2[e]--;
    freq2[d]++;

New window:

    "id"

New pointers:

    left = 1
    right = 2

Comparison:

    "ab" frequency != "id" frequency

Continue.

-------------------------------------------
WINDOW MOVEMENT 2
-------------------------------------------

Current window:

    "id"

Outgoing character:

    i

Incoming character:

    b

Frequency updates:

    freq2[i]--;
    freq2[b]++;

New window:

    "db"

New pointers:

    left = 2
    right = 3

Comparison:

    "ab" frequency != "db" frequency

Continue.

-------------------------------------------
WINDOW MOVEMENT 3
-------------------------------------------

Current window:

    "db"

Outgoing character:

    d

Incoming character:

    a

Frequency updates:

    freq2[d]--;
    freq2[a]++;

New window:

    "ba"

New pointers:

    left = 3
    right = 4

Comparison:

    freq1 = {a:1, b:1}
    freq2 = {a:1, b:1}

Both frequency distributions are identical!

Therefore:

    return true;

FINAL OUTPUT:

    true

We found "ba", which is a permutation of "ab".


7. WHY SLIDING WINDOW IS BETTER THAN BRUTE FORCE
-------------------------------------------------------------------------------

A brute-force approach could generate every substring of length m
and calculate its character frequencies independently.

There are approximately O(n) windows.

If we recalculate the frequencies for every window, each calculation
takes O(m) time.

The resulting complexity would be:

    O(n * m)

Our sliding-window approach avoids recalculating the entire window.

For every movement, we only:

    1. Decrease one frequency.
    2. Increase one frequency.
    3. Compare two fixed-size frequency vectors.

The vectors contain exactly 26 elements.

Therefore, comparing them takes O(26), which is constant time because
the alphabet size is fixed.

This gives us an overall linear-time solution.


8. IMPORTANT BUG ENCOUNTERED DURING IMPLEMENTATION
-------------------------------------------------------------------------------

ORIGINAL INITIALIZATION:

    int left = 0;
    int right = n - 1;

The problem with this initialization is that our initial frequency vector
contains only the first m characters of s2.

However, right was pointing to the last index of the entire string.

These two things do not represent the same window.

CORRECT INITIALIZATION:

    int left = 0;
    int right = m - 1;

WHY?

A window containing m elements, starting at index zero, ends at index m - 1.

For example:

    m = 3

Initial indices:

    0, 1, 2

Therefore:

    right = 2

This ensures that our pointers accurately represent the initial window.

This is an important sliding-window detail:

The window boundaries must always match the actual elements whose
frequencies are currently stored.


9. IMPORTANT EDGE CASES
-------------------------------------------------------------------------------

CASE 1: s1 IS LONGER THAN s2

    s1 = "abcd"
    s2 = "ab"

Expected output:

    false

Handled by:

    if (m > n) return false;

CASE 2: BOTH STRINGS ARE IDENTICAL

    s1 = "abc"
    s2 = "abc"

Expected output:

    true

The initial frequency comparison returns true.

CASE 3: PERMUTATION EXISTS AT THE END

    s1 = "ab"
    s2 = "eidba"

Expected output:

    true

The algorithm checks every valid window, including the final one.

CASE 4: NO PERMUTATION EXISTS

    s1 = "ab"
    s2 = "eidboaoo"

Expected output:

    false

The algorithm finishes examining all windows and returns false.

CASE 5: REPEATED CHARACTERS

    s1 = "aab"
    s2 = "eidbaao"

Expected output:

    true

The frequency vectors correctly account for repeated characters.

This is why frequency counting is important. Simply checking whether
all required characters appear would not be sufficient.


10. TIME COMPLEXITY ANALYSIS
-------------------------------------------------------------------------------

Let:

    m = length of s1
    n = length of s2

A. INITIALIZING THE FREQUENCY VECTOR

    vector<int> freq1(26, 0);
    vector<int> freq2(26, 0);

Both vectors have a fixed size of 26.

Therefore, initialization takes:

    O(26) = O(1)

B. BUILDING THE FREQUENCY OF s1

We traverse all m characters:

    O(m)

C. BUILDING THE INITIAL WINDOW FREQUENCY

We traverse the first m characters of s2:

    O(m)

D. SLIDING WINDOW

The window moves at most n - m times.

Each movement performs:

    - One decrement.
    - One increment.
    - A comparison of two 26-element vectors.
    - Two pointer increments.

Each comparison costs O(26), which is O(1).

Therefore:

    O(n - m)

E. TOTAL TIME COMPLEXITY

    O(1) + O(m) + O(m) + O(n - m)

    O(n + m)

Since m <= n after our early length check:

    FINAL TIME COMPLEXITY = O(n)

This is an optimal asymptotic time complexity because, in the worst case,
we may need to inspect all characters of s2.


11. SPACE COMPLEXITY ANALYSIS
-------------------------------------------------------------------------------

We use:

    freq1 = vector<int>(26, 0)
    freq2 = vector<int>(26, 0)

Each vector contains exactly 26 integers.

Therefore:

    26 + 26 = 52 integers

The number of stored elements does not grow with the input size.

The pointers and length variables also require constant space.

Therefore:

    FINAL AUXILIARY SPACE COMPLEXITY = O(1)

IMPORTANT:

We are not counting the input strings as auxiliary space.


12. IMPORTANT INTERVIEW TAKEAWAYS
-------------------------------------------------------------------------------

1. Whenever a problem asks whether a permutation of one string exists
   inside another string, consider frequency counting.

2. A permutation preserves character frequencies, not character order.

3. If every valid candidate substring must have the same length,
   consider a fixed-size sliding window.

4. Instead of rebuilding the frequency distribution after every movement,
   update only the outgoing and incoming characters.

5. When the character set is fixed and small, a frequency array can be
   more efficient and simpler than an unordered_map.

6. Always ensure that the initial window boundaries match the number
   of elements inserted into the window's frequency structure.

7. The two-pointer representation is:

       left = starting index of the window
       right = ending index of the window

   The window length is:

       right - left + 1

8. For this problem, the window length must always remain equal to m.


13. FINAL COMPLEXITY SUMMARY
-------------------------------------------------------------------------------

TIME COMPLEXITY:

    O(n)

SPACE COMPLEXITY:

    O(1)

APPROACH:

    Fixed-Size Sliding Window + Frequency Counting

DATA STRUCTURES:

    Two vectors of size 26

POINTERS:

    left and right


14. FINAL CORRECTED C++ IMPLEMENTATION
-------------------------------------------------------------------------------
*/

class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        int m = s1.length();
        int n = s2.length();

        // If s1 is longer than s2, no valid permutation can exist.
        if (m > n) {
            return false;
        }

        // Frequency vectors for s1 and the current window in s2.
        vector<int> freq1(26, 0);
        vector<int> freq2(26, 0);

        // The initial window starts at index 0 and ends at index m - 1.
        int left = 0;
        int right = m - 1;

        // Build the frequency distribution of s1.
        for (int i = 0; i < m; i++) {
            freq1[s1[i] - 'a']++;
        }

        // Build the frequency distribution of the initial window in s2.
        for (int j = 0; j < m; j++) {
            freq2[s2[j] - 'a']++;
        }

        // Check whether the initial window is a permutation of s1.
        if (freq1 == freq2) {
            return true;
        }

        // Slide the fixed-size window across the remaining characters.
        while (right < n - 1) {

            // Remove the character leaving the window.
            freq2[s2[left] - 'a']--;

            // Add the character entering the window.
            freq2[s2[right + 1] - 'a']++;

            // Move both window boundaries one position to the right.
            left++;
            right++;

            // Check whether the updated window is a valid permutation.
            if (freq1 == freq2) {
                return true;
            }
        }

        // No window matched the frequency distribution of s1.
        return false;
    }
};


/*
===============================================================================
FINAL REVISION NOTES
===============================================================================

PROBLEM:

    LeetCode 567 - Permutation in String

MY SOLUTION:

    Two frequency vectors + Fixed-Size Sliding Window

WHAT I LEARNED:

    - A permutation is determined by character frequencies.
    - Fixed-size windows are useful when the required substring length
      is already known.
    - Only the outgoing and incoming characters need frequency updates.
    - A 26-element vector is sufficient for lowercase English letters.
    - Initial window boundaries must be initialized using m, not n.

BUG FIXED:

    right = n - 1;

CORRECT VERSION:

    right = m - 1;

FINAL COMPLEXITIES:

    Time:  O(n)
    Space: O(1)

STATUS:

    CORRECTED IMPLEMENTATION

===============================================================================
*/
