/*
============================================================
          LEETCODE 1768 - MERGE STRINGS ALTERNATELY
============================================================

Topic: Strings
Technique: Two Pointers / String Traversal
Difficulty: Easy
Language: C++


------------------------------------------------------------
1. PROBLEM STATEMENT
------------------------------------------------------------

You are given two strings, word1 and word2.

Merge the strings by adding letters in alternating order,
starting with word1.

If one string is longer than the other, append the
remaining letters of the longer string to the end
of the merged string.

Return the merged string.


EXAMPLE 1:

Input:
word1 = "abc"
word2 = "pqr"

Output:
"apbqcr"

Explanation:

Take one character from word1, then one from word2.

word1: a b c
word2: p q r

Merged:

a + p + b + q + c + r

Result:

"apbqcr"


EXAMPLE 2:

Input:
word1 = "ab"
word2 = "pqrs"

Output:
"apbqrs"

Explanation:

First, merge the characters alternately:

a + p + b + q

After word1 is exhausted, append the remaining
characters of word2:

r + s

Final result:

"apbqrs"


EXAMPLE 3:

Input:
word1 = "abcd"
word2 = "pq"

Output:
"apbqcd"

Explanation:

First, merge the available characters alternately:

a + p + b + q

After word2 is exhausted, append the remaining
characters of word1:

c + d

Final result:

"apbqcd"


------------------------------------------------------------
2. UNDERSTANDING THE PROBLEM
------------------------------------------------------------

We need to merge two strings by taking one character
from word1 followed by one character from word2.

We continue this process until at least one string
has been completely traversed.

However, both strings may not have the same length.

Therefore, after the alternating process finishes,
we must append the remaining characters of the longer
string to the answer.

IMPORTANT OBSERVATION:

We cannot assume that both strings have equal lengths.

We need to handle three situations:

1. Both strings have characters available.
2. word1 has remaining characters.
3. word2 has remaining characters.


------------------------------------------------------------
3. APPROACH: TWO POINTERS
------------------------------------------------------------

We use two pointers:

1. i:
   Traverses word1.

2. j:
   Traverses word2.

We also use:

3. ans:
   Stores the merged string.

4. m:
   Stores the length of word1.

5. n:
   Stores the length of word2.


ALGORITHM:

STEP 1:

Create an empty string named ans.

STEP 2:

Calculate the lengths of both strings.

    int m = word1.length();
    int n = word2.length();

STEP 3:

Initialize both pointers:

    int i = 0;
    int j = 0;

STEP 4:

Use a while loop with the condition:

    while (i < m && j < n)

This ensures that both strings still have characters
available.

Inside this loop:

    ans.push_back(word1[i]);
    ans.push_back(word2[j]);

Then increment both pointers.

    i++;
    j++;

STEP 5:

After the first loop terminates, at least one string
has been completely traversed.

Use a second while loop:

    while (i < m)

Append any remaining characters from word1.

STEP 6:

Use a third while loop:

    while (j < n)

Append any remaining characters from word2.

STEP 7:

Return ans.


------------------------------------------------------------
4. COMPLETE DRY RUN
------------------------------------------------------------

Consider:

word1 = "abc"
word2 = "pqrs"


INITIAL VALUES:

ans = ""

m = 3
n = 4

i = 0
j = 0


FIRST WHILE LOOP:

Condition:

i < m && j < n


ITERATION 1:

i = 0
j = 0

word1[i] = 'a'
word2[j] = 'p'

Append both characters:

ans = "ap"

Increment:

i = 1
j = 1


ITERATION 2:

i = 1
j = 1

word1[i] = 'b'
word2[j] = 'q'

Append both characters:

ans = "apbq"

Increment:

i = 2
j = 2


ITERATION 3:

i = 2
j = 2

word1[i] = 'c'
word2[j] = 'r'

Append both characters:

ans = "apbqcr"

Increment:

i = 3
j = 3


FIRST LOOP TERMINATION:

Condition:

i < m && j < n

3 < 3 && 3 < 4

FALSE

The first loop terminates because word1 has been
completely traversed.


SECOND WHILE LOOP:

Condition:

i < m

3 < 3 = FALSE

No remaining characters in word1.


THIRD WHILE LOOP:

Condition:

j < n

3 < 4 = TRUE

word2[j] = 's'

Append:

ans = "apbqcrs"

Increment:

j = 4


THIRD LOOP TERMINATION:

4 < 4 = FALSE


FINAL OUTPUT:

"apbqcrs"


------------------------------------------------------------
5. DRY RUN TABLE
------------------------------------------------------------

Input:

word1 = "abc"
word2 = "pqrs"


------------------------------------------------------------
| Step | i | j | Operation          | ans        |
------------------------------------------------------------
|  1   | 0 | 0 | Append 'a' and 'p' | "ap"       |
|  2   | 1 | 1 | Append 'b' and 'q' | "apbq"     |
|  3   | 2 | 2 | Append 'c' and 'r' | "apbqcr"   |
|  4   | 3 | 3 | word1 exhausted    | "apbqcr"   |
|  5   | 3 | 3 | Append remaining s | "apbqcrs" |
------------------------------------------------------------


------------------------------------------------------------
6. LINE-BY-LINE CODE EXPLANATION
------------------------------------------------------------

1. string ans = "";

   Creates an empty string to store the final merged result.

2. int m = word1.length();

   Stores the length of word1.

3. int n = word2.length();

   Stores the length of word2.

4. int i = 0;
   int j = 0;

   Initializes two pointers.

   i traverses word1.
   j traverses word2.

5. while (i < m && j < n)

   Continues the alternating merging process while
   both strings have characters available.

6. ans.push_back(word1[i]);

   Appends the current character from word1.

7. ans.push_back(word2[j]);

   Appends the current character from word2.

8. i++;
   j++;

   Moves both pointers to their next positions.

9. while (i < m)

   Checks whether word1 contains any remaining characters.

10. ans.push_back(word1[i]);

    Appends the remaining character from word1.

11. while (j < n)

    Checks whether word2 contains any remaining characters.

12. ans.push_back(word2[j]);

    Appends the remaining character from word2.

13. return ans;

    Returns the completed merged string.


------------------------------------------------------------
7. WHY DO WE NEED THREE WHILE LOOPS?
------------------------------------------------------------

FIRST LOOP:

    while (i < m && j < n)

Purpose:

Merge characters alternately while both strings
have characters available.

SECOND LOOP:

    while (i < m)

Purpose:

Append remaining characters from word1, if any.

THIRD LOOP:

    while (j < n)

Purpose:

Append remaining characters from word2, if any.

IMPORTANT:

We need separate loops because either word1 or word2
may be longer.

Only one of the remaining-character loops will normally
execute iterations when the strings have unequal lengths.

If both strings have equal lengths, neither remaining
loop will execute.


------------------------------------------------------------
8. EDGE CASES
------------------------------------------------------------

CASE 1: BOTH STRINGS HAVE EQUAL LENGTHS

Input:

word1 = "abc"
word2 = "xyz"

Output:

"axbycz"

Explanation:

Both strings are completely traversed together.

No remaining characters need to be appended.


CASE 2: FIRST STRING IS SHORTER

Input:

word1 = "ab"
word2 = "pqrs"

Output:

"apbqrs"

Explanation:

After alternating merging, the remaining characters
from word2 are appended.


CASE 3: SECOND STRING IS SHORTER

Input:

word1 = "abcd"
word2 = "pq"

Output:

"apbqcd"

Explanation:

After alternating merging, the remaining characters
from word1 are appended.


CASE 4: BOTH STRINGS CONTAIN ONE CHARACTER

Input:

word1 = "a"
word2 = "b"

Output:

"ab"


CASE 5: ONE STRING IS EMPTY

Input:

word1 = ""
word2 = "abc"

Output:

"abc"

Explanation:

The first while loop does not execute because i < m
is false.

The remaining-character loop for word2 appends
all its characters.


CASE 6: BOTH STRINGS ARE EMPTY

Input:

word1 = ""
word2 = ""

Output:

""

Explanation:

All loops are skipped and an empty string is returned.


CASE 7: REPEATED CHARACTERS

Input:

word1 = "aaa"
word2 = "bbb"

Output:

"ababab"

Repeated characters are handled normally.


------------------------------------------------------------
9. TIME AND SPACE COMPLEXITY ANALYSIS
------------------------------------------------------------

Let:

m = length of word1

n = length of word2


TIME COMPLEXITY: O(m + n)

FIRST LOOP:

The first loop processes characters from both strings
alternately.

Each character is processed at most once.

SECOND LOOP:

Processes any remaining characters of word1.

THIRD LOOP:

Processes any remaining characters of word2.

Together, all loops process exactly m + n characters.

Therefore:

    Time Complexity = O(m + n)


SPACE COMPLEXITY:

The answer string contains all characters from both
input strings.

Its final length is:

    m + n

Therefore, output storage is O(m + n).

Auxiliary working space excluding the output string
is O(1), because we only use a constant number
of variables:

    m, n, i, j

IMPORTANT:

The answer string itself requires O(m + n) storage.

Therefore, total additional storage including the
returned result is O(m + n).


------------------------------------------------------------
10. WHY IS THIS APPROACH EFFICIENT?
------------------------------------------------------------

We process each character exactly once.

We do not repeatedly search for characters or traverse
the strings multiple times.

The two pointers allow us to maintain our current
positions in both strings.

The remaining-character loops ensure that no characters
are missed when the strings have different lengths.

This gives us an optimal linear-time solution.


------------------------------------------------------------
11. INTERVIEW EXPLANATION
------------------------------------------------------------

"I will solve this problem using the two-pointer approach.

First, I will create an empty string named ans to store
the merged result.

Then I will calculate the lengths of both strings and
initialize two pointers, i and j, to zero.

The first pointer will traverse word1, while the second
pointer will traverse word2.

I will use a while loop that continues as long as both
pointers are within their respective string boundaries.

At every iteration, I will append one character from
word1 followed by one character from word2, and then
increment both pointers.

After this loop terminates, at least one string has
been completely traversed.

Therefore, I will use two additional while loops to
append any remaining characters from either string.

Finally, I will return the merged string.

The time complexity is O(m + n), because every character
from both strings is processed exactly once.

The auxiliary working space excluding the output string
is O(1), while the output string requires O(m + n) space."


------------------------------------------------------------
12. IMPORTANT DSA CONCEPTS LEARNED
------------------------------------------------------------

1. TWO POINTERS:

   We use two independent pointers to traverse two
   different strings simultaneously.

2. STRING TRAVERSAL:

   We access individual characters using their indices.

3. WHILE LOOP:

   We use while loops when traversal depends on multiple
   conditions or different stopping points.

4. BOUNDARY CHECKING:

   The conditions i < m and j < n prevent accessing
   characters outside the string boundaries.

5. EDGE CASE HANDLING:

   We handle strings of unequal lengths by appending
   the remaining characters separately.

6. PUSH_BACK():

   Appends a character to the end of a string.


------------------------------------------------------------
13. FINAL TAKEAWAYS
------------------------------------------------------------

Problem:
LeetCode 1768 - Merge Strings Alternately

Topic:
Strings

Technique:
Two Pointers

Data Structure:
String

Pointers:
Two

Loops:
Three while loops

Time Complexity:
O(m + n)

Auxiliary Working Space:
O(1)

Output Storage:
O(m + n)

Character Order:
Preserved

Solution Status:
Accepted


MOST IMPORTANT LESSON:

When traversing two strings simultaneously, use separate
pointers to track their positions.

When one string finishes before the other, process
the remaining characters separately.

============================================================
                    FINAL C++ SOLUTION
============================================================
*/

#include <string>
using namespace std;

class Solution {
public:
    string mergeAlternately(string word1, string word2) {

        string ans = "";

        int m = word1.length();
        int n = word2.length();

        int i = 0;
        int j = 0;

        // Merge characters alternately while both strings
        // have characters available.

        while (i < m && j < n) {

            ans.push_back(word1[i]);

            ans.push_back(word2[j]);

            i++;
            j++;
        }

        // Append remaining characters from word1.

        while (i < m) {

            ans.push_back(word1[i]);

            i++;
        }

        // Append remaining characters from word2.

        while (j < n) {

            ans.push_back(word2[j]);

            j++;
        }

        return ans;
    }
};

/*
============================================================
                    END OF SOLUTION
============================================================
*/