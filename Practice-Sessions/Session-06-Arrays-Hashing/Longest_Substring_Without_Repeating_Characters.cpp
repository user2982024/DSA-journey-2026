
/*
===============================================================================
PROBLEM: 3. LONGEST SUBSTRING WITHOUT REPEATING CHARACTERS
PLATFORM: LEETCODE
TOPIC: SLIDING WINDOW + HASHING
APPROACH: VARIABLE-SIZE SLIDING WINDOW
DIFFICULTY: MEDIUM
LANGUAGE: C++
===============================================================================


1. PROBLEM UNDERSTANDING
-------------------------------------------------------------------------------

We are given a string s.

Our task is to find the length of the longest substring that contains
no repeating characters.

IMPORTANT:

A substring is a contiguous sequence of characters.

This means that all characters in the substring must be consecutive
in the original string.

We cannot skip characters or select arbitrary positions.

We only need to return the LENGTH of the longest valid substring,
not the substring itself.


EXAMPLE 1:

    Input:

        s = "abcabcbb"

    Possible substrings without repeating characters:

        "abc" -> length 3
        "bca" -> length 3
        "cab" -> length 3

    The longest valid substring has length 3.

    Output:

        3


EXAMPLE 2:

    Input:

        s = "bbbbb"

    Every character is repeated.

    The longest valid substring containing no repeating characters
    is any single character:

        "b"

    Output:

        1


EXAMPLE 3:

    Input:

        s = "pwwkew"

    Some valid substrings are:

        "pw"  -> length 2
        "wke" -> length 3
        "kew" -> length 3

    The longest valid substring has length 3.

    Output:

        3


2. INITIAL THINKING: WHAT MAKES A WINDOW VALID?
-------------------------------------------------------------------------------

Before choosing a data structure or algorithm, we need to understand
the condition that makes a substring valid.

A substring is valid if:

    Every character appears at most once.

For example:

    "abc"    -> VALID
    "abcd"   -> VALID
    "aab"    -> INVALID
    "abbc"   -> INVALID
    "abca"   -> INVALID

We need to find the maximum length among all valid substrings.

A brute-force approach could generate all possible substrings and
check whether each one contains duplicate characters.

However, generating and checking every substring would be expensive.

We need a way to maintain a valid substring while traversing the string.

This leads us to:

    VARIABLE-SIZE SLIDING WINDOW.


3. WHY VARIABLE-SIZE SLIDING WINDOW?
-------------------------------------------------------------------------------

Sliding window is useful when we are dealing with contiguous portions
of an array or string.

There are two major variations:

    1. Fixed-Size Sliding Window
    2. Variable-Size Sliding Window

FIXED-SIZE SLIDING WINDOW:

    Used when the required window length is already known.

    Example:

        Find whether a permutation of s1 exists in s2.

    Every candidate window must have exactly the length of s1.

VARIABLE-SIZE SLIDING WINDOW:

    Used when the window length changes depending on whether
    the current window satisfies a particular condition.

    Example:

        Find the longest substring without repeating characters.

    We expand the window while it is valid.

    If it becomes invalid, we shrink it until it becomes valid again.

For this problem, the length of the longest valid substring is unknown.

Therefore, we need a variable-size sliding window.


4. THE MAIN IDEA
-------------------------------------------------------------------------------

We maintain two pointers:

    int left = 0;
    int right = 0;

These pointers represent the boundaries of our current window.

The current window is:

    s[left ... right]

We also maintain a frequency map:

    unordered_map<char, int> freqMap;

It stores:

    Character -> Frequency inside the current window

For example:

    Window = "abc"

    freqMap:

        a -> 1
        b -> 1
        c -> 1

This window is valid because every character has a frequency of 1.

Now consider:

    Window = "abca"

    freqMap:

        a -> 2
        b -> 1
        c -> 1

This window is invalid because character 'a' appears twice.

Therefore, we must shrink the window from the left until
the duplicate character is removed.


5. VARIABLES USED IN THE IMPLEMENTATION
-------------------------------------------------------------------------------

Our implementation uses the following variables:

    unordered_map<char, int> freqMap;
    int n = s.length();
    int left = 0;
    int right = 0;
    int validWindowLength = 0;
    int maxLengthOfWindow = 1;

Let's understand every variable.

A. freqMap

    Stores the frequency of every character inside the current window.

    Example:

        Window = "abca"

        freqMap:

            a -> 2
            b -> 1
            c -> 1

    It allows us to identify whether a character is repeated.

B. n

    Stores the length of the input string.

C. left

    Represents the starting index of the current window.

    When the window becomes invalid, left moves forward to remove
    characters from the beginning.

D. right

    Represents the ending index of the current window.

    It moves forward to expand the window by including new characters.

E. validWindowLength

    Stores the current window length.

    Whenever we expand the window, we increment it.

    Whenever we shrink the window, we decrement it.

    It should always represent:

        right - left + 1

    after the window has been restored to a valid state.

F. maxLengthOfWindow

    Stores the maximum valid window length encountered so far.

    We update it whenever we find a valid window that is longer
    than the previous maximum.


6. COMPLETE ALGORITHM
-------------------------------------------------------------------------------

STEP 1: HANDLE THE EMPTY STRING

    if (s.empty()) {
        return 0;
    }

If the string is empty, there is no substring.

Therefore, return zero immediately.

This also makes our initial maximum length of 1 safe for non-empty input.

STEP 2: INITIALIZE THE DATA STRUCTURE AND POINTERS

    unordered_map<char, int> freqMap;

    int n = s.length();

    int left = 0;
    int right = 0;

    int validWindowLength = 0;
    int maxLengthOfWindow = 1;

We start with an empty window.

STEP 3: EXPAND THE WINDOW

    while (right < n)

We continue while the right pointer is within the string.

For every iteration:

    freqMap[s[right]]++;
    validWindowLength++;

We add the current character to the frequency map.

We also increase the current window length.

At this point, the window might be valid or invalid.

STEP 4: CHECK WHETHER THE WINDOW IS INVALID

    while (freqMap[s[right]] > 1)

Why do we check the frequency of s[right]?

Because the character we just inserted is the character that
could have introduced a duplicate.

If its frequency is greater than one, the current window
contains a repeating character.

Therefore, we need to shrink the window.

STEP 5: SHRINK THE WINDOW FROM THE LEFT

    freqMap[s[left]]--;
    left++;
    validWindowLength--;

We remove the character at the left boundary from the current window.

Then we move left one position forward.

We also decrement the current window length.

We repeat this process until:

    freqMap[s[right]] <= 1

At that point, the current window is valid again.

IMPORTANT:

We use an INNER WHILE LOOP rather than an IF statement.

Why?

Because removing just one character might not be enough
to eliminate all duplicates.

We must keep shrinking until the current window satisfies
the no-repeating-character condition.

STEP 6: UPDATE THE MAXIMUM LENGTH

    maxLengthOfWindow = max(maxLengthOfWindow, validWindowLength);

This is performed only after the window becomes valid.

Why?

Because we are interested only in substrings without repeated characters.

We must never update our answer using an invalid window.

STEP 7: MOVE THE RIGHT POINTER

    right++;

We move right to include the next character in the next iteration.

STEP 8: RETURN THE ANSWER

    return maxLengthOfWindow;

After examining the entire string, maxLengthOfWindow contains
the length of the longest valid substring.


7. COMPLETE DRY RUN
-------------------------------------------------------------------------------

INPUT:

    s = "abcabcbb"

INITIALIZATION:

    left = 0
    right = 0
    validWindowLength = 0
    maxLengthOfWindow = 1

    freqMap = {}


-------------------------------------------
ITERATION 1
-------------------------------------------

    right = 0
    s[right] = 'a'

ADD CHARACTER:

    freqMap['a']++;

    freqMap:

        a -> 1

    validWindowLength = 1

CURRENT WINDOW:

    "a"

CHECK VALIDITY:

    freqMap['a'] = 1

    1 is not greater than 1.

Therefore, the window is valid.

UPDATE MAXIMUM:

    maxLengthOfWindow = max(1, 1)

    maxLengthOfWindow = 1

MOVE RIGHT:

    right = 1


-------------------------------------------
ITERATION 2
-------------------------------------------

    right = 1
    s[right] = 'b'

ADD CHARACTER:

    freqMap['b']++;

    freqMap:

        a -> 1
        b -> 1

    validWindowLength = 2

CURRENT WINDOW:

    "ab"

CHECK VALIDITY:

    freqMap['b'] = 1

    The window is valid.

UPDATE MAXIMUM:

    maxLengthOfWindow = max(1, 2)

    maxLengthOfWindow = 2

MOVE RIGHT:

    right = 2


-------------------------------------------
ITERATION 3
-------------------------------------------

    right = 2
    s[right] = 'c'

ADD CHARACTER:

    freqMap['c']++;

    freqMap:

        a -> 1
        b -> 1
        c -> 1

    validWindowLength = 3

CURRENT WINDOW:

    "abc"

CHECK VALIDITY:

    freqMap['c'] = 1

    The window is valid.

UPDATE MAXIMUM:

    maxLengthOfWindow = max(2, 3)

    maxLengthOfWindow = 3

MOVE RIGHT:

    right = 3


-------------------------------------------
ITERATION 4
-------------------------------------------

    right = 3
    s[right] = 'a'

ADD CHARACTER:

    freqMap['a']++;

    freqMap:

        a -> 2
        b -> 1
        c -> 1

    validWindowLength = 4

CURRENT WINDOW:

    "abca"

The character 'a' now appears twice.

CHECK VALIDITY:

    freqMap['a'] = 2

    The window is INVALID.

We must shrink it.

SHRINKING OPERATION:

    freqMap[s[left]]--;
    left++;
    validWindowLength--;

At this moment:

    s[left] = 'a'

Remove the first 'a'.

Updated frequencies:

    a -> 1
    b -> 1
    c -> 1

Updated pointers:

    left = 1

Updated window length:

    validWindowLength = 3

CURRENT WINDOW:

    "bca"

CHECK AGAIN:

    freqMap['a'] = 1

    The window is now VALID.

UPDATE MAXIMUM:

    maxLengthOfWindow = max(3, 3)

    maxLengthOfWindow = 3

MOVE RIGHT:

    right = 4


-------------------------------------------
ITERATION 5
-------------------------------------------

    right = 4
    s[right] = 'b'

ADD CHARACTER:

    freqMap['b']++;

    freqMap:

        a -> 1
        b -> 2
        c -> 1

    validWindowLength = 4

CURRENT WINDOW:

    "bcab"

The character 'b' is repeated.

CHECK VALIDITY:

    freqMap['b'] = 2

    The window is INVALID.

SHRINK FROM THE LEFT:

First removal:

    s[left] = 'b'

    freqMap['b']--;

    b -> 1

    left = 2

    validWindowLength = 3

CURRENT WINDOW:

    "cab"

Now:

    freqMap['b'] = 1

The window is VALID.

UPDATE MAXIMUM:

    maxLengthOfWindow = max(3, 3)

    maxLengthOfWindow = 3

MOVE RIGHT:

    right = 5


-------------------------------------------
ITERATION 6
-------------------------------------------

    right = 5
    s[right] = 'c'

ADD CHARACTER:

    freqMap['c']++;

    freqMap:

        a -> 1
        b -> 1
        c -> 2

    validWindowLength = 4

CURRENT WINDOW:

    "cabc"

The character 'c' is repeated.

SHRINK FROM THE LEFT:

First removal:

    s[left] = 'c'

    freqMap['c']--;

    c -> 1

    left = 3

    validWindowLength = 3

CURRENT WINDOW:

    "abc"

The window is now VALID.

UPDATE MAXIMUM:

    maxLengthOfWindow = max(3, 3)

    maxLengthOfWindow = 3

MOVE RIGHT:

    right = 6


-------------------------------------------
ITERATION 7
-------------------------------------------

    right = 6
    s[right] = 'b'

ADD CHARACTER:

    freqMap['b']++;

    freqMap:

        a -> 1
        b -> 2
        c -> 1

    validWindowLength = 4

CURRENT WINDOW:

    "abcb"

The character 'b' is repeated.

SHRINK FROM THE LEFT:

First removal:

    s[left] = 'a'

    freqMap['a']--;

    a -> 0

    left = 4

    validWindowLength = 3

CURRENT WINDOW:

    "bcb"

The character 'b' is still repeated.

Therefore, we must continue shrinking.

Second removal:

    s[left] = 'b'

    freqMap['b']--;

    b -> 1

    left = 5

    validWindowLength = 2

CURRENT WINDOW:

    "cb"

The window is now VALID.

UPDATE MAXIMUM:

    maxLengthOfWindow = max(3, 2)

    maxLengthOfWindow = 3

MOVE RIGHT:

    right = 7


-------------------------------------------
ITERATION 8
-------------------------------------------

    right = 7
    s[right] = 'b'

ADD CHARACTER:

    freqMap['b']++;

    freqMap:

        b -> 2
        c -> 1

    validWindowLength = 3

CURRENT WINDOW:

    "cbb"

The character 'b' is repeated.

SHRINK FROM THE LEFT:

First removal:

    s[left] = 'c'

    freqMap['c']--;

    c -> 0

    left = 6

    validWindowLength = 2

CURRENT WINDOW:

    "bb"

The character 'b' is still repeated.

Continue shrinking.

Second removal:

    s[left] = 'b'

    freqMap['b']--;

    b -> 1

    left = 7

    validWindowLength = 1

CURRENT WINDOW:

    "b"

The window is now VALID.

UPDATE MAXIMUM:

    maxLengthOfWindow = max(3, 1)

    maxLengthOfWindow = 3

MOVE RIGHT:

    right = 8

The loop terminates because:

    right == n


FINAL ANSWER:

    3

One of the longest valid substrings is:

    "abc"


8. DRY RUN SUMMARY TABLE
-------------------------------------------------------------------------------

INPUT:

    s = "abcabcbb"

The following table summarizes the important window states.

    Right | Character | Window After Validation | Window Length | Maximum
    ---------------------------------------------------------------------
      0   |     a     |            a            |       1       |   1
      1   |     b     |           ab            |       2       |   2
      2   |     c     |          abc            |       3       |   3
      3   |     a     |          bca            |       3       |   3
      4   |     b     |          cab            |       3       |   3
      5   |     c     |          abc            |       3       |   3
      6   |     b     |           cb            |       2       |   3
      7   |     b     |            b            |       1       |   3

FINAL ANSWER:

    3


9. WHY DO WE USE AN INNER WHILE LOOP INSTEAD OF IF?
-------------------------------------------------------------------------------

Our implementation contains:

    while (freqMap[s[right]] > 1) {
        freqMap[s[left]]--;
        left++;
        validWindowLength--;
    }

This is one of the most important parts of the solution.

Consider:

    s = "abcb"

Before processing the final 'b', our current window is:

    "abc"

Now we add another 'b':

    "abcb"

The frequency distribution becomes:

    a -> 1
    b -> 2
    c -> 1

The window is invalid.

We must remove characters from the left.

First, we remove 'a':

    Window = "bcb"

But 'b' still appears twice.

Therefore, removing only one character is not sufficient.

We must remove another character:

    Window = "cb"

Now the duplicate is gone.

This demonstrates why we need a WHILE loop.

An IF statement would perform only one removal and might leave
the window invalid.

GENERAL RULE:

    When shrinking a variable-size sliding window, use a while loop
    whenever multiple removals may be required to restore validity.


10. WHY DO WE CHECK freqMap[s[right]] > 1?
-------------------------------------------------------------------------------

We just inserted:

    s[right]

into the frequency map.

Before inserting it, the previous window was valid.

Therefore, any newly introduced duplicate must involve
the character we just inserted.

This allows us to check only:

    freqMap[s[right]]

rather than scanning the entire frequency map for duplicates.

For example:

    Previous window = "abc"

    Add 'a'.

    New window = "abca"

    Frequency:

        a -> 2

We immediately know that the window is invalid.

After removing characters from the left until the frequency of
the newly inserted character becomes one, the window is valid again.

This is an important optimization.

We avoid checking every character in the map after each insertion.


11. WHY DO WE UPDATE THE MAXIMUM AFTER SHRINKING?
-------------------------------------------------------------------------------

Our implementation contains:

    maxLengthOfWindow = max(maxLengthOfWindow, validWindowLength);

This line is placed AFTER the inner while loop.

Why?

Because the inner loop restores the validity of the current window.

We only want to calculate the maximum length of valid substrings.

Consider:

    Current window = "abca"

    Length = 4

However, this window is invalid because 'a' appears twice.

We cannot update our answer using length 4.

After shrinking:

    Current window = "bca"

    Length = 3

Now the window is valid.

Therefore, updating the answer after shrinking ensures that
we only consider valid windows.


12. UNDERSTANDING THE WINDOW LENGTH
-------------------------------------------------------------------------------

A window from index left to index right has length:

    right - left + 1

Our implementation maintains this length using a separate variable:

    int validWindowLength = 0;

Whenever we expand:

    validWindowLength++;

Whenever we shrink:

    validWindowLength--;

This keeps the current window length synchronized with
the two pointers.

For example:

    left = 2
    right = 5

The window length is:

    5 - 2 + 1 = 4

The separate variable is not strictly necessary.

We could calculate:

    int currentLength = right - left + 1;

However, maintaining validWindowLength makes the changes explicit
and matches the way we reasoned about the problem.

IMPORTANT INVARIANT:

    After the inner while loop completes:

        validWindowLength == right - left + 1

And the window contains no repeating characters.


13. WHY THE ALGORITHM DOES NOT MISS THE OPTIMAL SUBSTRING
-------------------------------------------------------------------------------

This is an important interview-level question.

Suppose we are processing the string from left to right.

The right pointer expands the window one character at a time.

Whenever a duplicate appears, the left pointer moves forward
until the window becomes valid.

Why is this sufficient?

Because once a window becomes invalid due to a duplicate,
we cannot keep the same left boundary and include more characters
while maintaining validity.

We must remove enough characters from the left.

The algorithm always maintains the earliest possible left boundary
for the current right boundary that produces a valid window.

This is why it can examine the longest valid window ending at each
right position.

By updating the global maximum at every right position, we eventually
find the longest valid substring in the entire string.

The key property is that expanding the right boundary never requires
the left boundary to move backward.

Both pointers move only forward.


14. IMPORTANT EDGE CASES
-------------------------------------------------------------------------------

CASE 1: EMPTY STRING

    s = ""

Expected output:

    0

Handled by:

    if (s.empty()) {
        return 0;
    }


CASE 2: SINGLE CHARACTER

    s = "a"

Expected output:

    1

The only character forms a valid substring.


CASE 3: ALL CHARACTERS ARE UNIQUE

    s = "abcdef"

Expected output:

    6

The entire string is valid.


CASE 4: ALL CHARACTERS ARE IDENTICAL

    s = "aaaaaa"

Expected output:

    1

The window repeatedly shrinks until only one character remains.


CASE 5: DUPLICATE AT THE END

    s = "abcdeaf"

Expected output:

    6

The algorithm must correctly shrink the window when the final
portion introduces a duplicate.


CASE 6: REPEATED CHARACTERS REQUIRE MULTIPLE SHRINK OPERATIONS

    s = "abcb"

Expected output:

    3

When the final 'b' is inserted, the algorithm must remove
both 'a' and the previous 'b' before the window becomes valid.


CASE 7: REPEATING PATTERN

    s = "pwwkew"

Expected output:

    3

The algorithm correctly handles duplicates that occur at different
positions throughout the string.


15. TIME COMPLEXITY ANALYSIS
-------------------------------------------------------------------------------

Let:

    n = length of the input string.

At first glance, our implementation contains nested loops:

    while (right < n) {

        while (freqMap[s[right]] > 1) {

            left++;
        }

        right++;
    }

We might think the complexity is O(n^2).

However, that is NOT correct.

We need to understand the amortized behavior of the two pointers.


A. RIGHT POINTER

The right pointer starts at zero.

It moves forward exactly once for every character.

It never moves backward.

Therefore, it moves at most n times.

Total work:

    O(n)


B. LEFT POINTER

The left pointer also starts at zero.

It moves forward whenever the window needs to shrink.

It never moves backward.

Even though the inner loop can execute multiple times during
a single outer-loop iteration, the total number of left-pointer
increments across the entire algorithm cannot exceed n.

Why?

Because there are only n positions in the string, and left
never revisits an earlier position.

Total work:

    O(n)


C. HASH MAP OPERATIONS

For every character, we perform frequency updates and lookups.

Average unordered_map operations take:

    O(1)

The total number of such operations is proportional to n.

Therefore:

    O(n)


D. TOTAL TIME COMPLEXITY

    O(n) + O(n) + O(n)

    FINAL TIME COMPLEXITY = O(n) AVERAGE


IMPORTANT:

Nested loops do not automatically mean O(n^2).

When both pointers only move forward and each can move at most n times,
the overall complexity is linear.


16. SPACE COMPLEXITY ANALYSIS
-------------------------------------------------------------------------------

We use:

    unordered_map<char, int> freqMap;

The map stores characters currently present in the window.

The maximum number of distinct characters cannot exceed
the number of characters in the input string.

Therefore, the map can contain at most O(n) entries.

The other variables:

    n
    left
    right
    validWindowLength
    maxLengthOfWindow

require constant space.

Therefore:

    FINAL AUXILIARY SPACE COMPLEXITY = O(n)

MORE PRECISELY:

The map stores at most the number of distinct characters in the
current window.

If the input alphabet is fixed and finite, such as ASCII characters,
the map's theoretical maximum number of distinct keys is bounded
by that alphabet size.

For a general character set, O(n) is the safe input-dependent bound.

The unordered_map also has average O(1) lookup and update operations.


17. WHY THIS IS BETTER THAN BRUTE FORCE
-------------------------------------------------------------------------------

A brute-force approach could generate every possible substring
and check whether it contains duplicate characters.

There are O(n^2) possible substrings.

If each substring is checked independently, the total complexity
can become O(n^3).

Even with optimized duplicate checking, a straightforward
enumeration can still take O(n^2) time.

Our sliding-window approach avoids repeatedly processing
the same characters.

Instead:

    1. Right expands the window.
    2. Frequency map detects duplicates.
    3. Left removes characters until validity is restored.
    4. We update the maximum valid length.

Each pointer moves at most n times.

Therefore, we achieve O(n) average time.


18. REUSABLE VARIABLE-SIZE SLIDING WINDOW PATTERN
-------------------------------------------------------------------------------

This problem teaches one of the most important sliding-window templates.

GENERAL STRUCTURE:

    Initialize left and right.

    While right is within the input:

        Add the incoming element to the window.

        While the window is invalid:

            Remove the outgoing element.

            Move left forward.

        Update the answer using the valid window.

        Move right forward.

FOR THIS PROBLEM:

    WINDOW CONDITION:

        Every character must have frequency <= 1.

    EXPAND:

        Add s[right].

    INVALID CONDITION:

        freqMap[s[right]] > 1

    SHRINK:

        Remove s[left].

    ANSWER:

        Maximum valid window length.

This template can be adapted to many other problems.


19. COMPARISON WITH OTHER SLIDING WINDOW PROBLEMS
-------------------------------------------------------------------------------

A. FIXED-SIZE SLIDING WINDOW

Example:

    LeetCode 567 - Permutation in String

The required window size is known in advance.

We maintain a fixed-length window and update frequencies
as the window moves.

B. VARIABLE-SIZE SLIDING WINDOW

Example:

    LeetCode 3 - Longest Substring Without Repeating Characters

The required window size is unknown.

We expand the window and shrink it whenever the condition
becomes invalid.

IMPORTANT DIFFERENCE:

    Fixed-size window:

        Window length remains constant.

    Variable-size window:

        Window length changes according to the validity condition.


20. INTERVIEW QUESTIONS AND ANSWERS
-------------------------------------------------------------------------------

Q1. Why do we use sliding window?

ANSWER:

Because we need to find the longest contiguous substring satisfying
a condition, and sliding window allows us to maintain a valid
contiguous range efficiently.


Q2. Why do we use a variable-size window?

ANSWER:

Because the length of the longest valid substring is not known.
We expand the window when possible and shrink it when a duplicate
character makes it invalid.


Q3. Why use unordered_map?

ANSWER:

It allows us to maintain the frequency of each character inside
the current window with average O(1) updates and lookups.


Q4. Why do we increment the frequency before checking validity?

ANSWER:

Because we first include the new character in the window.
We then determine whether adding it introduced a duplicate.


Q5. Why do we use a while loop to shrink the window?

ANSWER:

Because removing only one character may not eliminate all duplicates.
We continue shrinking until the window becomes valid.


Q6. Why do we check only freqMap[s[right]]?

ANSWER:

The previous window was valid. The newly inserted character is the
only character whose addition can introduce a new duplicate.
Therefore, checking its frequency is sufficient.


Q7. Why do we update the answer after shrinking?

ANSWER:

Because the window must be valid before its length can be considered
for the maximum.


Q8. Why isn't the complexity O(n^2) despite nested loops?

ANSWER:

Both pointers move only forward. The right pointer advances at most n
times, and the left pointer also advances at most n times.
Therefore, the total number of pointer movements is O(n).


Q9. What is the time complexity?

ANSWER:

O(n) average time.


Q10. What is the space complexity?

ANSWER:

O(n) in the general input-dependent analysis, because the frequency
map may contain up to O(n) distinct characters.


21. FINAL COMPLEXITY SUMMARY
-------------------------------------------------------------------------------

PROBLEM:

    LeetCode 3 - Longest Substring Without Repeating Characters

APPROACH:

    Variable-Size Sliding Window + Frequency Hashing

DATA STRUCTURE:

    unordered_map<char, int>

POINTERS:

    left  -> Starting boundary of the current window
    right -> Ending boundary of the current window

WINDOW CONDITION:

    No character can have a frequency greater than 1.

EXPANSION:

    freqMap[s[right]]++

SHRINKING CONDITION:

    freqMap[s[right]] > 1

SHRINKING OPERATION:

    freqMap[s[left]]--
    left++

ANSWER UPDATE:

    max(maxLengthOfWindow, validWindowLength)

TIME COMPLEXITY:

    O(n) average

SPACE COMPLEXITY:

    O(n) general input-dependent bound


22. FINAL C++ IMPLEMENTATION
-------------------------------------------------------------------------------
*/

class Solution {
public:
    int lengthOfLongestSubstring(string s) {

        // An empty string contains no valid substring.
        if (s.empty()) {
            return 0;
        }

        // Stores the frequency of characters in the current window.
        unordered_map<char, int> freqMap;

        int n = s.length();

        // Boundaries of the variable-size sliding window.
        int left = 0;
        int right = 0;

        // Length of the current valid window.
        int validWindowLength = 0;

        // Maximum valid window length found so far.
        int maxLengthOfWindow = 1;

        while (right < n) {

            // Expand the window by including the current character.
            freqMap[s[right]]++;
            validWindowLength++;

            // Shrink the window while the newly added character
            // has a frequency greater than one.
            while (freqMap[s[right]] > 1) {

                // Remove the character at the left boundary.
                freqMap[s[left]]--;

                // Move the left boundary forward.
                left++;

                // Update the current window length.
                validWindowLength--;
            }

            // The window is valid now, so update the maximum length.
            maxLengthOfWindow = max(
                maxLengthOfWindow,
                validWindowLength
            );

            // Move the right boundary forward.
            right++;
        }

        return maxLengthOfWindow;
    }
};


/*
===============================================================================
23. FINAL PERSONAL REVISION CHECKLIST
===============================================================================

Before solving this problem again without looking at the solution,
make sure you can independently explain:

[ ] What makes a substring valid in this problem?
[ ] Why is variable-size sliding window appropriate?
[ ] What do left and right represent?
[ ] Why do we maintain a frequency map?
[ ] Why do we increment the frequency before checking validity?
[ ] Why do we check freqMap[s[right]] > 1?
[ ] Why is an inner while loop necessary?
[ ] Why do we shrink from the left?
[ ] Why do we update the maximum after restoring validity?
[ ] Why is the overall time complexity O(n), not O(n^2)?
[ ] Why is the general auxiliary space complexity O(n)?


MOST IMPORTANT TAKEAWAYS:

    1. Expand the window by moving right.

    2. Detect invalidity using the frequency map.

    3. Shrink from the left until the window becomes valid.

    4. Update the answer only after the window is valid.

    5. Both pointers move only forward, giving linear time.


===============================================================================
END OF REVISION DOCUMENT
===============================================================================
*/
