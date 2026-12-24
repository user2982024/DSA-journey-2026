/*
    ============================================================
                    LEETCODE #242 - VALID ANAGRAM
    ============================================================

    PROBLEM STATEMENT:

    Given two strings s and t, return true if t is an anagram
    of s, and false otherwise.

    An anagram is a word or phrase formed by rearranging the
    letters of another word or phrase, using all the original
    letters exactly once.

    In simple words:

    Two strings are anagrams if:
    1. They contain exactly the same characters.
    2. Each character appears the same number of times.
    3. The order of characters does not matter.

    EXAMPLES:

    Example 1:
    Input:  s = "anagram", t = "nagaram"
    Output: true

    Explanation:
    Both strings contain:
    a -> 3 times
    n -> 1 time
    g -> 1 time
    r -> 1 time
    m -> 1 time

    Their character frequencies are identical, so they
    are anagrams.

    Example 2:
    Input:  s = "rat", t = "car"
    Output: false

    Explanation:
    The first string contains 't', while the second contains
    'c'. Their character frequencies are different.

    Example 3:
    Input:  s = "a", t = "ab"
    Output: false

    Explanation:
    Their lengths are different, so they cannot be anagrams.


    ============================================================
                    APPROACH: FREQUENCY MAP
    ============================================================

    We use an unordered_map<char, int> to store the frequency
    (number of occurrences) of each character in string s.

    An unordered_map stores data in key-value pairs.

    In our solution:
        Key   -> Character
        Value -> Frequency of that character

    For example:

        s = "aabbc"

        Frequency map:

        Character       Frequency
            a               2
            b               2
            c               1

    We then traverse string t and decrease the frequency of
    each character found in the map.

    If a character from t does not exist in the map, the
    strings cannot be anagrams, so we return false.

    Finally, we check whether all frequencies have become zero.

    If every frequency is zero, both strings contain exactly
    the same characters with exactly the same occurrences.


    ============================================================
                    STEP-BY-STEP EXPLANATION
    ============================================================

    STEP 1: CREATE THE FREQUENCY MAP

        unordered_map<char, int> freqMap;

    We create an unordered_map named freqMap.

    It stores each character as a key and its frequency as
    the corresponding value.

    Initially, the map is empty.


    STEP 2: STORE THE LENGTHS OF BOTH STRINGS

        int m = s.length();
        int n = t.length();

    We store the lengths of strings s and t.

    This allows us to compare their lengths and use them as
    loop boundaries.


    STEP 3: CHECK WHETHER THE LENGTHS ARE EQUAL

        if (m != n) {
            return false;
        }

    Two anagrams must contain exactly the same number of
    characters.

    If their lengths are different, they cannot be anagrams.

    Therefore, we immediately return false.

    This is an early optimization because there is no need
    to build a frequency map when the lengths are different.


    STEP 4: COUNT THE CHARACTERS OF STRING S

        for (int i = 0; i < m; i++) {
            freqMap[s[i]]++;
        }

    We traverse string s using a for loop.

    For every character:
        - We access the character using s[i].
        - We use it as a key in the frequency map.
        - We increase its frequency by one.

    IMPORTANT:

    The expression:

        freqMap[s[i]]++;

    automatically creates the key if it does not already
    exist.

    For a newly inserted key, its integer value is
    value-initialized to zero before the increment.

    Example:

        s = "aabbc"

        After processing each character:

        Character       Map after processing
            a           a:1
            a           a:2
            b           a:2, b:1
            b           a:2, b:2
            c           a:2, b:2, c:1

    Final frequency map:

        a -> 2
        b -> 2
        c -> 1


    STEP 5: TRAVERSE STRING T AND DECREASE FREQUENCIES

        for (int j = 0; j < n; j++) {

            if (freqMap.find(t[j]) != freqMap.end()) {
                freqMap[t[j]]--;
            }

            else {
                return false;
            }
        }

    We now traverse string t.

    For every character in t, we check whether it exists
    in our frequency map.

    UNDERSTANDING find():

        freqMap.find(t[j])

    The find() function searches for the given key.

    If the key exists:
        It returns an iterator pointing to that key.

    If the key does not exist:
        It returns freqMap.end().

    Therefore:

        freqMap.find(t[j]) != freqMap.end()

    means that the character exists in the map.

    If the character exists:
        We decrease its frequency by one.

        freqMap[t[j]]--;

    If the character does not exist:
        We immediately return false.

    WHY DO WE DECREASE THE FREQUENCY?

    We already counted all characters in string s.

    Now, every character in string t consumes one occurrence
    from the frequency available in the map.

    If both strings contain exactly the same characters
    with the same frequencies, every frequency will
    eventually become zero.

    IMPORTANT:

    A frequency can temporarily become negative.

    For example, if a character appears more times in t
    than in s, its frequency will become negative.

    We do not need to return false immediately when this
    happens because our final frequency check will detect it.


    STEP 6: CHECK WHETHER ALL FREQUENCIES ARE ZERO

        for (auto it = freqMap.begin(); it != freqMap.end(); it++) {

            if (it->second != 0) {
                return false;
            }
        }

    After processing both strings, we traverse the map.

    Here:

        it

    is an iterator pointing to an element of the map.

        it->first

    represents the character (key).

        it->second

    represents the frequency (value).

    We check whether every frequency is zero.

    If any frequency is not zero, the strings are not
    anagrams, so we return false.

    If all frequencies are zero, the strings are anagrams.


    STEP 7: RETURN TRUE

        return true;

    If:
        - Both strings have equal lengths.
        - Every character in t exists in the frequency map.
        - Every final frequency is zero.

    Then both strings contain exactly the same characters
    with exactly the same frequencies.

    Therefore, we return true.


    ============================================================
                            DRY RUN
    ============================================================

    INPUT:

        s = "anagram"
        t = "nagaram"

    STEP 1: CHECK LENGTHS

        m = 7
        n = 7

        Both lengths are equal.

        Continue processing.


    STEP 2: BUILD THE FREQUENCY MAP USING STRING S

        s = "anagram"

        Character-by-character processing:

        i = 0 -> 'a' -> a:1
        i = 1 -> 'n' -> a:1, n:1
        i = 2 -> 'a' -> a:2, n:1
        i = 3 -> 'g' -> a:2, n:1, g:1
        i = 4 -> 'r' -> a:2, n:1, g:1, r:1
        i = 5 -> 'a' -> a:3, n:1, g:1, r:1
        i = 6 -> 'm' -> a:3, n:1, g:1, r:1, m:1

        Final map:

        a -> 3
        n -> 1
        g -> 1
        r -> 1
        m -> 1


    STEP 3: PROCESS STRING T

        t = "nagaram"

        We decrease the frequency of each character.

        j = 0 -> 'n' -> n:0
        j = 1 -> 'a' -> a:2
        j = 2 -> 'g' -> g:0
        j = 3 -> 'a' -> a:1
        j = 4 -> 'r' -> r:0
        j = 5 -> 'a' -> a:0
        j = 6 -> 'm' -> m:0

        Final map:

        a -> 0
        n -> 0
        g -> 0
        r -> 0
        m -> 0


    STEP 4: VERIFY ALL FREQUENCIES

        We traverse the map.

        a -> 0
        n -> 0
        g -> 0
        r -> 0
        m -> 0

        Every frequency is zero.

        Therefore:

        return true;


    ============================================================
                    DRY RUN: INVALID ANAGRAM
    ============================================================

    INPUT:

        s = "aab"
        t = "abb"

    STEP 1: BUILD FREQUENCY MAP

        a -> 2
        b -> 1

    STEP 2: PROCESS STRING T

        First character: 'a'

        a -> 1
        b -> 1

        Second character: 'b'

        a -> 1
        b -> 0

        Third character: 'b'

        a -> 1
        b -> -1

    STEP 3: CHECK FREQUENCIES

        a -> 1
        b -> -1

        The frequencies are not all zero.

        Therefore:

        return false;

    This demonstrates why the final frequency check is
    necessary.


    ============================================================
                        EDGE CASES
    ============================================================

    1. DIFFERENT STRING LENGTHS

        s = "abc"
        t = "abcd"

        Result: false

        The length check handles this immediately.


    2. BOTH STRINGS ARE EMPTY

        s = ""
        t = ""

        Result: true

        Both strings have length zero.

        Both loops are skipped, the map remains empty, and
        the final check also completes without finding
        a non-zero frequency.

        Therefore, true is returned.


    3. BOTH STRINGS CONTAIN ONE CHARACTER

        s = "a"
        t = "a"

        Result: true

        The frequency increases to one and then decreases
        to zero.


    4. SAME CHARACTERS IN DIFFERENT ORDER

        s = "listen"
        t = "silent"

        Result: true

        Character order does not matter because we compare
        frequencies rather than positions.


    5. DIFFERENT CHARACTERS

        s = "abc"
        t = "abd"

        Result: false

        The character 'd' does not exist in the frequency map.


    6. SAME CHARACTERS BUT DIFFERENT FREQUENCIES

        s = "aab"
        t = "abb"

        Result: false

        The final frequencies are not all zero.


    7. REPEATED CHARACTERS

        s = "aaaa"
        t = "aaaa"

        Result: true

        The map correctly tracks repeated occurrences.


    ============================================================
                    TIME COMPLEXITY ANALYSIS
    ============================================================

    Let n represent the length of each string after the
    initial length check.

    STEP 1: BUILD THE FREQUENCY MAP

        for (int i = 0; i < m; i++) {
            freqMap[s[i]]++;
        }

    We process every character of string s once.

    unordered_map insertion and access take O(1) average
    time.

    Total average time: O(n)


    STEP 2: PROCESS STRING T

        for (int j = 0; j < n; j++) {
            ...
        }

    We process every character of string t once.

    unordered_map lookup and update take O(1) average time.

    Total average time: O(n)


    STEP 3: CHECK THE FREQUENCY MAP

        for (auto it = freqMap.begin();
             it != freqMap.end(); it++) {
            ...
        }

    We traverse the distinct characters stored in the map.

    If k represents the number of distinct characters,
    this step takes O(k).

    Since k cannot be greater than n:

        O(k) <= O(n)


    OVERALL TIME COMPLEXITY:

        O(n) + O(n) + O(k)

        O(n + k)

        Therefore, average-case time complexity is:

        O(n)


    IMPORTANT NOTE:

    unordered_map operations have O(1) average-case
    complexity, but individual operations can take O(n)
    in the worst case due to hash collisions.

    Therefore, O(n) is the expected average-case
    complexity for this solution.


    ============================================================
                    SPACE COMPLEXITY ANALYSIS
    ============================================================

    We use:

        unordered_map<char, int> freqMap;

    The map stores only distinct characters from string s.

    If k is the number of distinct characters:

        Space complexity = O(k)

    For this problem, the constraints specify lowercase
    English letters.

    Therefore, there can be at most 26 distinct characters.

        k <= 26

    Since 26 is a constant:

        O(26) = O(1)

    FINAL SPACE COMPLEXITY:

        O(1) auxiliary space.

    The frequency map requires constant space because the
    character set is fixed and limited to 26 lowercase letters.


    ============================================================
                    WHY USE A FREQUENCY MAP?
    ============================================================

    A frequency map is useful when we need to count how many
    times different elements appear.

    It is especially useful for problems involving:

        - Anagrams
        - Character frequencies
        - Duplicate detection
        - Counting occurrences
        - Comparing two collections of elements

    Instead of sorting both strings and comparing them,
    we directly count and compare character frequencies.

    This gives us an average O(n) solution.


    ============================================================
                    ALTERNATIVE OPTIMIZATION
    ============================================================

    Because the problem specifies lowercase English letters,
    we can also use a fixed-size integer array of length 26.

    For example:

        int freq[26] = {0};

    We can count a character using:

        freq[s[i] - 'a']++;

    And decrease its frequency using:

        freq[t[i] - 'a']--;

    Finally, we check whether every array element is zero.

    This approach also takes:

        Time:  O(n)
        Space: O(1)

    WHY DOES s[i] - 'a' WORK?

    Characters have integer character codes.

    For lowercase English letters:

        'a' - 'a' = 0
        'b' - 'a' = 1
        'c' - 'a' = 2
        ...
        'z' - 'a' = 25

    Therefore, every lowercase English letter maps to
    an index between 0 and 25.

    However, our unordered_map approach is also correct
    and demonstrates useful knowledge of hash maps.


    ============================================================
                    INTERVIEW EXPLANATION
    ============================================================

    If an interviewer asks:

    "Explain your approach."

    You can say:

    "First, I compare the lengths of both strings. If their
    lengths are different, they cannot be anagrams, so I
    return false immediately.

    Otherwise, I use an unordered_map to count the frequency
    of every character in the first string.

    Then I traverse the second string and decrease the
    corresponding character frequency.

    If a character does not exist in the map, I return false.

    Finally, I check whether all the frequencies are zero.
    If they are, both strings contain exactly the same
    characters with the same frequencies, so I return true.

    The average time complexity is O(n), and the auxiliary
    space complexity is O(1) because the problem restricts
    the input to lowercase English letters."


    ============================================================
                    IMPORTANT TAKEAWAYS
    ============================================================

    1. Always check whether string lengths are equal when
       solving an anagram problem.

    2. unordered_map stores key-value pairs.

    3. The map key represents a character, and the map value
       represents its frequency.

    4. map[key]++ increases the frequency of a character.

    5. find(key) checks whether a key exists in the map.

    6. end() represents the position after the last element
       and is returned by find() when a key is not found.

    7. map[key]-- decreases the frequency of a character.

    8. A final frequency check ensures that both strings
       contain exactly the same number of each character.

    9. Character order does not matter in an anagram.

    10. unordered_map operations have O(1) average-case
        complexity.

    11. A fixed-size array can be more efficient when the
        character set is known and limited.

    12. Frequency counting is a fundamental technique for
        solving string and hashing problems.


    ============================================================
                        FINAL SOLUTION
    ============================================================
*/

#include <string>
#include <unordered_map>
using namespace std;

class Solution {
public:
    bool isAnagram(string s, string t) {
        unordered_map<char, int> freqMap;
        int m = s.length();
        int n = t.length();

        if (m != n) {
            return false;
        }

        for (int i = 0; i < m; i++) {
            freqMap[s[i]]++;
        }

        for (int j = 0; j < n; j++) {
            if (freqMap.find(t[j]) != freqMap.end()) {
                freqMap[t[j]]--;
            }
            else {
                return false;
            }
        }

        for (auto it = freqMap.begin(); it != freqMap.end(); it++) {
            if (it->second != 0) {
                return false;
            }
        }

        return true;
    }
};