
/*
===============================================================================
                    LEETCODE 867 — TRANSPOSE MATRIX
===============================================================================

PROBLEM LINK:
https://leetcode.com/problems/transpose-matrix/

TOPIC:
- Two-Dimensional Arrays
- Matrices
- Matrix Traversal
- Matrix Transformation
- Row and Column Operations
- Nested Loops
- Vector of Vectors

DIFFICULTY:
Easy

===============================================================================
1. PROBLEM UNDERSTANDING
===============================================================================

We are given a 2D matrix containing integers.

Our task is to return the TRANSPOSE of the given matrix.

What does transpose mean?

Transposing a matrix means converting its rows into columns and its
columns into rows.

In simple words:

    Original matrix rows    -> Transposed matrix columns
    Original matrix columns -> Transposed matrix rows

The value at position:

    matrix[i][j]

will move to position:

    ans[j][i]

This is the most important observation in this problem.

MATHEMATICAL REPRESENTATION:

    A[i][j] = T[j][i]

Where:
    A = Original matrix
    T = Transposed matrix

IMPORTANT:
The transpose operation does not change the actual elements.
It only changes their positions.

===============================================================================
2. UNDERSTANDING THE MATRIX DIMENSIONS
===============================================================================

Suppose the original matrix is:

    1  2  3  4
    5  6  7  8

Its dimensions are:

    2 x 4

Meaning:
    Rows    = 2
    Columns = 4

After transposition:

    1  5
    2  6
    3  7
    4  8

The dimensions become:

    4 x 2

Therefore:

    Original dimensions = R x C
    Transposed dimensions = C x R

GENERAL RULE:

    R x C  ->  C x R

For a square matrix:

    3 x 3 -> 3 x 3

The dimensions remain the same, but the elements are rearranged.

For a rectangular matrix:

    2 x 4 -> 4 x 2

The dimensions are swapped.

===============================================================================
3. IMPORTANT MATRIX OBSERVATIONS
===============================================================================

Before writing the solution, understand these observations.

OBSERVATION 1:
The original matrix has 'rows' rows and 'cols' columns.

We can calculate them using:

    int rows = matrix.size();
    int cols = matrix[0].size();

Explanation:

    matrix.size()
        Returns the number of rows.

    matrix[0].size()
        Returns the number of columns in the first row.

We assume the input matrix is non-empty and rectangular, as guaranteed
by the problem constraints.

OBSERVATION 2:
The transposed matrix will contain 'cols' rows.

Therefore, our OUTER LOOP must run from:

    i = 0 to i < cols

OBSERVATION 3:
Every row of the transposed matrix will contain 'rows' elements.

Therefore, our INNER LOOP must run from:

    j = 0 to j < rows

OBSERVATION 4:
To transpose the matrix, we access:

    matrix[j][i]

Notice that the indices are reversed.

Original position:
    matrix[row][column]

New position:
    ans[column][row]

OBSERVATION 5:
We need to construct a new matrix because the output dimensions may
be different from the input dimensions.

For example:

    Original: 2 x 4
    Output:   4 x 2

===============================================================================
4. APPROACH — BUILDING THE TRANSPOSED MATRIX
===============================================================================

We will create a new 2D vector called 'ans'.

    vector<vector<int>> ans;

This will store our final transposed matrix.

STEP 1:
Calculate the number of rows and columns.

    int rows = matrix.size();
    int cols = matrix[0].size();

STEP 2:
Run the outer loop over the original columns.

    for (int i = 0; i < cols; i++)

Why?

Because every original column becomes one complete row in the
transposed matrix.

STEP 3:
Inside the outer loop, create an empty vector.

    vector<int> v;

This vector will store one complete row of the transposed matrix.

STEP 4:
Run the inner loop over the original rows.

    for (int j = 0; j < rows; j++)

Why?

Because every element from the current original column must be
collected to construct one new transposed row.

STEP 5:
Insert the element:

    v.push_back(matrix[j][i]);

We are keeping the column index 'i' fixed and changing the row index
'j'.

This collects elements vertically from the original matrix.

STEP 6:
After collecting all elements of the current column:

    ans.push_back(v);

We insert the completed vector into our answer matrix.

STEP 7:
Return the transposed matrix.

    return ans;

===============================================================================
5. WHY ARE THE LOOP BOUNDARIES DIFFERENT?
===============================================================================

This is one of the most important concepts in this problem.

Our code:

    for (int i = 0; i < cols; i++) {
        vector<int> v;

        for (int j = 0; j < rows; j++) {
            v.push_back(matrix[j][i]);
        }

        ans.push_back(v);
    }

Let's understand it carefully.

OUTER LOOP:

    i < cols

We iterate through every original column.

INNER LOOP:

    j < rows

We iterate through every original row.

During each outer-loop iteration, the column index 'i' remains fixed.

The inner loop changes 'j' and collects all the elements from that
particular column.

This is exactly how we convert an original column into a new row.

Remember:

    Outer loop -> Original columns
    Inner loop -> Original rows

This is the reverse of ordinary row-wise traversal.

===============================================================================
6. WHY IS vector<int> v DECLARED INSIDE THE OUTER LOOP?
===============================================================================

Our implementation contains:

    for (int i = 0; i < cols; i++) {

        vector<int> v;

        for (int j = 0; j < rows; j++) {
            v.push_back(matrix[j][i]);
        }

        ans.push_back(v);
    }

This placement is extremely important.

Every iteration of the outer loop represents one NEW row in the
transposed matrix.

Therefore, we need a fresh empty vector for every new row.

Let's understand with an example.

Original matrix:

    1  2  3
    4  5  6

FIRST OUTER ITERATION:

    i = 0

A new empty vector is created:

    v = {}

Inner loop:

    j = 0 -> matrix[0][0] = 1
    j = 1 -> matrix[1][0] = 4

Now:

    v = {1, 4}

Insert it:

    ans = {{1, 4}}

SECOND OUTER ITERATION:

    i = 1

A completely new empty vector is created:

    v = {}

Inner loop:

    j = 0 -> matrix[0][1] = 2
    j = 1 -> matrix[1][1] = 5

Now:

    v = {2, 5}

Insert it:

    ans = {{1, 4}, {2, 5}}

THIRD OUTER ITERATION:

    i = 2

Again, a new empty vector is created:

    v = {}

Inner loop:

    j = 0 -> matrix[0][2] = 3
    j = 1 -> matrix[1][2] = 6

Now:

    v = {3, 6}

Insert it:

    ans = {{1, 4}, {2, 5}, {3, 6}}

FINAL RESULT:

    1  4
    2  5
    3  6

WHY NOT DECLARE v BEFORE THE OUTER LOOP?

Consider this incorrect implementation:

    vector<int> v;

    for (int i = 0; i < cols; i++) {

        for (int j = 0; j < rows; j++) {
            v.push_back(matrix[j][i]);
        }

        ans.push_back(v);
    }

The problem is that 'v' is never emptied.

For the previous example:

    After first iteration:
        v = {1, 4}

    After second iteration:
        v = {1, 4, 2, 5}

    After third iteration:
        v = {1, 4, 2, 5, 3, 6}

Consequently, the answer would contain incorrect rows.

The correct solution is to declare:

    vector<int> v;

INSIDE the outer loop.

ALTERNATIVE:

We could declare it outside and clear it at the beginning of every
outer iteration:

    vector<int> v;

    for (int i = 0; i < cols; i++) {

        v.clear();

        for (int j = 0; j < rows; j++) {
            v.push_back(matrix[j][i]);
        }

        ans.push_back(v);
    }

This is also logically correct.

However, declaring a new vector inside the outer loop makes its
purpose and lifetime clearer.

===============================================================================
7. COMPLETE DRY RUN — EXAMPLE 1
===============================================================================

INPUT:

    matrix = {
        {1, 2, 3},
        {4, 5, 6}
    };

DIMENSIONS:

    rows = 2
    cols = 3

Expected transpose:

    1  4
    2  5
    3  6

INITIAL STATE:

    ans = {}

-----------------------------------------
OUTER ITERATION 1
-----------------------------------------

    i = 0

Create:

    v = {}

INNER LOOP:

    j = 0

    matrix[j][i]
    matrix[0][0]
    = 1

    v = {1}

Next:

    j = 1

    matrix[j][i]
    matrix[1][0]
    = 4

    v = {1, 4}

Inner loop ends because j becomes 2 and rows = 2.

Now:

    ans.push_back(v);

    ans = {
        {1, 4}
    }

-----------------------------------------
OUTER ITERATION 2
-----------------------------------------

    i = 1

Create a fresh vector:

    v = {}

INNER LOOP:

    j = 0

    matrix[0][1] = 2

    v = {2}

Next:

    j = 1

    matrix[1][1] = 5

    v = {2, 5}

Insert:

    ans = {
        {1, 4},
        {2, 5}
    }

-----------------------------------------
OUTER ITERATION 3
-----------------------------------------

    i = 2

Create another fresh vector:

    v = {}

INNER LOOP:

    j = 0

    matrix[0][2] = 3

    v = {3}

Next:

    j = 1

    matrix[1][2] = 6

    v = {3, 6}

Insert:

    ans = {
        {1, 4},
        {2, 5},
        {3, 6}
    }

-----------------------------------------
OUTER LOOP ENDS
-----------------------------------------

Return ans.

FINAL OUTPUT:

    {
        {1, 4},
        {2, 5},
        {3, 6}
    }

The original matrix was 2 x 3.

The resulting matrix is 3 x 2.

===============================================================================
8. COMPLETE DRY RUN — EXAMPLE 2 (RECTANGULAR MATRIX)
===============================================================================

INPUT:

    matrix = {
        {1, 2, 3, 4},
        {5, 6, 7, 8}
    };

DIMENSIONS:

    rows = 2
    cols = 4

Original:

    1  2  3  4
    5  6  7  8

We have four original columns.

Therefore, the outer loop executes four times.

ITERATION 1 — i = 0

    matrix[0][0] = 1
    matrix[1][0] = 5

    v = {1, 5}

ITERATION 2 — i = 1

    matrix[0][1] = 2
    matrix[1][1] = 6

    v = {2, 6}

ITERATION 3 — i = 2

    matrix[0][2] = 3
    matrix[1][2] = 7

    v = {3, 7}

ITERATION 4 — i = 3

    matrix[0][3] = 4
    matrix[1][3] = 8

    v = {4, 8}

FINAL ANSWER:

    {
        {1, 5},
        {2, 6},
        {3, 7},
        {4, 8}
    }

Visual representation:

    Original matrix (2 x 4):

    1  2  3  4
    5  6  7  8

    Transposed matrix (4 x 2):

    1  5
    2  6
    3  7
    4  8

===============================================================================
9. COMPLETE DRY RUN — EXAMPLE 3 (SQUARE MATRIX)
===============================================================================

INPUT:

    matrix = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

Original:

    1  2  3
    4  5  6
    7  8  9

Dimensions:

    rows = 3
    cols = 3

ITERATION 1:

    i = 0

    Collect:
        matrix[0][0] = 1
        matrix[1][0] = 4
        matrix[2][0] = 7

    New row = {1, 4, 7}

ITERATION 2:

    i = 1

    Collect:
        matrix[0][1] = 2
        matrix[1][1] = 5
        matrix[2][1] = 8

    New row = {2, 5, 8}

ITERATION 3:

    i = 2

    Collect:
        matrix[0][2] = 3
        matrix[1][2] = 6
        matrix[2][2] = 9

    New row = {3, 6, 9}

FINAL TRANSPOSE:

    1  4  7
    2  5  8
    3  6  9

Notice:

    The original dimensions are 3 x 3.
    The transposed dimensions are also 3 x 3.

Even though the dimensions remain unchanged, the elements are
rearranged.

===============================================================================
10. VISUALIZING THE INDEX TRANSFORMATION
===============================================================================

Consider:

    Original:

        10  20  30
        40  50  60

Each element changes its index:

    matrix[0][0] = 10 -> ans[0][0]
    matrix[0][1] = 20 -> ans[1][0]
    matrix[0][2] = 30 -> ans[2][0]

    matrix[1][0] = 40 -> ans[0][1]
    matrix[1][1] = 50 -> ans[1][1]
    matrix[1][2] = 60 -> ans[2][1]

Result:

        10  40
        20  50
        30  60

THE CORE FORMULA:

    Original: matrix[i][j]

    Transpose: ans[j][i]

This index reversal is the mathematical foundation of matrix
transposition.

===============================================================================
11. LINE-BY-LINE CODE EXPLANATION
===============================================================================

LINE 1:

    class Solution {

LeetCode expects our implementation inside the Solution class.

LINE 2:

    public:

Makes the member function accessible to LeetCode.

LINE 3:

    vector<vector<int>> transpose(vector<vector<int>>& matrix) {

The function:

    - Accepts the original matrix by reference.
    - Returns a new 2D vector containing the transpose.

Why pass matrix by reference?

    vector<vector<int>>& matrix

This avoids copying the entire original matrix when the function
is called.

Why return vector<vector<int>>?

Because the resulting matrix contains multiple rows, and each row
is itself a vector of integers.

LINE 4:

    vector<vector<int>> ans;

Creates an empty 2D vector to store our result.

Initially:

    ans = {}

LINE 5:

    int rows = matrix.size();

Stores the number of rows in the original matrix.

LINE 6:

    int cols = matrix[0].size();

Stores the number of columns in the original matrix.

LINE 7:

    for (int i = 0; i < cols; i++) {

The outer loop iterates over all original columns.

Each iteration constructs one row of the transposed matrix.

LINE 8:

    vector<int> v;

Creates an empty vector to store the current transposed row.

It is declared inside the outer loop to ensure every output row
starts empty.

LINE 9:

    for (int j = 0; j < rows; j++) {

The inner loop iterates over all original rows.

LINE 10:

    v.push_back(matrix[j][i]);

Reads the element at the current row and fixed original column.

Adds that element to the current transposed row.

LINE 11:

    ans.push_back(v);

After the inner loop finishes, the vector contains all elements
from one original column.

We insert it into the resulting matrix.

LINE 12:

    return ans;

Returns the completed transposed matrix.

===============================================================================
12. WHY DOES THE SOLUTION WORK?
===============================================================================

Let's establish the correctness of our approach.

We need to prove that every element is placed in its correct
transposed position.

PROPERTY 1 — EVERY ORIGINAL COLUMN BECOMES ONE NEW ROW

The outer loop runs:

    i = 0, 1, 2, ..., cols - 1

For each value of i, the inner loop collects:

    matrix[0][i]
    matrix[1][i]
    ...
    matrix[rows - 1][i]

Therefore, every original column is collected completely.

PROPERTY 2 — THE ORDER OF ELEMENTS IS PRESERVED

The inner loop increments j from 0 to rows - 1.

Therefore, elements are collected from top to bottom in their
original column.

Their relative order is preserved.

PROPERTY 3 — EVERY ELEMENT IS INCLUDED EXACTLY ONCE

The outer loop visits every original column exactly once.

The inner loop visits every original row for each column.

Thus, every original matrix position (j, i) is visited exactly once.

No element is skipped or duplicated.

PROPERTY 4 — THE OUTPUT DIMENSIONS ARE CORRECT

The outer loop executes 'cols' times.

Each generated vector contains 'rows' elements.

Therefore, the output has:

    cols rows, each containing rows elements.

Its dimensions are:

    cols x rows

Which is exactly the required transpose.

CONCLUSION:

Every original element matrix[j][i] is placed into the corresponding
position in the new matrix.

Therefore, the algorithm correctly constructs the transpose.

===============================================================================
13. TIME COMPLEXITY ANALYSIS
===============================================================================

Let:

    R = Number of rows in the original matrix.
    C = Number of columns in the original matrix.

The outer loop executes C times.

For every outer-loop iteration, the inner loop executes R times.

Total element visits:

    C * R

Every element is accessed and inserted once.

Therefore:

    TIME COMPLEXITY = O(R * C)

This is optimal in terms of the number of elements that must be
processed, because every input element must be considered.

SPACE COMPLEXITY:

We create a new matrix 'ans' containing:

    C rows
    R elements per row

Total output elements:

    R * C

Therefore, the output space is:

    O(R * C)

The temporary vector 'v' contains at most R elements:

    O(R)

However, the output matrix dominates the auxiliary storage.

If we count the returned output matrix as required result space:

    OUTPUT SPACE = O(R * C)

If we distinguish temporary auxiliary storage from the output:

    AUXILIARY SPACE = O(R)

The original input matrix is passed by reference, so we do not make
an additional copy of it.

IMPORTANT INTERVIEW DISTINCTION:

Some interviewers ask for auxiliary space excluding the output.

In that case, state:

    O(R) auxiliary space for the temporary row vector,
    plus O(R * C) space for the returned matrix.

===============================================================================
14. CAN WE DO IT IN-PLACE?
===============================================================================

This is an important interview discussion.

For a GENERAL RECTANGULAR MATRIX:

    R x C, where R != C

An in-place transpose is not as straightforward because the number
of rows and columns changes.

For example:

    2 x 4 -> 4 x 2

The original matrix structure must be changed, not just its values.

For a SQUARE MATRIX:

    N x N

An in-place transpose is possible.

We can swap elements across the main diagonal.

Example:

    Original:

        1  2  3
        4  5  6
        7  8  9

Swap:

    matrix[0][1] with matrix[1][0]
    matrix[0][2] with matrix[2][0]
    matrix[1][2] with matrix[2][1]

Result:

        1  4  7
        2  5  8
        3  6  9

The condition is:

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            swap(matrix[i][j], matrix[j][i]);
        }
    }

Why start j from i + 1?

Because:

    - Elements on the main diagonal do not need to move.
    - We only need to swap elements above the diagonal with their
      corresponding elements below the diagonal.
    - Starting from j = 0 would swap pairs twice.

This approach has:

    Time: O(N * N)
    Auxiliary space: O(1)

IMPORTANT:
This in-place approach applies to square matrices. It is not the
implementation we use for the general rectangular matrix problem.

===============================================================================
15. ALTERNATIVE APPROACH — PREALLOCATING THE OUTPUT MATRIX
===============================================================================

Instead of building one row at a time with push_back(), we can
allocate the complete output matrix first.

Example:

    vector<vector<int>> ans(cols, vector<int>(rows));

Then directly assign:

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            ans[j][i] = matrix[i][j];
        }
    }

Explanation:

    ans[j][i] = matrix[i][j];

Again, the indices are reversed.

Here:

    - Original row i becomes output column i.
    - Original column j becomes output row j.

This is another valid approach.

It also has:

    Time: O(R * C)
    Output space: O(R * C)

Difference between the two approaches:

APPROACH 1 — YOUR IMPLEMENTATION:

    - Creates one temporary row at a time.
    - Uses push_back() to add elements.
    - Adds the completed row to ans.

APPROACH 2 — PREALLOCATED MATRIX:

    - Allocates the final dimensions immediately.
    - Places each element directly into its final position.
    - Does not need a temporary row vector.

Both approaches are correct.

Your implementation is clean, readable, and efficient.

===============================================================================
16. EDGE CASES
===============================================================================

CASE 1 — SINGLE ELEMENT

Input:

    {
        {5}
    }

Output:

    {
        {5}
    }

A 1 x 1 matrix remains unchanged.

CASE 2 — SINGLE ROW

Input:

    {
        {1, 2, 3, 4}
    }

Dimensions:

    1 x 4

Output:

    {
        {1},
        {2},
        {3},
        {4}
    }

The single original row becomes four rows.

CASE 3 — SINGLE COLUMN

Input:

    {
        {1},
        {2},
        {3}
    }

Dimensions:

    3 x 1

Output:

    {
        {1, 2, 3}
    }

The single original column becomes one row.

CASE 4 — RECTANGULAR MATRIX

Input:

    {
        {1, 2, 3},
        {4, 5, 6}
    }

Output:

    {
        {1, 4},
        {2, 5},
        {3, 6}
    }

CASE 5 — SQUARE MATRIX

Input:

    {
        {1, 2},
        {3, 4}
    }

Output:

    {
        {1, 3},
        {2, 4}
    }

CASE 6 — NEGATIVE NUMBERS

Input:

    {
        {-1, -2},
        {-3, -4}
    }

Output:

    {
        {-1, -3},
        {-2, -4}
    }

The algorithm does not depend on the values of the elements.
It only changes their positions.

NOTE:
LeetCode guarantees a non-empty matrix for this problem.
In a general-purpose implementation, handle an empty matrix before
accessing matrix[0].

===============================================================================
17. COMMON MISTAKES
===============================================================================

MISTAKE 1 — USING THE WRONG OUTER LOOP BOUNDARY

Incorrect:

    for (int i = 0; i < rows; i++)

In our row-building approach, the outer loop must iterate through
the original columns.

Correct:

    for (int i = 0; i < cols; i++)

MISTAKE 2 — USING THE WRONG INNER LOOP BOUNDARY

Incorrect:

    for (int j = 0; j < cols; j++)

Correct:

    for (int j = 0; j < rows; j++)

We need to collect all elements from the current original column.

MISTAKE 3 — ACCESSING matrix[i][j] INSTEAD OF matrix[j][i]

Our current loop arrangement requires:

    matrix[j][i]

Using matrix[i][j] with these loop boundaries can produce incorrect
results or out-of-range access for rectangular matrices.

MISTAKE 4 — DECLARING v OUTSIDE THE OUTER LOOP WITHOUT CLEARING IT

This causes elements from previous columns to remain in the vector.

Declare a fresh vector inside the outer loop, as in your solution.

MISTAKE 5 — CONFUSING ROW-WISE AND COLUMN-WISE TRAVERSAL

Ordinary row-wise traversal:

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // matrix[i][j]
        }
    }

Our transpose-building traversal:

    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            // matrix[j][i]
        }
    }

MISTAKE 6 — ASSUMING THE OUTPUT HAS THE SAME DIMENSIONS

This is not always true.

For a rectangular matrix:

    R x C -> C x R

MISTAKE 7 — THINKING TRANSPOSE MEANS REVERSING ROWS

Transpose does not simply reverse the order of rows.

It swaps row and column positions.

===============================================================================
18. INTERVIEW QUESTIONS AND ANSWERS
===============================================================================

Q1. What is a matrix transpose?

Answer:

A transpose is a matrix transformation in which rows become columns
and columns become rows.

The element at A[i][j] moves to T[j][i].

------------------------------------------------------------

Q2. What happens to the dimensions after transposition?

Answer:

An R x C matrix becomes a C x R matrix.

------------------------------------------------------------

Q3. Why does the outer loop run over columns?

Answer:

Because every original column becomes one complete row in the
transposed matrix.

------------------------------------------------------------

Q4. Why does the inner loop run over rows?

Answer:

Because we need to collect all elements from the current original
column, moving from its first row to its last row.

------------------------------------------------------------

Q5. Why do we access matrix[j][i]?

Answer:

Because we keep the original column fixed at i and move through
the original rows using j.

This collects one complete column.

------------------------------------------------------------

Q6. Why is vector<int> v declared inside the outer loop?

Answer:

Every outer-loop iteration creates a different row in the result.

A fresh vector ensures that every new row starts empty and does not
contain elements from previous iterations.

------------------------------------------------------------

Q7. What is the time complexity?

Answer:

O(R * C), because every element of the original matrix is visited
exactly once.

------------------------------------------------------------

Q8. What is the space complexity?

Answer:

O(R * C) for the returned matrix.

The temporary vector uses O(R) additional storage.

------------------------------------------------------------

Q9. Can we transpose a square matrix in-place?

Answer:

Yes. We can swap elements across the main diagonal.

For each i, swap matrix[i][j] with matrix[j][i], considering only
j > i.

This takes O(N^2) time and O(1) auxiliary space.

------------------------------------------------------------

Q10. Can the same simple in-place swapping approach be used for
     rectangular matrices?

Answer:

No. A rectangular transpose changes the matrix dimensions, so the
simple square-matrix diagonal swapping technique does not directly
apply.

------------------------------------------------------------

Q11. What is the difference between row-wise and column-wise
     traversal?

Answer:

Row-wise traversal fixes a row and iterates through its columns.

Column-wise traversal fixes a column and iterates through its rows.

------------------------------------------------------------

Q12. Is the transpose of a transpose equal to the original matrix?

Answer:

Yes.

Mathematically:

    (A^T)^T = A

Transposing a matrix twice restores its original arrangement.

------------------------------------------------------------

Q13. Does transposition change the values in the matrix?

Answer:

No. It only changes their positions.

Every original element appears exactly once in the result.

------------------------------------------------------------

Q14. Why do we pass the matrix by reference?

Answer:

To avoid copying the entire input matrix when calling the function.

------------------------------------------------------------

Q15. Is our implementation optimal?

Answer:

It performs O(R * C) element visits, which is optimal because every
input element must be processed.

It uses O(R * C) space for the resulting matrix, which is necessary
for the returned output in this general approach.

===============================================================================
19. PATTERNS TO REMEMBER
===============================================================================

PATTERN 1 — ROW-WISE TRAVERSAL

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j];
        }
    }

PATTERN 2 — COLUMN-WISE TRAVERSAL

    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            cout << matrix[j][i];
        }
    }

PATTERN 3 — TRANSPOSE USING A NEW MATRIX

    vector<vector<int>> ans;

    for (int i = 0; i < cols; i++) {

        vector<int> v;

        for (int j = 0; j < rows; j++) {
            v.push_back(matrix[j][i]);
        }

        ans.push_back(v);
    }

PATTERN 4 — DIRECT INDEX MAPPING

    ans[j][i] = matrix[i][j];

THE MOST IMPORTANT THING TO REMEMBER:

    Transpose = Swap the row and column indices.

    matrix[i][j] -> ans[j][i]

===============================================================================
20. FINAL ACCEPTED SOLUTION — YOUR IMPLEMENTATION
===============================================================================

This is your original accepted approach.

No unnecessary changes are required.

===============================================================================
*/

class Solution {
public:
    vector<vector<int>> transpose(vector<vector<int>>& matrix) {

        // Store the dimensions of the original matrix.
        int rows = matrix.size();
        int cols = matrix[0].size();

        // Store the transposed matrix.
        vector<vector<int>> ans;

        // Every original column will become one row in the result.
        for (int i = 0; i < cols; i++) {

            // Create a fresh vector for the current transposed row.
            vector<int> v;

            // Collect all elements from the current original column.
            for (int j = 0; j < rows; j++) {

                // Swap the row and column indices.
                v.push_back(matrix[j][i]);
            }

            // Add the completed row to the answer matrix.
            ans.push_back(v);
        }

        // Return the completed transposed matrix.
        return ans;
    }
};

/*
===============================================================================
21. FINAL REVISION SUMMARY
===============================================================================

PROBLEM:
    LeetCode 867 — Transpose Matrix

CORE CONCEPT:
    Convert original columns into rows.

MOST IMPORTANT FORMULA:

    matrix[i][j] -> ans[j][i]

DIMENSIONS:

    R x C -> C x R

LOOP STRUCTURE:

    Outer loop -> cols
    Inner loop -> rows

ELEMENT ACCESS:

    matrix[j][i]

TEMPORARY VECTOR:

    Declare vector<int> v inside the outer loop.

TIME COMPLEXITY:

    O(R * C)

OUTPUT SPACE:

    O(R * C)

AUXILIARY SPACE:

    O(R), excluding the returned output matrix.

KEY LEARNING:

    When we fix a column and move through its rows, we collect
    exactly one row of the transposed matrix.

===============================================================================
                    END OF REVISION DOCUMENT
===============================================================================
*/
