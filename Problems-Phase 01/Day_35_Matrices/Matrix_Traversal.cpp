
/*
===============================================================================
                    DSA PROBLEM REVISION DOCUMENT
===============================================================================

PROBLEM 01: TWO-DIMENSIONAL ARRAY TRAVERSAL
PLATFORM: GeeksforGeeks
DIFFICULTY: Easy
TOPIC: Matrices / 2D Arrays / Matrix Traversal
PATTERN: Row-wise Traversal using Nested Loops
LANGUAGE: C++

STATUS: SOLVED

===============================================================================
1. PROBLEM UNDERSTANDING
===============================================================================

We are given a two-dimensional matrix containing elements arranged in rows
and columns.

Our task is to print all elements of the matrix row by row.

We must print:
    - Every element of the first row.
    - Every element of the second row.
    - Every element of the third row.
    - Continue until all rows have been traversed.

A newline is printed after completing each row.

EXAMPLE:

Input Matrix:

    10 20 30
    40 50 60
    70 80 90

Expected Output:

    10 20 30
    40 50 60
    70 80 90

===============================================================================
2. INITIAL OBSERVATIONS AND UNDERSTANDING
===============================================================================

A matrix is a two-dimensional arrangement of elements organized into rows
and columns.

For example:

    matrix = {
        {10, 20, 30},
        {40, 50, 60},
        {70, 80, 90}
    };

This matrix has:

    Number of rows    = 3
    Number of columns = 3
    Total elements    = 9

IMPORTANT:

In C++, when working with:

    vector<vector<int>> matrix;

We can determine its dimensions using:

    matrix.size();

This returns the number of rows.

Similarly:

    matrix[0].size();

This returns the number of elements in the first row, which represents
the number of columns in a rectangular matrix.

For our example:

    matrix.size()       = 3
    matrix[0].size()    = 3

Therefore, the matrix dimensions are 3 x 3.

IMPORTANT NOTE:

matrix[0].size() assumes that the matrix contains at least one row.

For a rectangular matrix, every row has the same number of columns.

===============================================================================
3. MATRIX INDEXING
===============================================================================

Matrix indexing in C++ starts from ZERO.

Consider:

    matrix = {
        {10, 20, 30},
        {40, 50, 60},
        {70, 80, 90}
    };

The indexing looks like this:

              COLUMN
             0   1   2

    ROW  0  10  20  30
         1  40  50  60
         2  70  80  90

To access an element, we use:

    matrix[row][column]

Examples:

    matrix[0][0] = 10
    matrix[0][1] = 20
    matrix[0][2] = 30

    matrix[1][0] = 40
    matrix[1][1] = 50
    matrix[1][2] = 60

    matrix[2][0] = 70
    matrix[2][1] = 80
    matrix[2][2] = 90

IMPORTANT:

    First index  = Row
    Second index = Column

This is the foundation of accessing elements in a 2D matrix.

===============================================================================
4. IDENTIFYING THE APPROPRIATE APPROACH
===============================================================================

We need to print every element of the matrix.

Since the matrix has two dimensions, we need to traverse:

    1. All rows.
    2. All columns inside each row.

Therefore, we use NESTED LOOPS.

OUTER LOOP:
    Controls the rows.

INNER LOOP:
    Controls the columns.

WHY?

Consider a matrix with 3 rows and 4 columns.

We want to:

    - Visit all four elements of row 0.
    - Move to row 1 and visit all four elements.
    - Move to row 2 and visit all four elements.

Therefore, the outer loop controls the rows, while the inner loop
traverses the columns of the current row.

===============================================================================
5. IMPLEMENTATION AND LINE-BY-LINE EXPLANATION
===============================================================================

OUR ORIGINAL IMPLEMENTATION:

    int rows = mat.size();
    int columns = mat[0].size();

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < columns; j++) {

            cout << mat[i][j] << " ";

        }

        cout << "\n";
    }

EXPLANATION:

STEP 1:

    int rows = mat.size();

We calculate the total number of rows in the matrix.

STEP 2:

    int columns = mat[0].size();

We calculate the number of columns using the first row.

STEP 3:

    for (int i = 0; i < rows; i++)

The outer loop starts at row index 0 and continues until all rows
have been traversed.

The variable i represents the current row index.

STEP 4:

    for (int j = 0; j < columns; j++)

The inner loop starts at column index 0 and traverses every column
of the current row.

The variable j represents the current column index.

STEP 5:

    cout << mat[i][j] << " ";

We access and print the element at the current row and column.

STEP 6:

    cout << "\n";

Once the inner loop finishes, we have printed every element of the
current row.

We print a newline to begin printing the next row.

===============================================================================
6. COMPLETE DRY RUN
===============================================================================

INPUT MATRIX:

    10 20 30
    40 50 60
    70 80 90

ROWS = 3
COLUMNS = 3

INITIAL STATE:

    i = 0

FIRST OUTER LOOP ITERATION:

    i = 0

The inner loop starts.

    j = 0

    mat[0][0] = 10

    Print: 10

    j = 1

    mat[0][1] = 20

    Print: 20

    j = 2

    mat[0][2] = 30

    Print: 30

Now j becomes 3.

Since 3 is not less than columns (3), the inner loop terminates.

A newline is printed.

Output so far:

    10 20 30

SECOND OUTER LOOP ITERATION:

    i = 1

The inner loop starts again.

    j = 0

    mat[1][0] = 40

    Print: 40

    j = 1

    mat[1][1] = 50

    Print: 50

    j = 2

    mat[1][2] = 60

    Print: 60

The inner loop terminates.

A newline is printed.

Output so far:

    10 20 30
    40 50 60

THIRD OUTER LOOP ITERATION:

    i = 2

The inner loop starts again.

    j = 0

    mat[2][0] = 70

    Print: 70

    j = 1

    mat[2][1] = 80

    Print: 80

    j = 2

    mat[2][2] = 90

    Print: 90

The inner loop terminates.

A newline is printed.

Now i becomes 3.

Since 3 is not less than rows (3), the outer loop terminates.

FINAL OUTPUT:

    10 20 30
    40 50 60
    70 80 90

===============================================================================
7. UNDERSTANDING RECTANGULAR MATRICES
===============================================================================

Our approach is not limited to square matrices.

It also works for rectangular matrices.

Consider a matrix with 2 rows and 4 columns:

    matrix = {
        {1, 2, 3, 4},
        {5, 6, 7, 8}
    };

Dimensions:

    rows = 2
    columns = 4

OUTER LOOP:

    i = 0
    i = 1

INNER LOOP:

    j = 0
    j = 1
    j = 2
    j = 3

For the first row:

    mat[0][0] = 1
    mat[0][1] = 2
    mat[0][2] = 3
    mat[0][3] = 4

For the second row:

    mat[1][0] = 5
    mat[1][1] = 6
    mat[1][2] = 7
    mat[1][3] = 8

OUTPUT:

    1 2 3 4
    5 6 7 8

Total elements printed:

    2 x 4 = 8

This confirms that our approach works for rectangular matrices.

===============================================================================
8. TIME AND SPACE COMPLEXITY ANALYSIS
===============================================================================

Let:

    R = Number of rows
    C = Number of columns

TIME COMPLEXITY:

The outer loop executes R times.

For every outer loop iteration, the inner loop executes C times.

Therefore:

    Total iterations = R x C

TIME COMPLEXITY:

    O(R x C)

If the matrix is square and has N rows and N columns:

    O(N x N) = O(N^2)

AUXILIARY SPACE COMPLEXITY:

We are not creating any additional array, vector, or data structure.

We are only using two loop variables:

    i
    j

Therefore:

    O(1)

IMPORTANT:

The output is written directly to the console. We are not storing the
output in another matrix.

===============================================================================
9. EDGE CASES
===============================================================================

CASE 1: A SINGLE ELEMENT

    matrix = {
        {5}
    };

Output:

    5

Our nested loops correctly handle this case.

CASE 2: A SINGLE ROW

    matrix = {
        {1, 2, 3, 4, 5}
    };

Output:

    1 2 3 4 5

The outer loop executes once, and the inner loop executes five times.

CASE 3: A SINGLE COLUMN

    matrix = {
        {1},
        {2},
        {3},
        {4}
    };

Output:

    1
    2
    3
    4

The outer loop executes four times, and the inner loop executes once
for each row.

CASE 4: RECTANGULAR MATRIX

    matrix = {
        {1, 2, 3, 4},
        {5, 6, 7, 8}
    };

Output:

    1 2 3 4
    5 6 7 8

Our implementation handles this correctly.

CASE 5: EMPTY MATRIX

If the matrix is empty, accessing:

    mat[0].size()

would be invalid.

However, if the problem guarantees a non-empty matrix, we do not need
an additional empty-matrix check.

For a more defensive implementation, check whether mat is empty
before accessing its first row.

===============================================================================
10. COMMON MISTAKES AND THINGS TO REMEMBER
===============================================================================

MISTAKE 1:

Using:

    mat[i][j]

without understanding the indexing.

Remember:

    i = Row
    j = Column

MISTAKE 2:

Using the wrong loop boundaries.

Correct:

    i < rows
    j < columns

MISTAKE 3:

Putting the newline inside the inner loop.

If we write:

    for (int j = 0; j < columns; j++) {
        cout << mat[i][j] << "\n";
    }

Every element will be printed on a separate line.

We want the newline after completing an entire row.

MISTAKE 4:

Assuming every matrix is square.

A matrix can have different numbers of rows and columns.

Always calculate both dimensions independently.

MISTAKE 5:

Confusing row-wise and column-wise traversal.

Row-wise:

    mat[i][j]

Column-wise:

    mat[j][i]

The indexing order depends on which dimension the outer loop controls.

===============================================================================
11. INTERVIEW QUESTIONS AND ANSWERS
===============================================================================

Q1. Why do we use nested loops for matrix traversal?

ANSWER:

A matrix contains two dimensions: rows and columns.

Nested loops allow us to traverse both dimensions systematically.

Q2. Why does the outer loop control rows?

ANSWER:

We want to complete one entire row before moving to the next row.

Therefore, the outer loop selects the current row, and the inner loop
traverses its columns.

Q3. What does matrix.size() return?

ANSWER:

It returns the number of rows in a vector of vectors.

Q4. What does matrix[0].size() return?

ANSWER:

It returns the number of elements in the first row.

For a rectangular matrix, this is the number of columns.

Q5. What is the time complexity?

ANSWER:

O(R x C), because every matrix element is visited exactly once.

Q6. What is the auxiliary space complexity?

ANSWER:

O(1), because no additional data structure is used.

Q7. Can this approach work for rectangular matrices?

ANSWER:

Yes. We independently calculate the number of rows and columns.

Q8. What changes if we want column-wise traversal?

ANSWER:

We make the outer loop control columns and the inner loop control rows.

We access elements using:

    mat[j][i]

===============================================================================
12. ALTERNATIVE APPROACHES
===============================================================================

For basic row-wise traversal, nested loops are the standard approach.

An alternative is to use range-based loops:

    for (const auto& row : mat) {
        for (const auto& element : row) {
            cout << element << " ";
        }
        cout << "\n";
    }

This also performs row-wise traversal.

However, understanding index-based traversal is particularly important
because many interview problems require manipulating row and column
indices.

===============================================================================
13. FINAL APPROACH SUMMARY
===============================================================================

PATTERN:

    Nested loops for 2D matrix traversal.

LOGIC:

    1. Calculate the number of rows.
    2. Calculate the number of columns.
    3. Use an outer loop for rows.
    4. Use an inner loop for columns.
    5. Access elements using mat[i][j].
    6. Print a newline after completing each row.

TIME COMPLEXITY:

    O(R x C)

AUXILIARY SPACE:

    O(1)

KEY TAKEAWAY:

    Outer loop = Rows
    Inner loop = Columns

    matrix[i][j] = Element at row i and column j

===============================================================================
14. FINAL ACCEPTED IMPLEMENTATION
===============================================================================
*/

class Solution {
public:
    void twoDimensional(vector<vector<int>>& mat) {

        // Calculate the total number of rows.
        int rows = mat.size();

        // Calculate the total number of columns.
        int columns = mat[0].size();

        // Traverse the matrix row by row.
        for (int i = 0; i < rows; i++) {

            // Traverse every column of the current row.
            for (int j = 0; j < columns; j++) {

                // Print the current matrix element.
                cout << mat[i][j] << " ";
            }

            // Move to the next line after completing the current row.
            cout << "\n";
        }
    }
};

/*
===============================================================================
                         END OF PROBLEM 01
===============================================================================

REVISION CHECKLIST:

[✓] Understood 2D matrix representation.
[✓] Understood row and column indexing.
[✓] Learned matrix.size() and matrix[0].size().
[✓] Understood nested loops.
[✓] Implemented row-wise traversal.
[✓] Completed a detailed dry run.
[✓] Understood rectangular matrix traversal.
[✓] Analyzed time and auxiliary space complexity.
[✓] Discussed edge cases.
[✓] Reviewed common mistakes.
[✓] Reviewed interview questions.

PERSONAL LEARNING NOTE:

The important foundation established through this problem is that a
two-dimensional matrix can be traversed systematically using nested loops.

The outer loop controls rows, and the inner loop controls columns.

This understanding will be reused in column-wise traversal, diagonal
traversal, matrix searching, matrix rotation, and other matrix problems.

===============================================================================
*/
