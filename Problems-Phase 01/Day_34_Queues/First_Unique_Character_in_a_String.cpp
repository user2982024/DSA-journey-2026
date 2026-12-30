#include <iostream>
#include <vector>
#include <string>
using namespace std;

/*
====================================================================
       LEETCODE 387 — FIRST UNIQUE CHARACTER IN A STRING
====================================================================

PROBLEM LINK:
https://leetcode.com/problems/first-unique-character-in-a-string/

TOPICS:
- Arrays
- Frequency Counting
- Hashing
- String Processing
- Two-Pass Traversal

DIFFICULTY:
Easy

--------------------------------------------------------------------
1. PROBLEM UNDERSTANDING
--------------------------------------------------------------------

We are given a string s.

We need to find the FIRST character in the string that appears
exactly ONCE.

We must return the INDEX of that character.

If no character appears exactly once, return -1.

IMPORTANT:

A unique character means:

    Its frequency in the entire string is exactly 1.

We are NOT looking for:
- The smallest character alphabetically.
- The first character that is different from its neighbor.
- The first character that has not appeared earlier.

We need the first character, from LEFT TO RIGHT, whose total
frequency in the entire string is exactly one.

--------------------------------------------------------------------
2. UNDERSTANDING THE EXAMPLE
--------------------------------------------------------------------

Example 1:

    s = "leetcode"

Let's count the frequencies:

    l -> 1
    e -> 3
    t -> 1
    c -> 1
    o -> 1
    d -> 1

Now traverse the original string from left to right:

    Index 0: 'l' -> frequency 1

This is the first unique character.

Therefore:

    Output = 0

Notice something important:

We return the INDEX, not the character itself.

Example 2:

    s = "loveleetcode"

Frequency:

    l -> 2
    o -> 2
    v -> 1
    e -> 4
    t -> 1
    c -> 1
    d -> 1

Traverse from left to right:

    Index 0: 'l' -> 2
    Index 1: 'o' -> 2
    Index 2: 'v' -> 1

The first unique character is 'v'.

Therefore:

    Output = 2

Example 3:

    s = "aabb"

Frequency:

    a -> 2
    b -> 2

No character appears exactly once.

Therefore:

    Output = -1

--------------------------------------------------------------------
3. THE MOST IMPORTANT OBSERVATION
--------------------------------------------------------------------

We need to identify the first character whose frequency
is exactly one.

There are two separate things we need to know:

1. HOW MANY TIMES does each character appear?
2. WHERE does the first unique character appear?

These requirements suggest a very simple strategy.

FIRST:

Count the frequency of every character in the string.

SECOND:

Traverse the original string again, from left to right.

For each character:

    If its frequency == 1:

        Return its index.

If we finish the traversal without finding a unique character:

    Return -1.

This is the foundation of your entire solution.

IMPORTANT:

We need TWO passes because we must know the total frequency
of a character before deciding whether it is unique.

--------------------------------------------------------------------
4. WHY DO WE USE A FREQUENCY ARRAY?
--------------------------------------------------------------------

Your code:

    vector<int> freq(26, 0);

This creates an integer array containing 26 zeroes.

Why 26?

Because the problem guarantees that s contains only lowercase
English letters.

There are 26 lowercase characters:

    a, b, c, d, e, f, g, h, i, j, k, l, m,
    n, o, p, q, r, s, t, u, v, w, x, y, z

We can map every character to an array index.

The mapping is:

    'a' - 'a' = 0
    'b' - 'a' = 1
    'c' - 'a' = 2
    'd' - 'a' = 3

    ...

    'z' - 'a' = 25

This allows us to use an ordinary array to store character
frequencies.

For example:

    freq[s[i] - 'a']++;

If:

    s[i] = 'c'

Then:

    'c' - 'a' = 2

So:

    freq[2]++;

This increases the frequency of character 'c'.

The frequency array acts like a lookup table.

We do not need an unordered_map here because the character
set is fixed and small.

--------------------------------------------------------------------
5. WHY IS THE INITIAL FREQUENCY ARRAY FILLED WITH ZEROES?
--------------------------------------------------------------------

Your code:

    vector<int> freq(26, 0);

Initially, no characters have been counted.

Therefore, every frequency must start at zero.

Conceptually:

    Character:  a  b  c  d  e  f ... z
    Frequency:  0  0  0  0  0  0 ... 0

As we traverse the string, we increment the corresponding
frequency.

For example:

    s = "aabc"

After counting:

    a -> 2
    b -> 1
    c -> 1

All other characters:

    0

This frequency array stores all the information we need
to determine which characters are unique.

--------------------------------------------------------------------
6. FIRST PASS — COUNTING CHARACTER FREQUENCIES
--------------------------------------------------------------------

Your code:

    int n = s.length();

    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
    }

Let's break this down.

First:

    int n = s.length();

We store the length of the string.

Now traverse every character:

    for (int i = 0; i < n; i++)

For each position:

    s[i]

We access the character at index i.

Then:

    s[i] - 'a'

Converts the character into its corresponding frequency
array index.

Finally:

    freq[s[i] - 'a']++;

Increments that character's frequency.

Let's take:

    s = "loveleetcode"

The first pass counts all characters.

Final frequency information:

    l -> 2
    o -> 2
    v -> 1
    e -> 4
    t -> 1
    c -> 1
    d -> 1

All other characters have frequency zero.

At this point, we know exactly how many times every character
appears.

But we still have not identified the first unique character.

Why?

Because frequency alone does not tell us the order in which
unique characters appear in the original string.

That is why we need the second pass.

--------------------------------------------------------------------
7. SECOND PASS — FINDING THE FIRST UNIQUE CHARACTER
--------------------------------------------------------------------

Your code:

    for (int i = 0; i < n; i++) {
        if (freq[s[i] - 'a'] == 1) {
            return i;
        }
    }

This is where we identify the answer.

We traverse the ORIGINAL STRING again.

Why the original string?

Because the problem asks for the FIRST unique character.

The frequency array tells us whether a character is unique.

The original string tells us which unique character appears
first.

Let's examine the condition:

    freq[s[i] - 'a'] == 1

This means:

The character at index i appears exactly once in the entire
string.

If this condition is true:

    return i;

We immediately return its index.

Why can we return immediately?

Because we are traversing from left to right.

The first character we encounter with frequency one is
guaranteed to be the first unique character.

There is no need to continue searching.

IMPORTANT:

This is an example of combining two pieces of information:

    FREQUENCY ARRAY:

        Tells us whether a character is unique.

    ORIGINAL STRING:

        Preserves the order in which characters appear.

Both are necessary to solve the problem correctly.

--------------------------------------------------------------------
8. WHY DO WE NEED TWO PASSES?
--------------------------------------------------------------------

This is a very important interview question.

Consider:

    s = "aabbc"

Suppose we try to determine uniqueness while traversing
the string only once.

At index 0:

    Character = 'a'

We have seen it once so far.

Can we declare it unique?

NO!

Because another 'a' might appear later.

At index 1:

    Character = 'a'

Now we know 'a' appears at least twice.

But what about other characters?

We cannot confidently determine whether a character is unique
until we know its TOTAL frequency in the entire string.

That is why the first pass counts everything.

After completing the first pass, we know:

    a -> 2
    b -> 2
    c -> 1

Now the second pass can correctly identify:

    Index 4 -> 'c'

Answer:

    4

The first pass establishes the facts.

The second pass uses those facts to find the answer.

--------------------------------------------------------------------
9. COMPLETE DRY RUN — EXAMPLE 1
--------------------------------------------------------------------

INPUT:

    s = "leetcode"

Length:

    n = 8

Initially:

    freq = [0, 0, 0, ..., 0]

FIRST PASS:

We traverse the string and count frequencies.

    +-------+-----------+-------------------+
    | Index | Character | Frequency Update  |
    +-------+-----------+-------------------+
    | 0     | l         | l = 1             |
    | 1     | e         | e = 1             |
    | 2     | e         | e = 2             |
    | 3     | t         | t = 1             |
    | 4     | c         | c = 1             |
    | 5     | o         | o = 1             |
    | 6     | d         | d = 1             |
    | 7     | e         | e = 3             |
    +-------+-----------+-------------------+

Final frequencies:

    l -> 1
    e -> 3
    t -> 1
    c -> 1
    o -> 1
    d -> 1

SECOND PASS:

Now traverse the original string.

    Index 0:

        s[0] = 'l'

        freq['l' - 'a'] = 1

        Condition is TRUE.

Therefore:

    return 0;

We do not need to examine the remaining characters.

FINAL OUTPUT:

    0

--------------------------------------------------------------------
10. COMPLETE DRY RUN — EXAMPLE 2
--------------------------------------------------------------------

INPUT:

    s = "loveleetcode"

FIRST PASS:

Count every character.

Final frequencies:

    l -> 2
    o -> 2
    v -> 1
    e -> 4
    t -> 1
    c -> 1
    d -> 1

SECOND PASS:

Traverse from left to right.

    Index 0:

        Character = 'l'

        Frequency = 2

        Not unique.

    Index 1:

        Character = 'o'

        Frequency = 2

        Not unique.

    Index 2:

        Character = 'v'

        Frequency = 1

        UNIQUE!

Return:

    2

FINAL OUTPUT:

    2

--------------------------------------------------------------------
11. COMPLETE DRY RUN — EXAMPLE 3
--------------------------------------------------------------------

INPUT:

    s = "aabb"

FIRST PASS:

    Index 0 -> 'a' -> frequency 1
    Index 1 -> 'a' -> frequency 2
    Index 2 -> 'b' -> frequency 1
    Index 3 -> 'b' -> frequency 2

Final frequencies:

    a -> 2
    b -> 2

SECOND PASS:

    Index 0:

        'a' -> frequency 2

        Not unique.

    Index 1:

        'a' -> frequency 2

        Not unique.

    Index 2:

        'b' -> frequency 2

        Not unique.

    Index 3:

        'b' -> frequency 2

        Not unique.

The loop finishes without returning an index.

Therefore:

    return -1;

FINAL OUTPUT:

    -1

--------------------------------------------------------------------
12. WHY DO WE RETURN -1?
--------------------------------------------------------------------

Your code:

    return -1;

This statement executes only if the second loop completes
without finding a character whose frequency equals one.

It indicates:

    NO UNIQUE CHARACTER EXISTS.

Why -1?

Because valid string indices start from zero.

Therefore, -1 is used as a special value to indicate
that no valid index was found.

This is a common convention in programming problems.

--------------------------------------------------------------------
13. WHY IS YOUR SOLUTION OPTIMAL?
--------------------------------------------------------------------

Let's analyze the time complexity.

FIRST PASS:

    for (int i = 0; i < n; i++) {
        freq[s[i] - 'a']++;
    }

We visit each character exactly once.

Time:

    O(n)

SECOND PASS:

    for (int i = 0; i < n; i++) {
        if (freq[s[i] - 'a'] == 1) {
            return i;
        }
    }

In the worst case, we visit every character.

Time:

    O(n)

TOTAL TIME:

    O(n) + O(n)

    O(2n)

Ignoring constant factors:

    O(n)

Therefore:

    TIME COMPLEXITY = O(n)

SPACE COMPLEXITY:

    vector<int> freq(26, 0);

We use exactly 26 integers.

The size does not grow with the input string length.

Therefore:

    SPACE COMPLEXITY = O(1)

This is optimal for the given character constraints.

We must examine the string to know its frequencies, so
linear time is the natural lower bound.

--------------------------------------------------------------------
14. WHY VECTOR IS BETTER THAN UNORDERED_MAP HERE
--------------------------------------------------------------------

You might wonder:

Why not use:

    unordered_map<char, int> freqMap;

That would also work.

But the problem guarantees lowercase English letters.

Therefore, we already know the complete character range.

Using:

    vector<int> freq(26, 0);

gives us:

- Direct indexing.
- Constant-time frequency updates.
- No hashing overhead.
- Fixed auxiliary space.
- Simple implementation.

For this particular problem, a frequency array is the
cleaner choice.

WHEN WOULD UNORDERED_MAP BE USEFUL?

If the character set were not restricted to lowercase English
letters, an unordered_map could be more appropriate.

For example, if we needed to handle a much broader range
of characters, we could store only the characters that
actually appear.

--------------------------------------------------------------------
15. IMPORTANT DISTINCTION — UNIQUE VS FIRST APPEARANCE
--------------------------------------------------------------------

This distinction is essential.

Consider:

    s = "aabccdbe"

Character frequencies:

    a -> 2
    b -> 2
    c -> 2
    d -> 1
    e -> 1

Unique characters:

    d
    e

Which one should we return?

'd' appears first in the original string.

Its index is 4.

Therefore:

    Output = 4

We are not looking for the character whose frequency becomes
one first during counting.

We are looking for the first character from LEFT TO RIGHT
whose FINAL frequency is exactly one.

This is why we must perform the second traversal in the
original string.

--------------------------------------------------------------------
16. ALTERNATIVE APPROACH — USING UNORDERED_MAP
--------------------------------------------------------------------

The same logic can be implemented with an unordered_map.

Example:

    unordered_map<char, int> freqMap;

    for (char ch : s) {
        freqMap[ch]++;
    }

    for (int i = 0; i < s.length(); i++) {
        if (freqMap[s[i]] == 1) {
            return i;
        }
    }

    return -1;

This is also correct.

However:

For this problem, the vector solution is preferable because
the character set is restricted to 26 lowercase letters.

COMPARISON:

    vector<int>:

        Fixed-size frequency array.
        O(1) auxiliary space.
        Direct indexing.

    unordered_map<char, int>:

        Stores character-frequency pairs.
        O(1) expected lookup and update.
        O(k) space for k distinct characters.

Both solutions take O(n) expected time overall.

--------------------------------------------------------------------
17. COULD WE USE A QUEUE?
--------------------------------------------------------------------

Since we are studying queues, this is an interesting
connection.

Yes, we can solve a related first-non-repeating-character
problem using a queue.

The general idea in a streaming version is:

1. Process characters one at a time.
2. Update their frequencies.
3. Add newly encountered characters to a queue.
4. Remove characters from the front while their frequency
   becomes greater than one.
5. The front of the queue represents the first character
   that is currently non-repeating.

However, be careful:

That is a different processing setup.

In this LeetCode problem, we have the entire string available
from the beginning.

The two-pass frequency-array solution is simpler and optimal.

We do not need to force a queue into a problem just because
we are practicing queue-related concepts.

Choosing the right data structure is more important than
using a particular data structure.

--------------------------------------------------------------------
18. EDGE CASES
--------------------------------------------------------------------

CASE 1: ONE CHARACTER

    s = "a"

Frequency:

    a -> 1

Output:

    0

CASE 2: ALL CHARACTERS ARE UNIQUE

    s = "abcd"

Every character has frequency one.

The first character is 'a'.

Output:

    0

CASE 3: NO UNIQUE CHARACTER

    s = "aabbcc"

Every character appears twice.

Output:

    -1

CASE 4: UNIQUE CHARACTER AT THE END

    s = "aabbc"

Frequencies:

    a -> 2
    b -> 2
    c -> 1

Output:

    4

CASE 5: MULTIPLE UNIQUE CHARACTERS

    s = "leetcode"

Unique characters include:

    l, t, c, o, d

The first one is 'l'.

Output:

    0

CASE 6: FIRST CHARACTER IS REPEATED

    s = "aabc"

Frequencies:

    a -> 2
    b -> 1
    c -> 1

The first unique character is 'b'.

Output:

    2

CASE 7: LONG STRING WITH REPEATED CHARACTERS

Even if the string is very large, the frequency array
still contains only 26 elements.

The algorithm remains:

    O(n) time
    O(1) auxiliary space

--------------------------------------------------------------------
19. COMMON MISTAKES TO AVOID
--------------------------------------------------------------------

MISTAKE 1: CHECKING FREQUENCY DURING THE FIRST PASS

A character might appear only once so far but occur again
later.

Always finish counting before checking uniqueness.

MISTAKE 2: RETURNING THE CHARACTER INSTEAD OF ITS INDEX

The problem asks for an index.

Use:

    return i;

Not:

    return s[i];

MISTAKE 3: RETURNING THE LAST UNIQUE CHARACTER

We need the FIRST unique character.

Traverse from left to right and return immediately when
the frequency is one.

MISTAKE 4: USING FREQUENCY GREATER THAN ZERO

A character is unique only when:

    freq[...] == 1

Not:

    freq[...] > 0

MISTAKE 5: FORGETTING THE FINAL -1

If no unique character exists, the function must return -1.

MISTAKE 6: USING THE WRONG CHARACTER MAPPING

For lowercase English letters:

    s[i] - 'a'

maps the character to the range 0 through 25.

This assumes the input constraints are satisfied.

--------------------------------------------------------------------
20. INTERVIEW QUESTIONS AND ANSWERS
--------------------------------------------------------------------

Q1. What is a unique character?

A character whose frequency in the entire string is exactly one.

Q2. Why do we need two passes?

The first pass determines total frequencies.
The second pass finds the first unique character in original order.

Q3. Why do we use a vector of size 26?

Because the input contains only lowercase English letters.

Q4. What does s[i] - 'a' do?

It converts a lowercase English character into an array index
between 0 and 25.

Q5. Why do we traverse the original string in the second pass?

Because the frequency array does not preserve the original
order of characters.

Q6. Why do we return immediately after finding frequency 1?

Because we traverse from left to right, so the first match
is guaranteed to be the required answer.

Q7. What if no unique character exists?

Return -1.

Q8. What is the time complexity?

O(n), because we perform at most two complete traversals.

Q9. What is the auxiliary space complexity?

O(1), because the frequency array always has 26 elements.

Q10. Could unordered_map solve this problem?

Yes, but the fixed-size vector is simpler and more efficient
for the given constraints.

Q11. Can a queue also solve a first-non-repeating-character
problem?

Yes, particularly in streaming scenarios where characters
arrive one at a time.

Q12. Why is this solution considered optimal?

It processes the string in linear time and uses constant
auxiliary space under the given alphabet constraints.

--------------------------------------------------------------------
21. FINAL IMPLEMENTATION — YOUR ORIGINAL SOLUTION
--------------------------------------------------------------------

Your implementation is correct.

I have kept your exact approach and variable names,
adding comments for future revision.

*/

class Solution {
public:
    int firstUniqChar(string s) {

        // Frequency array for lowercase English letters.
        // Indices 0 to 25 represent characters 'a' to 'z'.
        vector<int> freq(26, 0);

        // Store the length of the string.
        int n = s.length();

        // FIRST PASS:
        // Count the total frequency of every character.
        for (int i = 0; i < n; i++) {

            // Convert the current character into an index
            // and increment its frequency.
            freq[s[i] - 'a']++;
        }

        // SECOND PASS:
        // Traverse the original string from left to right.
        for (int i = 0; i < n; i++) {

            // Check whether the current character occurs once.
            if (freq[s[i] - 'a'] == 1) {

                // The first unique character has been found.
                // Return its original index.
                return i;
            }
        }

        // No character occurs exactly once.
        return -1;
    }
};

/*
--------------------------------------------------------------------
22. FINAL COMPLEXITY ANALYSIS
--------------------------------------------------------------------

Let:

    n = s.length()

FIRST PASS:

    O(n)

SECOND PASS:

    O(n) worst case

TOTAL TIME:

    O(n) + O(n)

    O(n)

AUXILIARY SPACE:

    26 integers

    O(1)

--------------------------------------------------------------------
23. REVISION CHECKLIST
--------------------------------------------------------------------

Before considering this problem fully mastered, make sure
you can explain:

[ ] What makes a character unique?

[ ] Why do we need total character frequencies?

[ ] Why is a frequency array of size 26 sufficient?

[ ] How does s[i] - 'a' work?

[ ] Why do we initialize all frequencies to zero?

[ ] What happens in the first traversal?

[ ] Why do we need a second traversal?

[ ] Why must the second traversal preserve original order?

[ ] Why do we check frequency == 1?

[ ] Why do we return the index immediately?

[ ] Why do we return -1 if no unique character exists?

[ ] Why is the time complexity O(n)?

[ ] Why is the auxiliary space complexity O(1)?

[ ] When would unordered_map be more appropriate?

[ ] When might a queue-based approach be useful?

--------------------------------------------------------------------
24. THE BIGGEST TAKEAWAY
--------------------------------------------------------------------

This problem teaches a very reusable frequency-counting pattern:

    FIRST PASS:
        Build a frequency table.

    SECOND PASS:
        Use the frequency table to make decisions
        while preserving the original order.

This pattern is useful in many problems involving:

- First unique character.
- First repeating character.
- Character frequency comparisons.
- Finding elements with particular frequencies.
- Identifying duplicates.
- Frequency-based string processing.

The most important distinction:

    FREQUENCY ARRAY = HOW MANY TIMES?

    ORIGINAL STRING = IN WHAT ORDER?

Combining these two pieces of information gives us
the correct answer.

====================================================================
             ALPHA'S DSA REVISION NOTES — COMPLETE
                LEETCODE 387
====================================================================
*/
