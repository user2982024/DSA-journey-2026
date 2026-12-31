
/*
================================================================================
                       DSA MASTER REVISION DOCUMENT
================================================================================

PROBLEM 02: MATRIX DIAGONAL SUM

PLATFORM: LeetCode
PROBLEM NUMBER: 1572
DIFFICULTY: Easy
TOPIC: Matrices / 2D Arrays
PATTERN: Primary Diagonal + Secondary Diagonal
LANGUAGE: C++

STATUS: SOLVED AND ACCEPTED

ORIGINAL IMPLEMENTATION:
Nested loops with conditional checks for both diagonals.

================================================================================
1. PROBLEM STATEMENT AND UNDERSTANDING
================================================================================

PROBLEM:

Given a square matrix mat, return the sum of the matrix's primary diagonal
and secondary diagonal elements.

IMPORTANT:

If the matrix has an odd number of rows and columns, the central element
belongs to BOTH diagonals.

However, that central element must only be counted ONCE.

The matrix is guaranteed to be square.

EXAMPLE 1:

Input:

    mat = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

Output:

    25

EXPLANATION:

Primary diagonal:

    1 + 5 + 9 = 15

Secondary diagonal:

    3 + 5 + 7 = 15

The central element 5 belongs to both diagonals.

Therefore, we count it only once:

    15 + 15 - 5 = 25

EXAMPLE 2:

Input:

    mat = {
        {1, 1},
        {1, 1}
    };

Output:

    4

There is no shared central element because the matrix has even dimensions.

================================================================================
2. UNDERSTANDING THE MATRIX AND ITS DIAGONALS
================================================================================

Before implementing the solution, we must understand the two diagonals.

Consider a 3 x 3 matrix:

                  COLUMN
               0    1    2

    ROW  0     1    2    3
         1     4    5    6
         2     7    8    9

There are two diagonals:

A. PRIMARY DIAGONAL
B. SECONDARY DIAGONAL

--------------------------------------------------------------------------------
A. PRIMARY DIAGONAL
--------------------------------------------------------------------------------

The primary diagonal starts at the top-left corner and moves towards
the bottom-right corner.

For our matrix, the primary diagonal elements are:

    1, 5, 9

Their indices are:

    mat[0][0]
    mat[1][1]
    mat[2][2]

OBSERVATION:

Notice that the row index and column index are always equal.

    [0][0]
    [1][1]
    [2][2]

Therefore, the mathematical condition for identifying a primary diagonal
element is:

    i == j

Whenever i and j are equal, the current element belongs to the
primary diagonal.

--------------------------------------------------------------------------------
B. SECONDARY DIAGONAL
--------------------------------------------------------------------------------

The secondary diagonal starts at the top-right corner and moves towards
the bottom-left corner.

For our matrix, its elements are:

    3, 5, 7

Their indices are:

    mat[0][2]
    mat[1][1]
    mat[2][0]

OBSERVATION:

Let's add the row and column indices.

    0 + 2 = 2
    1 + 1 = 2
    2 + 0 = 2

For a square matrix of size N, the sum of the row and column indices
of every secondary diagonal element is:

    N - 1

Therefore, the mathematical condition is:

    i + j == N - 1

Since our matrix has N rows:

    i + j == rows - 1

Whenever this condition is satisfied, the current element belongs
to the secondary diagonal.

================================================================================
3. UNDERSTANDING THE TWO DIAGONAL CONDITIONS
================================================================================

Our two important conditions are:

PRIMARY DIAGONAL:

    i == j

SECONDARY DIAGONAL:

    i + j == rows - 1

Let's understand these conditions through different matrix sizes.

--------------------------------------------------------------------------------
CASE 1: 3 x 3 MATRIX (ODD DIMENSIONS)
--------------------------------------------------------------------------------

    1   2   3
    4   5   6
    7   8   9

PRIMARY DIAGONAL:

    [0][0] = 1
    [1][1] = 5
    [2][2] = 9

SECONDARY DIAGONAL:

    [0][2] = 3
    [1][1] = 5
    [2][0] = 7

IMPORTANT OBSERVATION:

The element at:

    mat[1][1] = 5

belongs to BOTH diagonals.

If we independently add both diagonals, we get:

    1 + 5 + 9 + 3 + 5 + 7 = 30

But the correct answer is:

    25

Therefore, the central element must be counted only once.

--------------------------------------------------------------------------------
CASE 2: 4 x 4 MATRIX (EVEN DIMENSIONS)
--------------------------------------------------------------------------------

    1   2   3   4
    5   6   7   8
    9  10  11  12
   13  14  15  16

PRIMARY DIAGONAL:

    1, 6, 11, 16

SECONDARY DIAGONAL:

    4, 7, 10, 13

There is NO shared central element.

Why?

Because an even-sized matrix has no single central cell.

The two diagonals intersect geometrically between the four central
cells, rather than at an actual matrix element.

Therefore, we add all eight diagonal elements.

    Sum = 1 + 6 + 11 + 16 + 4 + 7 + 10 + 13

    Sum = 68

================================================================================
4. IDENTIFYING THE OVERLAPPING ELEMENT
================================================================================

This was one of the most important observations during our problem-solving
discussion.

We initially needed to determine how to avoid counting the central element
twice.

For an odd-sized square matrix, the central element belongs to both diagonals.

Its position is:

    [N / 2][N / 2]

Because C++ uses integer division, for N = 3:

    3 / 2 = 1

Therefore:

    mat[1][1]

For N = 5:

    5 / 2 = 2

Therefore:

    mat[2][2]

For an even-sized matrix, there is no shared central element.

--------------------------------------------------------------------------------
HOW OUR ORIGINAL IMPLEMENTATION HANDLES THIS
--------------------------------------------------------------------------------

We used:

    if (i == j) {
        sum += mat[i][j];
    }

    else if (i + j == rows - 1) {
        sum += mat[i][j];
    }

The important keyword here is:

    else if

Why?

Because the second condition is checked only when the first condition
is FALSE.

For the central element of a 3 x 3 matrix:

    i = 1
    j = 1
    rows = 3

FIRST CONDITION:

    i == j

    1 == 1

    TRUE

Therefore, we add:

    sum += mat[1][1];

Since the first condition is TRUE, the else-if block is skipped.

Even though the secondary diagonal condition is ALSO TRUE:

    i + j == rows - 1

    1 + 1 == 3 - 1

    2 == 2

The element is not added a second time.

THIS IS THE REASON OUR ORIGINAL IMPLEMENTATION DOES NOT DOUBLE-COUNT
THE CENTRAL ELEMENT.

IMPORTANT INTERVIEW TAKEAWAY:

An if-else-if structure can prevent duplicate processing when an element
satisfies two mutually overlapping conditions.

================================================================================
5. INITIAL PROBLEM-SOLVING APPROACH
================================================================================

Our initial thought process was:

1. Calculate the number of rows.
2. Calculate the number of columns.
3. Initialize a variable sum = 0.
4. Traverse the entire matrix.
5. Identify primary diagonal elements using i == j.
6. Identify secondary diagonal elements using i + j == rows - 1.
7. Add qualifying elements to sum.
8. Avoid double-counting the central element.
9. Return the final sum.

We initially considered whether odd and even matrix dimensions required
separate handling.

However, we discovered that a single if-else-if structure handles both
cases correctly.

We do not need separate odd-sized and even-sized algorithms.

================================================================================
6. ORIGINAL IMPLEMENTATION
================================================================================

Our accepted implementation:

    class Solution {
    public:
        int diagonalSum(vector<vector<int>>& mat) {
            int rows = mat.size();
            int cols = mat[0].size();
            int sum = 0;

            for (int i = 0; i < rows; i ++) {

                for (int j = 0; j < cols; j ++) {
                    if (i == j) {
                        sum += mat[i][j];
                    }

                    else if (i + j == rows - 1) {
                        sum += mat[i][j];
                    }
                }
            }

            return sum;
        }
    };

================================================================================
7. LINE-BY-LINE CODE EXPLANATION
================================================================================

STEP 1: FUNCTION DECLARATION

    int diagonalSum(vector<vector<int>>& mat)

The function receives a two-dimensional integer matrix.

It returns an integer representing the sum of both diagonals.

The matrix is passed by reference to avoid copying the entire matrix.

STEP 2: CALCULATE THE NUMBER OF ROWS

    int rows = mat.size();

This gives us the number of rows.

Since the problem guarantees a square matrix:

    rows = columns = N

STEP 3: CALCULATE THE NUMBER OF COLUMNS

    int cols = mat[0].size();

This gives us the number of elements in the first row.

For a square matrix:

    rows == cols

We retain both variables because they make the matrix dimensions explicit.

STEP 4: INITIALIZE THE SUM

    int sum = 0;

We initialize an accumulator to store the sum of the selected diagonal
elements.

Initially:

    sum = 0

STEP 5: OUTER LOOP

    for (int i = 0; i < rows; i++)

The outer loop controls the row index.

It starts from row 0 and continues until the last row.

STEP 6: INNER LOOP

    for (int j = 0; j < cols; j++)

The inner loop controls the column index.

It visits every column of the current row.

Together, both loops traverse every element in the matrix.

STEP 7: PRIMARY DIAGONAL CONDITION

    if (i == j)

This condition checks whether the current element belongs to the
primary diagonal.

If true:

    sum += mat[i][j];

We add the element to the accumulated sum.

STEP 8: SECONDARY DIAGONAL CONDITION

    else if (i + j == rows - 1)

This condition checks whether the current element belongs to the
secondary diagonal.

If true:

    sum += mat[i][j];

Because this is an else-if, an element already added through the primary
diagonal condition will not be added again.

STEP 9: RETURN THE RESULT

    return sum;

After all rows and columns have been traversed, we return the final
diagonal sum.

================================================================================
8. COMPLETE DRY RUN: 3 x 3 MATRIX
================================================================================

INPUT:

    mat = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

INITIAL VALUES:

    rows = 3
    cols = 3
    sum = 0

PRIMARY CONDITION:

    i == j

SECONDARY CONDITION:

    i + j == rows - 1

    i + j == 2

--------------------------------------------------------------------------------
OUTER ITERATION 1:
--------------------------------------------------------------------------------

    i = 0

INNER ITERATIONS:

1. j = 0

    Current element = mat[0][0] = 1

    Check primary:

        0 == 0

        TRUE

    Add 1:

        sum = 0 + 1 = 1

    The else-if condition is skipped.

2. j = 1

    Current element = mat[0][1] = 2

    Check primary:

        0 == 1

        FALSE

    Check secondary:

        0 + 1 == 2

        1 == 2

        FALSE

    Do not add anything.

    sum = 1

3. j = 2

    Current element = mat[0][2] = 3

    Check primary:

        0 == 2

        FALSE

    Check secondary:

        0 + 2 == 2

        TRUE

    Add 3:

        sum = 1 + 3 = 4

END OF FIRST ROW:

    sum = 4

--------------------------------------------------------------------------------
OUTER ITERATION 2:
--------------------------------------------------------------------------------

    i = 1

1. j = 0

    Current element = mat[1][0] = 4

    Primary:

        1 == 0

        FALSE

    Secondary:

        1 + 0 == 2

        FALSE

    sum = 4

2. j = 1

    Current element = mat[1][1] = 5

    Primary:

        1 == 1

        TRUE

    Add 5:

        sum = 4 + 5 = 9

    The else-if condition is skipped.

    IMPORTANT:

    This element also satisfies the secondary diagonal condition:

        1 + 1 == 2

    But it is added only once.

3. j = 2

    Current element = mat[1][2] = 6

    Primary:

        1 == 2

        FALSE

    Secondary:

        1 + 2 == 2

        3 == 2

        FALSE

    sum = 9

END OF SECOND ROW:

    sum = 9

--------------------------------------------------------------------------------
OUTER ITERATION 3:
--------------------------------------------------------------------------------

    i = 2

1. j = 0

    Current element = mat[2][0] = 7

    Primary:

        2 == 0

        FALSE

    Secondary:

        2 + 0 == 2

        TRUE

    Add 7:

        sum = 9 + 7 = 16

2. j = 1

    Current element = mat[2][1] = 8

    Primary:

        2 == 1

        FALSE

    Secondary:

        2 + 1 == 2

        3 == 2

        FALSE

    sum = 16

3. j = 2

    Current element = mat[2][2] = 9

    Primary:

        2 == 2

        TRUE

    Add 9:

        sum = 16 + 9 = 25

    Secondary condition is skipped.

END OF THIRD ROW:

    sum = 25

The outer loop terminates.

FINAL RESULT:

    return 25;

================================================================================
9. DRY RUN SUMMARY TABLE
================================================================================

For the 3 x 3 matrix:

    1 2 3
    4 5 6
    7 8 9

The selected diagonal elements are:

    Primary:   1, 5, 9
    Secondary: 3, 5, 7

Our if-else-if structure selects:

    1, 3, 5, 7, 9

The central 5 is selected once.

SUM:

    1 + 3 + 5 + 7 + 9 = 25

--------------------------------------------------------------------------------
DETAILED CONDITION TABLE
--------------------------------------------------------------------------------

    i    j    Element    Primary?    Secondary?    Added?
    -------------------------------------------------------
    0    0       1         Yes          Yes          Yes
    0    1       2         No           No           No
    0    2       3         No           Yes          Yes
    1    0       4         No           No           No
    1    1       5         Yes          Yes          Yes
    1    2       6         No           No           No
    2    0       7         No           Yes          Yes
    2    1       8         No           No           No
    2    2       9         Yes          Yes          Yes

================================================================================
10. IMPORTANT DRY RUN: 4 x 4 MATRIX
================================================================================

During our discussion, we specifically tested the algorithm using a
4 x 4 matrix containing all ones.

This was important because it helped verify that our solution also
handles even-sized matrices.

INPUT:

    mat = {
        {1, 1, 1, 1},
        {1, 1, 1, 1},
        {1, 1, 1, 1},
        {1, 1, 1, 1}
    };

Dimensions:

    rows = 4
    cols = 4

PRIMARY CONDITION:

    i == j

SECONDARY CONDITION:

    i + j == rows - 1

    i + j == 3

--------------------------------------------------------------------------------
ROW 0:
--------------------------------------------------------------------------------

    i = 0

    j = 0:

        Primary: 0 == 0 -> TRUE

        Add 1.

    j = 1:

        Primary: FALSE
        Secondary: 1 == 3 -> FALSE

        Do not add.

    j = 2:

        Primary: FALSE
        Secondary: 2 == 3 -> FALSE

        Do not add.

    j = 3:

        Primary: FALSE
        Secondary: 0 + 3 == 3 -> TRUE

        Add 1.

Elements added from row 0:

    2 elements

--------------------------------------------------------------------------------
ROW 1:
--------------------------------------------------------------------------------

    i = 1

    j = 0:

        Neither condition is true.

    j = 1:

        Primary: 1 == 1 -> TRUE

        Add 1.

    j = 2:

        Secondary: 1 + 2 == 3 -> TRUE

        Add 1.

    j = 3:

        Neither condition is true.

Elements added from row 1:

    2 elements

--------------------------------------------------------------------------------
ROW 2:
--------------------------------------------------------------------------------

    i = 2

    j = 0:

        Secondary: 2 + 0 == 3 -> FALSE

        Do not add.

    j = 1:

        Secondary: 2 + 1 == 3 -> TRUE

        Add 1.

    j = 2:

        Primary: 2 == 2 -> TRUE

        Add 1.

    j = 3:

        Neither condition is true.

Elements added from row 2:

    2 elements

--------------------------------------------------------------------------------
ROW 3:
--------------------------------------------------------------------------------

    i = 3

    j = 0:

        Secondary: 3 + 0 == 3 -> TRUE

        Add 1.

    j = 1:

        Neither condition is true.

    j = 2:

        Neither condition is true.

    j = 3:

        Primary: 3 == 3 -> TRUE

        Add 1.

Elements added from row 3:

    2 elements

--------------------------------------------------------------------------------
FINAL RESULT:
--------------------------------------------------------------------------------

    Row 0: 2 elements
    Row 1: 2 elements
    Row 2: 2 elements
    Row 3: 2 elements

    Total = 2 + 2 + 2 + 2

    Total = 8

    Answer = 8

IMPORTANT OBSERVATION:

For a 4 x 4 matrix:

    Primary diagonal elements = 4
    Secondary diagonal elements = 4

There is no overlapping central element.

Therefore, eight elements are selected.

This dry run confirmed that our original implementation handles even
dimensions correctly.

================================================================================
11. WHY THE ALGORITHM WORKS
================================================================================

We can establish correctness using the two diagonal conditions.

A. Every primary diagonal element has the same row and column index.

Therefore, it satisfies:

    i == j

B. Every secondary diagonal element in an N x N matrix has indices
whose sum equals N - 1.

Therefore, it satisfies:

    i + j == N - 1

C. Every matrix element is visited because our nested loops traverse
all N rows and N columns.

D. An element belonging to the primary diagonal is added through
the first condition.

E. An element belonging only to the secondary diagonal is added through
the else-if condition.

F. If an element belongs to both diagonals, the first condition handles
it, and the else-if condition is skipped.

Therefore:

    Every element from both diagonals is included.

    No non-diagonal element is included.

    No diagonal element is counted more than once.

Hence, the algorithm correctly calculates the matrix diagonal sum.

================================================================================
12. TIME COMPLEXITY ANALYSIS
================================================================================

Let:

    N = Number of rows = Number of columns

Our original implementation uses two nested loops.

OUTER LOOP:

    Executes N times.

INNER LOOP:

    Executes N times for every outer iteration.

TOTAL ELEMENTS VISITED:

    N x N

Therefore:

    TIME COMPLEXITY = O(N^2)

IMPORTANT:

Even though we only need diagonal elements, our implementation examines
every element in the matrix.

For example, a 100 x 100 matrix contains 10,000 elements.

Our implementation checks all 10,000 positions.

Only the diagonal positions contribute to the sum.

AUXILIARY SPACE COMPLEXITY:

We use only a few integer variables:

    rows
    cols
    sum
    i
    j

No additional array, vector, or data structure is created.

Therefore:

    AUXILIARY SPACE = O(1)

================================================================================
13. OPTIMIZED APPROACH: SINGLE LOOP
================================================================================

After solving the original problem, we also discussed a more efficient
approach.

Our original implementation visits every matrix element.

However, we already know exactly where the diagonal elements are.

Therefore, instead of traversing all N x N positions, we can directly
access the two diagonal elements for each row.

For every row i:

PRIMARY DIAGONAL:

    mat[i][i]

SECONDARY DIAGONAL:

    mat[i][N - 1 - i]

We can use a single loop.

IMPORTANT:

If both indices represent the same position, we must add that position
only once.

The two positions are identical when:

    i == N - 1 - i

This is the central element of an odd-sized matrix.

Therefore, we add the secondary diagonal element only if:

    i != N - 1 - i

--------------------------------------------------------------------------------
OPTIMIZED IMPLEMENTATION
--------------------------------------------------------------------------------

    class Solution {
    public:
        int diagonalSum(vector<vector<int>>& mat) {

            int n = mat.size();
            int sum = 0;

            for (int i = 0; i < n; i++) {

                // Add the primary diagonal element.
                sum += mat[i][i];

                // Add the secondary diagonal element only
                // when it is not the same position.
                if (i != n - 1 - i) {
                    sum += mat[i][n - 1 - i];
                }
            }

            return sum;
        }
    };

--------------------------------------------------------------------------------
OPTIMIZED TIME COMPLEXITY
--------------------------------------------------------------------------------

The loop executes N times.

Each iteration performs constant-time indexing and addition.

Therefore:

    TIME COMPLEXITY = O(N)

AUXILIARY SPACE:

    O(1)

COMPARISON:

    Original approach:

        Time  = O(N^2)
        Space = O(1)

    Optimized approach:

        Time  = O(N)
        Space = O(1)

The optimized solution is asymptotically more efficient.

IMPORTANT:

Our original solution is completely correct and was accepted.

The optimized solution simply avoids examining unnecessary matrix positions.

================================================================================
14. ALTERNATIVE MATHEMATICAL APPROACH
================================================================================

Another way to calculate the diagonal sum is:

    Primary diagonal sum + Secondary diagonal sum

Then subtract the central element if the matrix size is odd.

Mathematically:

    Answer = Primary + Secondary

For odd N:

    Answer = Primary + Secondary - mat[N/2][N/2]

For even N:

    Answer = Primary + Secondary

This approach is also valid.

However, the single-loop implementation is more compact and avoids
performing separate diagonal summations.

================================================================================
15. EDGE CASES
================================================================================

CASE 1: 1 x 1 MATRIX

    mat = {
        {5}
    };

There is only one element.

Primary diagonal:

    5

Secondary diagonal:

    5

The element must be counted once.

Our original implementation:

    i = 0
    j = 0

    i == j -> TRUE

The else-if condition is skipped.

Result:

    5

CASE 2: 2 x 2 MATRIX

    mat = {
        {1, 2},
        {3, 4}
    };

Primary:

    1 + 4 = 5

Secondary:

    2 + 3 = 5

Total:

    10

There is no overlapping element.

CASE 3: 3 x 3 MATRIX

    mat = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

Answer:

    25

The centre element is counted once.

CASE 4: 4 x 4 MATRIX

    mat = {
        {1, 1, 1, 1},
        {1, 1, 1, 1},
        {1, 1, 1, 1},
        {1, 1, 1, 1}
    };

Answer:

    8

Four elements from each diagonal.

CASE 5: NEGATIVE ELEMENTS

    mat = {
        {-1, 2, 3},
        {4, -5, 6},
        {7, 8, -9}
    };

Primary:

    -1 + (-5) + (-9) = -15

Secondary:

    3 + (-5) + 7 = 5

Combined answer:

    -15 + 5 - (-5) = -5

Our implementation handles negative numbers correctly because sum is
an integer accumulator.

CASE 6: ALL ELEMENTS ARE ZERO

    mat = {
        {0, 0},
        {0, 0}
    };

Answer:

    0

CASE 7: RECTANGULAR MATRIX

The problem guarantees a square matrix.

Therefore, we do not need to support rectangular matrices for this
particular problem.

Our diagonal conditions are specifically based on square matrix dimensions.

================================================================================
16. COMMON MISTAKES AND HOW TO AVOID THEM
================================================================================

MISTAKE 1: COUNTING THE CENTRE TWICE

Incorrect approach:

    if (i == j) {
        sum += mat[i][j];
    }

    if (i + j == rows - 1) {
        sum += mat[i][j];
    }

PROBLEM:

Both independent if statements execute for the centre element.

Therefore, the centre gets added twice.

SOLUTION:

Use:

    if (i == j) {
        sum += mat[i][j];
    }
    else if (i + j == rows - 1) {
        sum += mat[i][j];
    }

Alternatively, use the single-loop method and explicitly skip the
duplicate secondary diagonal position.

MISTAKE 2: USING THE WRONG SECONDARY DIAGONAL CONDITION

Incorrect:

    i + j == rows

Correct:

    i + j == rows - 1

WHY?

Matrix indices start at zero.

For an N x N matrix, the last valid index is N - 1.

MISTAKE 3: CONFUSING THE TWO DIAGONALS

Primary:

    i == j

Secondary:

    i + j == N - 1

Remember these relationships.

MISTAKE 4: ASSUMING THAT EVERY MATRIX HAS A SHARED CENTRE

Only odd-sized square matrices have a shared central element.

Even-sized matrices do not have a single central cell.

MISTAKE 5: TRAVERSING THE MATRIX WITHOUT UNDERSTANDING THE CONDITIONS

A nested loop alone does not identify diagonal elements.

We must use the correct index relationships.

MISTAKE 6: FORGETTING THAT THE MATRIX IS SQUARE

The secondary diagonal condition in this problem uses:

    i + j == N - 1

This assumes the matrix has N rows and N columns.

================================================================================
17. INTERVIEW QUESTIONS AND ANSWERS
================================================================================

Q1. What is the primary diagonal of a matrix?

ANSWER:

The primary diagonal starts at the top-left corner and moves towards
the bottom-right corner.

Its index condition is:

    i == j

Q2. What is the secondary diagonal?

ANSWER:

The secondary diagonal starts at the top-right corner and moves towards
the bottom-left corner.

Its index condition is:

    i + j == N - 1

Q3. Why do we use N - 1 instead of N?

ANSWER:

Because matrix indexing starts at zero.

For an N x N matrix, the last valid index is N - 1.

Q4. Why does an odd-sized matrix have a shared central element?

ANSWER:

Both diagonals intersect at the exact central cell.

For a 3 x 3 matrix, this is:

    mat[1][1]

For a 5 x 5 matrix, this is:

    mat[2][2]

Q5. Why doesn't an even-sized matrix have a shared central element?

ANSWER:

The two diagonals intersect between the four central cells.

There is no single cell belonging to both diagonals.

Q6. Why does else-if prevent double-counting?

ANSWER:

The else-if condition is evaluated only when the preceding if condition
is false.

If an element satisfies the primary diagonal condition, the secondary
diagonal condition is skipped.

Q7. What is the time complexity of the original implementation?

ANSWER:

    O(N^2)

Because we traverse every element of the square matrix.

Q8. Can we optimize the solution?

ANSWER:

Yes.

We can use a single loop and directly access:

    mat[i][i]

    mat[i][N - 1 - i]

This reduces time complexity from O(N^2) to O(N).

Q9. What is the auxiliary space complexity?

ANSWER:

    O(1)

Because we use only a constant number of variables.

Q10. Does the optimized solution need separate handling for odd and
even matrix sizes?

ANSWER:

No.

The condition:

    if (i != N - 1 - i)

automatically prevents adding the centre twice.

Q11. What happens when N = 1?

ANSWER:

Both diagonal positions refer to the same element.

The algorithm adds it once.

Q12. Why can we use rows instead of cols in the secondary diagonal
condition?

ANSWER:

Because the matrix is square.

Therefore:

    rows == cols == N

Q13. What is the mathematical position of the centre element in an
odd-sized matrix?

ANSWER:

    [N / 2][N / 2]

Using integer division.

================================================================================
18. IMPORTANT PATTERNS AND CONCEPTS LEARNED
================================================================================

This problem introduced and reinforced several important concepts.

PATTERN 1: PRIMARY DIAGONAL

    i == j

PATTERN 2: SECONDARY DIAGONAL

    i + j == N - 1

PATTERN 3: OVERLAPPING CONDITIONS

Two conditions can be true for the same element.

We must ensure that an element is not processed twice.

PATTERN 4: IF-ELSE-IF

Can be used when we want the second condition to execute only if the
first condition is false.

PATTERN 5: SINGLE-LOOP DIAGONAL TRAVERSAL

For every row i, directly access both diagonal elements.

    mat[i][i]

    mat[i][N - 1 - i]

PATTERN 6: OPTIMIZATION

Understand the difference between traversing every matrix element and
accessing only the elements required by the problem.

================================================================================
19. WHAT WE LEARNED DURING THIS PARTICULAR PROBLEM
================================================================================

Our problem-solving journey included these important observations:

1. We initially identified that the matrix contains two diagonals.

2. We derived the primary diagonal condition by observing that the row
   and column indices are equal.

3. We derived the secondary diagonal condition by observing that the
   sum of the row and column indices is N - 1.

4. We recognized that the central element of an odd-sized matrix belongs
   to both diagonals.

5. We discussed how to prevent counting that element twice.

6. We realized that using if-else if automatically handles the overlapping
   conditions.

7. We tested the algorithm with a 3 x 3 matrix.

8. We independently tested it with a 4 x 4 matrix containing all ones.

9. We correctly established that the original implementation has O(N^2)
   time complexity and O(1) auxiliary space complexity.

10. We then discussed a more efficient single-loop approach with O(N)
    time complexity.

THE MOST IMPORTANT LESSON:

We do not always need separate odd and even cases.

Sometimes, a carefully designed condition handles both cases elegantly.

================================================================================
20. FINAL REVISION SUMMARY
================================================================================

PROBLEM:

    LeetCode 1572 - Matrix Diagonal Sum

PRIMARY DIAGONAL:

    i == j

SECONDARY DIAGONAL:

    i + j == N - 1

OVERLAPPING CENTRE:

    [N / 2][N / 2] for odd N

ORIGINAL APPROACH:

    Nested loops with if-else-if.

ORIGINAL TIME COMPLEXITY:

    O(N^2)

ORIGINAL AUXILIARY SPACE:

    O(1)

OPTIMIZED APPROACH:

    Single loop accessing both diagonal positions.

OPTIMIZED TIME COMPLEXITY:

    O(N)

OPTIMIZED AUXILIARY SPACE:

    O(1)

MOST IMPORTANT TAKEAWAY:

    Primary diagonal   -> i == j

    Secondary diagonal -> i + j == N - 1

    Avoid duplicate centre processing.

================================================================================
21. FINAL ACCEPTED IMPLEMENTATION - ORIGINAL APPROACH
================================================================================

*/

class Solution {
public:
    int diagonalSum(vector<vector<int>>& mat) {

        // Calculate the number of rows.
        int rows = mat.size();

        // Calculate the number of columns.
        int cols = mat[0].size();

        // Initialize the accumulator.
        int sum = 0;

        // Traverse every row.
        for (int i = 0; i < rows; i++) {

            // Traverse every column of the current row.
            for (int j = 0; j < cols; j++) {

                // Primary diagonal condition.
                if (i == j) {

                    sum += mat[i][j];

                }

                // Secondary diagonal condition.
                // else-if prevents counting the shared centre twice.
                else if (i + j == rows - 1) {

                    sum += mat[i][j];

                }
            }
        }

        // Return the combined diagonal sum.
        return sum;
    }
};

/*
================================================================================
22. OPTIMIZED IMPLEMENTATION FOR REVISION
================================================================================

*/

class SolutionOptimized {
public:
    int diagonalSum(vector<vector<int>>& mat) {

        int n = mat.size();

        int sum = 0;

        for (int i = 0; i < n; i++) {

            // Primary diagonal element.
            sum += mat[i][i];

            // Secondary diagonal element.
            // Skip it if it is the same position as the primary diagonal.
            if (i != n - 1 - i) {

                sum += mat[i][n - 1 - i];

            }
        }

        return sum;
    }
};

/*
================================================================================
                         END OF PROBLEM 02
================================================================================

FINAL REVISION CHECKLIST:

[✓] Understood primary diagonal.
[✓] Understood secondary diagonal.
[✓] Derived i == j.
[✓] Derived i + j == N - 1.
[✓] Understood odd-sized matrix overlap.
[✓] Understood even-sized matrix behavior.
[✓] Prevented double-counting with else-if.
[✓] Completed 3 x 3 dry run.
[✓] Completed 4 x 4 dry run.
[✓] Verified 1 x 1 edge case.
[✓] Analyzed original complexity.
[✓] Derived the optimized single-loop approach.
[✓] Understood the correctness reasoning.
[✓] Reviewed common mistakes and interview questions.

PERSONAL LEARNING NOTE:

The central achievement of this problem was understanding how diagonal
positions can be identified mathematically using row and column indices.

The original implementation is a useful demonstration of nested-loop
traversal and conditional selection.

The optimized implementation demonstrates how understanding the structure
of a matrix can eliminate unnecessary traversal.

Both approaches are important for interview preparation.

================================================================================
*/
