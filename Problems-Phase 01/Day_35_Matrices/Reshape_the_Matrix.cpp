
/*
===============================================================================
                  LEETCODE 566 — RESHAPE THE MATRIX
===============================================================================

PROBLEM LINK:
https://leetcode.com/problems/reshape-the-matrix/

TOPIC:
- Two-Dimensional Arrays
- Matrices
- Matrix Traversal
- Matrix Transformation
- Flattening a Matrix
- 1D Array and 2D Array Conversion
- Index Mapping
- Nested Loops
- Vector of Vectors

DIFFICULTY:
Easy

===============================================================================
1. PROBLEM UNDERSTANDING
===============================================================================

We are given:

    1. A 2D matrix named 'mat'.
    2. An integer 'r', representing the required number of rows.
    3. An integer 'c', representing the required number of columns.

Our task is to reshape the original matrix into a new matrix having
'r' rows and 'c' columns.

IMPORTANT:

Reshaping means changing the dimensions or structure of the matrix
without changing:

    - The number of elements.
    - The values of the elements.
    - The original row-wise ordering of the elements.

In other words, we reorganize the same elements into a different
matrix shape.

If the requested dimensions are not possible, we must return the
original matrix.

EXAMPLE:

Original matrix:

    1  2
    3  4

Original dimensions:

    2 x 2

Requested dimensions:

    r = 1
    c = 4

Reshaped matrix:

    1  2  3  4

The elements remain in their original row-wise order.

Another example:

Original matrix:

    1  2  3  4

Original dimensions:

    1 x 4

Requested dimensions:

    r = 2
    c = 2

Reshaped matrix:

    1  2
    3  4

Again, the values and their row-wise ordering remain unchanged.

===============================================================================
2. THE MOST IMPORTANT OBSERVATION — ELEMENT COUNT
===============================================================================

Before implementing anything, we must determine whether reshaping
is even possible.

Suppose the original matrix has:

    rows = R
    cols = C

Its total number of elements is:

    R * C

The requested matrix has:

    r rows
    c columns

Its required number of elements is:

    r * c

For reshaping to be possible:

    R * C == r * c

WHY?

Because reshaping does not create or remove elements.

It only changes their arrangement.

EXAMPLE 1:

Original dimensions:

    2 x 3

Total elements:

    2 * 3 = 6

Requested dimensions:

    3 x 2

Required elements:

    3 * 2 = 6

Reshaping is possible.

EXAMPLE 2:

Original dimensions:

    2 x 3

Total elements:

    2 * 3 = 6

Requested dimensions:

    4 x 2

Required elements:

    4 * 2 = 8

Reshaping is impossible because we only have 6 elements but need
8 positions.

EXAMPLE 3:

Original dimensions:

    3 x 4

Total elements:

    3 * 4 = 12

Requested dimensions:

    2 x 6

Required elements:

    2 * 6 = 12

Reshaping is possible.

CORE CONDITION:

    rows * cols == r * c

If this condition is false, return the original matrix.

OUR CODE:

    if (rows * cols != r * c) {
        return mat;
    }

This check must happen before attempting to construct the result.

===============================================================================
3. UNDERSTANDING THE ORIGINAL MATRIX DIMENSIONS
===============================================================================

Our implementation begins with:

    int rows = mat.size();
    int cols = mat[0].size();

Explanation:

    mat.size()

Returns the number of rows in the original matrix.

    mat[0].size()

Returns the number of columns in the first row.

For this problem, we assume the matrix is non-empty and rectangular
according to the problem constraints.

Example:

    mat = {
        {1, 2, 3},
        {4, 5, 6}
    };

Then:

    rows = 2
    cols = 3

Total elements:

    rows * cols = 6

===============================================================================
4. UNDERSTANDING THE CORE CHALLENGE
===============================================================================

The most important part of this problem is not merely changing
the dimensions.

The actual challenge is:

    HOW DO WE PLACE EACH ELEMENT IN THE CORRECT POSITION IN THE
    NEW MATRIX?

Consider:

    Original matrix:

        1  2  3
        4  5  6

Requested dimensions:

    r = 3
    c = 2

Expected result:

        1  2
        3  4
        5  6

Notice that the elements are taken row by row.

The original matrix is read in this order:

    1 -> 2 -> 3 -> 4 -> 5 -> 6

The new matrix must preserve exactly this order.

This leads us to the main idea of our solution:

    STEP 1: Flatten the original matrix into a 1D vector.

    STEP 2: Build the new matrix using the flattened vector.

This is the approach used in your accepted implementation.

===============================================================================
5. APPROACH — FLATTEN FIRST, THEN RESHAPE
===============================================================================

Our solution uses an intermediate one-dimensional vector named 'temp'.

    vector<int> temp;

This vector stores all elements of the original matrix in row-major
order.

What is row-major order?

It means reading the matrix from left to right, row by row, starting
from the first row.

For example:

    Original:

        1  2  3
        4  5  6

Row-major sequence:

    1, 2, 3, 4, 5, 6

We first collect these elements in 'temp'.

Then we use the elements of 'temp' to construct the required
'r x c' matrix.

THE COMPLETE APPROACH:

    Original 2D Matrix
           |
           v
    Flatten into 1D Vector
           |
           v
    temp = {1, 2, 3, 4, 5, 6}
           |
           v
    Construct New Matrix
           |
           v
    Reshaped 2D Matrix

This separates the problem into two simple operations:

    1. Extract elements.
    2. Rebuild the matrix.

===============================================================================
6. STEP 1 — CREATE THE RESULT MATRIX AND TEMPORARY VECTOR
===============================================================================

Our code:

    vector<vector<int>> ans;
    vector<int> temp;

Explanation:

    ans

This is the final two-dimensional matrix.

It will contain the reshaped result.

Initially:

    ans = {}

    temp

This is a one-dimensional vector.

It will temporarily store all elements of the original matrix.

Initially:

    temp = {}

Why do we need 'temp'?

Because it allows us to separate the original matrix's structure
from the new matrix's structure.

Once the elements are flattened, we can rebuild them using any
valid requested dimensions.

===============================================================================
7. STEP 2 — FLATTEN THE ORIGINAL MATRIX
===============================================================================

Our implementation:

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {
            temp.push_back(mat[i][j]);
        }
    }

Let's understand this carefully.

OUTER LOOP:

    for (int i = 0; i < rows; i++)

The outer loop visits every original row.

INNER LOOP:

    for (int j = 0; j < cols; j++)

The inner loop visits every column of the current row.

ELEMENT ACCESS:

    mat[i][j]

Here:

    i = Current row.
    j = Current column.

We insert each element into the temporary vector:

    temp.push_back(mat[i][j]);

Example:

    mat = {
        {1, 2, 3},
        {4, 5, 6}
    };

INITIAL STATE:

    temp = {}

FIRST OUTER ITERATION:

    i = 0

    j = 0:
        mat[0][0] = 1

        temp = {1}

    j = 1:
        mat[0][1] = 2

        temp = {1, 2}

    j = 2:
        mat[0][2] = 3

        temp = {1, 2, 3}

SECOND OUTER ITERATION:

    i = 1

    j = 0:
        mat[1][0] = 4

        temp = {1, 2, 3, 4}

    j = 1:
        mat[1][1] = 5

        temp = {1, 2, 3, 4, 5}

    j = 2:
        mat[1][2] = 6

        temp = {1, 2, 3, 4, 5, 6}

FINAL TEMPORARY VECTOR:

    temp = {1, 2, 3, 4, 5, 6}

IMPORTANT:

The order is preserved because:

    - The outer loop processes rows from top to bottom.
    - The inner loop processes columns from left to right.

This is row-major traversal.

===============================================================================
8. WHY NOT USE COLUMN-WISE TRAVERSAL WHILE FLATTENING?
===============================================================================

This was an important point in our problem discussion.

Consider:

    Original matrix:

        1  2  3
        4  5  6

Correct row-major sequence:

    1, 2, 3, 4, 5, 6

Now suppose we traverse column by column.

Column 1:

    1, 4

Column 2:

    2, 5

Column 3:

    3, 6

The resulting sequence becomes:

    1, 4, 2, 5, 3, 6

If we reshape this sequence into a 3 x 2 matrix:

    1  4
    2  5
    3  6

This is not the required result.

It is effectively the same arrangement produced by transposing
the original 2 x 3 matrix.

The important distinction:

    TRANSPOSE:

        Changes the row-column positions of elements.

    RESHAPE:

        Preserves the row-major sequence and changes only the
        dimensions of the matrix.

Therefore, for this problem, we must flatten row by row.

===============================================================================
9. STEP 3 — REBUILD THE MATRIX
===============================================================================

After flattening:

    temp = {1, 2, 3, 4, 5, 6}

Now we need to construct a matrix with:

    r = 3
    c = 2

Our code:

    for (int i = 0; i < r; i++) {

        vector<int> v;

        for (int j = 0; j < c; j++) {

            int index = i * c + j;

            v.push_back(temp[index]);
        }

        ans.push_back(v);
    }

Let's break this into smaller parts.

OUTER LOOP:

    for (int i = 0; i < r; i++)

Why does it run until r?

Because the new matrix must contain exactly r rows.

Every outer-loop iteration constructs one new row.

TEMPORARY VECTOR:

    vector<int> v;

Creates an empty vector for the current output row.

INNER LOOP:

    for (int j = 0; j < c; j++)

Why does it run until c?

Because every new row must contain exactly c elements.

INDEX CALCULATION:

    int index = i * c + j;

This is the most important line of the entire solution.

We will study it in detail in the next section.

ELEMENT INSERTION:

    v.push_back(temp[index]);

Retrieves the correct element from the flattened vector and inserts
it into the current new row.

AFTER THE INNER LOOP:

    ans.push_back(v);

The current row is complete, so we insert it into the final matrix.

===============================================================================
10. THE MOST IMPORTANT PART — UNDERSTANDING index = i * c + j
===============================================================================

This is the key mathematical concept of this problem.

Our code:

    int index = i * c + j;

Let's understand WHY this formula works.

Suppose the requested dimensions are:

    r = 3
    c = 2

The new matrix will be:

    _  _
    _  _
    _  _

We can identify every position using:

    i = Row index in the NEW matrix.
    j = Column index in the NEW matrix.

Consider the following positions:

    New matrix position (0, 0)
    New matrix position (0, 1)
    New matrix position (1, 0)
    New matrix position (1, 1)
    New matrix position (2, 0)
    New matrix position (2, 1)

Their corresponding flattened indices must be:

    0, 1, 2, 3, 4, 5

Why?

Because the flattened vector is:

    temp = {1, 2, 3, 4, 5, 6}

Now let's derive the formula.

-----------------------------------------
PART A — UNDERSTANDING THE ROW INDEX
-----------------------------------------

Suppose we are building row 0.

    i = 0

There are no previous rows.

So the first element of this row starts at index 0.

Now suppose we are building row 1.

    i = 1

Before reaching row 1, we have already filled one complete row.

Each row contains c elements.

Therefore, we have skipped:

    1 * c elements.

The first element of row 1 is at:

    1 * c = 2

Now suppose we are building row 2.

    i = 2

Before reaching row 2, we have already filled two complete rows.

Each row contains c elements.

Therefore, we have skipped:

    2 * c = 4 elements.

The first element of row 2 is at:

    2 * c = 4

GENERAL RULE:

    Number of elements in previous rows = i * c

-----------------------------------------
PART B — UNDERSTANDING THE COLUMN INDEX
-----------------------------------------

After finding the starting index of the current row, we need to
move to the required column.

The column index is j.

Therefore:

    Starting index of current row = i * c

    Offset within current row = j

Combining them:

    index = i * c + j

THIS IS THE FORMULA:

    index = i * c + j

-----------------------------------------
PART C — COMPLETE INDEX TABLE
-----------------------------------------

For:

    r = 3
    c = 2

We get:

    i = 0, j = 0:

        index = 0 * 2 + 0
              = 0

    i = 0, j = 1:

        index = 0 * 2 + 1
              = 1

    i = 1, j = 0:

        index = 1 * 2 + 0
              = 2

    i = 1, j = 1:

        index = 1 * 2 + 1
              = 3

    i = 2, j = 0:

        index = 2 * 2 + 0
              = 4

    i = 2, j = 1:

        index = 2 * 2 + 1
              = 5

TABLE:

    New Position       Formula       Index

       (0, 0)          0 * 2 + 0       0
       (0, 1)          0 * 2 + 1       1
       (1, 0)          1 * 2 + 0       2
       (1, 1)          1 * 2 + 1       3
       (2, 0)          2 * 2 + 0       4
       (2, 1)          2 * 2 + 1       5

Therefore:

    New matrix:

        temp[0]  temp[1]
        temp[2]  temp[3]
        temp[4]  temp[5]

Which becomes:

        1  2
        3  4
        5  6

IMPORTANT FORMULA TO REMEMBER:

    index = i * c + j

Here, c is the NUMBER OF COLUMNS IN THE NEW MATRIX.

Do not accidentally use the original number of columns.

===============================================================================
11. COMPLETE DRY RUN — EXAMPLE 1
===============================================================================

INPUT:

    mat = {
        {1, 2, 3},
        {4, 5, 6}
    };

    r = 3;
    c = 2;

STEP 1 — ORIGINAL DIMENSIONS:

    rows = mat.size() = 2
    cols = mat[0].size() = 3

STEP 2 — CHECK WHETHER RESHAPING IS POSSIBLE:

    Original elements:

        rows * cols
        = 2 * 3
        = 6

    Required elements:

        r * c
        = 3 * 2
        = 6

Since:

    6 == 6

Reshaping is possible.

STEP 3 — INITIALIZE VECTORS:

    ans = {}

    temp = {}

STEP 4 — FLATTEN THE ORIGINAL MATRIX:

    Original:

        1  2  3
        4  5  6

    Row-wise traversal:

        mat[0][0] = 1
        mat[0][1] = 2
        mat[0][2] = 3

        mat[1][0] = 4
        mat[1][1] = 5
        mat[1][2] = 6

    Final:

        temp = {1, 2, 3, 4, 5, 6}

STEP 5 — CONSTRUCT THE NEW MATRIX:

Requested dimensions:

    3 x 2

-----------------------------------------
OUTER ITERATION 1
-----------------------------------------

    i = 0

Create:

    v = {}

INNER LOOP:

    j = 0

    index = i * c + j
          = 0 * 2 + 0
          = 0

    temp[0] = 1

    v = {1}

Next:

    j = 1

    index = 0 * 2 + 1
          = 1

    temp[1] = 2

    v = {1, 2}

Inner loop ends.

Insert:

    ans.push_back(v)

Now:

    ans = {
        {1, 2}
    }

-----------------------------------------
OUTER ITERATION 2
-----------------------------------------

    i = 1

Create a fresh vector:

    v = {}

INNER LOOP:

    j = 0

    index = 1 * 2 + 0
          = 2

    temp[2] = 3

    v = {3}

Next:

    j = 1

    index = 1 * 2 + 1
          = 3

    temp[3] = 4

    v = {3, 4}

Insert:

    ans = {
        {1, 2},
        {3, 4}
    }

-----------------------------------------
OUTER ITERATION 3
-----------------------------------------

    i = 2

Create a fresh vector:

    v = {}

INNER LOOP:

    j = 0

    index = 2 * 2 + 0
          = 4

    temp[4] = 5

    v = {5}

Next:

    j = 1

    index = 2 * 2 + 1
          = 5

    temp[5] = 6

    v = {5, 6}

Insert:

    ans = {
        {1, 2},
        {3, 4},
        {5, 6}
    }

STEP 6 — RETURN THE RESULT:

    return ans;

FINAL OUTPUT:

        1  2
        3  4
        5  6

===============================================================================
12. COMPLETE DRY RUN — EXAMPLE 2
===============================================================================

INPUT:

    mat = {
        {1, 2},
        {3, 4},
        {5, 6}
    };

    r = 2;
    c = 3;

Original dimensions:

    rows = 3
    cols = 2

Total original elements:

    3 * 2 = 6

Required elements:

    2 * 3 = 6

Reshaping is possible.

STEP 1 — FLATTEN:

    temp = {1, 2, 3, 4, 5, 6}

STEP 2 — BUILD A 2 x 3 MATRIX:

-----------------------------------------
ROW 0
-----------------------------------------

    i = 0

    j = 0:
        index = 0 * 3 + 0 = 0
        temp[0] = 1

    j = 1:
        index = 0 * 3 + 1 = 1
        temp[1] = 2

    j = 2:
        index = 0 * 3 + 2 = 2
        temp[2] = 3

    v = {1, 2, 3}

    ans = {
        {1, 2, 3}
    }

-----------------------------------------
ROW 1
-----------------------------------------

    i = 1

    j = 0:
        index = 1 * 3 + 0 = 3
        temp[3] = 4

    j = 1:
        index = 1 * 3 + 1 = 4
        temp[4] = 5

    j = 2:
        index = 1 * 3 + 2 = 5
        temp[5] = 6

    v = {4, 5, 6}

    ans = {
        {1, 2, 3},
        {4, 5, 6}
    }

FINAL OUTPUT:

        1  2  3
        4  5  6

Notice that the original matrix was 3 x 2 and the result is 2 x 3.

The row-major element sequence remained:

    1, 2, 3, 4, 5, 6

===============================================================================
13. COMPLETE DRY RUN — EXAMPLE 3 (RESHAPING IMPOSSIBLE)
===============================================================================

INPUT:

    mat = {
        {1, 2, 3},
        {4, 5, 6}
    };

    r = 4;
    c = 2;

Original dimensions:

    rows = 2
    cols = 3

Original element count:

    2 * 3 = 6

Requested element count:

    4 * 2 = 8

Check:

    6 != 8

Therefore:

    if (rows * cols != r * c)

The condition is true.

The function immediately executes:

    return mat;

FINAL OUTPUT:

        1  2  3
        4  5  6

IMPORTANT:

The flattening and rebuilding loops never execute in this case.

We avoid unnecessary work because reshaping is impossible.

===============================================================================
14. IMPORTANT CONFUSION — DO WE NEED TO CHECK WHETHER THE
    ORIGINAL DIMENSIONS ALREADY MATCH THE REQUESTED DIMENSIONS?
===============================================================================

During our discussion, we considered an additional condition:

    if (rows == r && cols == c) {
        return mat;
    }

Would this be correct?

YES.

If the original dimensions already match the requested dimensions,
returning the original matrix is perfectly valid.

But is this condition necessary?

NO.

WHY?

Because our existing algorithm handles this case correctly.

Suppose:

    Original dimensions:

        rows = 2
        cols = 3

    Requested dimensions:

        r = 2
        c = 3

Our element-count check passes:

    2 * 3 == 2 * 3

We flatten the matrix:

    temp = {1, 2, 3, 4, 5, 6}

Then rebuild it with exactly the same dimensions:

    r = 2
    c = 3

The result is:

        1  2  3
        4  5  6

This is identical to the original matrix.

Therefore, the additional dimension-equality condition is redundant.

IMPORTANT DISTINCTION:

    Element-count equality:

        rows * cols == r * c

    This is necessary to determine whether reshaping is possible.

    Dimension equality:

        rows == r && cols == c

    This is optional because the existing algorithm already handles
    that situation correctly.

===============================================================================
15. WHY DO WE DECLARE vector<int> v INSIDE THE OUTER LOOP?
===============================================================================

Our rebuilding code:

    for (int i = 0; i < r; i++) {

        vector<int> v;

        for (int j = 0; j < c; j++) {

            int index = i * c + j;

            v.push_back(temp[index]);
        }

        ans.push_back(v);
    }

Every outer-loop iteration represents one new row.

Therefore, each new row must begin with an empty vector.

Example:

    temp = {1, 2, 3, 4, 5, 6}

    r = 3
    c = 2

FIRST ITERATION:

    i = 0

    v = {}

    After inner loop:

    v = {1, 2}

    Insert into ans.

SECOND ITERATION:

    i = 1

    A fresh v is created:

    v = {}

    After inner loop:

    v = {3, 4}

    Insert into ans.

THIRD ITERATION:

    i = 2

    A fresh v is created:

    v = {}

    After inner loop:

    v = {5, 6}

    Insert into ans.

If we declared v outside the outer loop without clearing it,
elements from previous rows would remain.

The resulting rows would be incorrect.

This is why declaring the temporary vector inside the outer loop
is the cleanest approach here.

===============================================================================
16. ANOTHER IMPORTANT WAY TO UNDERSTAND THE INDEX FORMULA
===============================================================================

There is a useful mathematical relationship between 1D and 2D
indices.

For a matrix containing C columns, the flattened index of:

    matrix[i][j]

is:

    index = i * C + j

Why?

Because:

    i * C

represents the number of elements in all complete rows before
the current row.

And:

    + j

moves to the required column within the current row.

For the original matrix:

    Original flattened index:

        index = originalRow * originalCols + originalCol

For the NEW matrix:

    New flattened index:

        index = newRow * newCols + newCol

In our solution, we use the new matrix's dimensions:

    index = i * c + j

Because we are calculating which element from 'temp' belongs
at position [i][j] in the new matrix.

This distinction is important.

The 'c' in our formula is the requested number of columns,
not the original number of columns.

===============================================================================
17. ALTERNATIVE APPROACH — BUILD THE NEW MATRIX DIRECTLY
===============================================================================

Our current solution uses an intermediate vector.

There is another approach that avoids explicitly creating 'temp'.

We can use a single running index to traverse the original matrix
row by row and place every element directly into the new matrix.

Example:

    vector<vector<int>> ans(r, vector<int>(c));

    int index = 0;

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            int newRow = index / c;
            int newCol = index % c;

            ans[newRow][newCol] = mat[i][j];

            index++;
        }
    }

HOW DOES THIS WORK?

Suppose:

    r = 3
    c = 2

We allocate:

        0  0
        0  0
        0  0

Then we traverse the original matrix row by row.

For every element, we calculate its new position.

The mapping is:

    newRow = index / c
    newCol = index % c

Example:

    index = 0:

        newRow = 0 / 2 = 0
        newCol = 0 % 2 = 0

        New position = (0, 0)

    index = 1:

        newRow = 1 / 2 = 0
        newCol = 1 % 2 = 1

        New position = (0, 1)

    index = 2:

        newRow = 2 / 2 = 1
        newCol = 2 % 2 = 0

        New position = (1, 0)

    index = 3:

        newRow = 3 / 2 = 1
        newCol = 3 % 2 = 1

        New position = (1, 1)

    index = 4:

        newRow = 4 / 2 = 2
        newCol = 4 % 2 = 0

        New position = (2, 0)

    index = 5:

        newRow = 5 / 2 = 2
        newCol = 5 % 2 = 1

        New position = (2, 1)

This approach also preserves row-major order.

COMPLEXITY:

    Time: O(R * C)
    Output space: O(r * c)
    Auxiliary space: O(1), excluding the output matrix.

IMPORTANT:

This is an alternative approach, not a replacement for your
accepted implementation.

Your flatten-first approach is excellent for learning because
it separates flattening and rebuilding into two understandable
operations.

===============================================================================
18. COMPARING THE TWO APPROACHES
===============================================================================

APPROACH 1 — FLATTEN AND REBUILD

    1. Create temp.
    2. Store all elements row by row.
    3. Build the new matrix using index = i * c + j.
    4. Return ans.

TIME:

    O(R * C)

OUTPUT SPACE:

    O(r * c)

ADDITIONAL TEMPORARY SPACE:

    O(R * C) for temp, plus O(R) for the current row vector.

ADVANTAGE:

    Easy to understand and debug.
    Clearly separates flattening from reshaping.

-----------------------------------------

APPROACH 2 — DIRECT INDEX MAPPING

    1. Preallocate the requested matrix.
    2. Traverse the original matrix row by row.
    3. Calculate newRow and newCol using division and modulo.
    4. Place each element directly.

TIME:

    O(R * C)

OUTPUT SPACE:

    O(r * c)

ADDITIONAL AUXILIARY SPACE:

    O(1), excluding the output matrix.

ADVANTAGE:

    Avoids storing all original elements in an intermediate vector.

CONCLUSION:

Both approaches are correct.

Your solution is a very good implementation for understanding
matrix flattening and index mapping.

===============================================================================
19. TIME COMPLEXITY ANALYSIS
===============================================================================

Let:

    R = Number of original rows.
    C = Number of original columns.

We have three main operations.

OPERATION 1 — DIMENSION CHECK:

    rows = mat.size();
    cols = mat[0].size();

    if (rows * cols != r * c)

These operations take constant time.

    O(1)

OPERATION 2 — FLATTENING:

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            temp.push_back(mat[i][j]);
        }
    }

The outer loop executes R times.

The inner loop executes C times per outer iteration.

Total element insertions:

    R * C

Therefore:

    O(R * C)

OPERATION 3 — REBUILDING:

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            ...
        }
    }

The outer loop executes r times.

The inner loop executes c times.

Total element insertions:

    r * c

Therefore:

    O(r * c)

But we already established that:

    R * C = r * c

Therefore, rebuilding also takes:

    O(R * C)

TOTAL TIME:

    O(1) + O(R * C) + O(r * c)

Since both element counts are equal for a valid reshape:

    TIME COMPLEXITY = O(R * C)

The solution processes each element once during flattening and
once during rebuilding.

A constant number of passes does not change the asymptotic
complexity.

===============================================================================
20. SPACE COMPLEXITY ANALYSIS
===============================================================================

Our solution creates:

    1. ans — the final 2D matrix.
    2. temp — the flattened 1D vector.
    3. v — the temporary row vector.

SPACE USED BY temp:

    temp contains every element of the original matrix.

Therefore:

    O(R * C)

SPACE USED BY ans:

    ans contains:

        r rows
        c elements per row

Therefore:

    O(r * c)

Since:

    R * C = r * c

The output matrix requires:

    O(R * C)

SPACE USED BY v:

    v contains at most c elements.

Therefore:

    O(c)

TOTAL ADDITIONAL STORAGE:

    O(R * C) + O(r * c) + O(c)

Since the element counts are equal and c is no larger than r*c
for positive dimensions:

    O(R * C)

IMPORTANT INTERVIEW DISTINCTION:

If the interviewer asks for total space used by the algorithm,
including the output:

    O(R * C)

If the interviewer asks for auxiliary space excluding the output:

    O(R * C)

Because the temporary vector 'temp' stores all elements.

The current implementation therefore uses O(R*C) auxiliary space
in addition to the returned output matrix.

The direct index-mapping alternative can reduce that auxiliary
space to O(1), excluding the output.

===============================================================================
21. EDGE CASES
===============================================================================

CASE 1 — ORIGINAL AND REQUESTED DIMENSIONS ARE IDENTICAL

Input:

    mat = {
        {1, 2},
        {3, 4}
    };

    r = 2;
    c = 2;

Output:

    {
        {1, 2},
        {3, 4}
    }

The algorithm still works.

No additional equality check is required.

-----------------------------------------

CASE 2 — ONE ROW TO MULTIPLE ROWS

Input:

    mat = {
        {1, 2, 3, 4}
    };

    r = 2;
    c = 2;

Output:

    {
        {1, 2},
        {3, 4}
    }

-----------------------------------------

CASE 3 — MULTIPLE ROWS TO ONE ROW

Input:

    mat = {
        {1, 2},
        {3, 4}
    };

    r = 1;
    c = 4;

Output:

    {
        {1, 2, 3, 4}
    }

-----------------------------------------

CASE 4 — ONE COLUMN TO MULTIPLE COLUMNS

Input:

    mat = {
        {1},
        {2},
        {3},
        {4}
    };

    r = 2;
    c = 2;

Output:

    {
        {1, 2},
        {3, 4}
    }

-----------------------------------------

CASE 5 — RESHAPING IS IMPOSSIBLE

Input:

    mat = {
        {1, 2, 3},
        {4, 5, 6}
    };

    r = 2;
    c = 4;

Original elements:

    2 * 3 = 6

Required elements:

    2 * 4 = 8

Output:

    Original matrix is returned unchanged.

-----------------------------------------

CASE 6 — NEGATIVE VALUES

Input:

    mat = {
        {-1, -2},
        {-3, -4}
    };

    r = 1;
    c = 4;

Output:

    {
        {-1, -2, -3, -4}
    }

The algorithm works with negative numbers because it does not
perform any arithmetic on the matrix values.

It only moves them.

-----------------------------------------

CASE 7 — SINGLE ELEMENT

Input:

    mat = {
        {7}
    };

    r = 1;
    c = 1;

Output:

    {
        {7}
    }

The element remains unchanged.

NOTE:

LeetCode guarantees valid, non-empty matrix dimensions and
positive requested dimensions.

For a general-purpose implementation, handle an empty matrix
before accessing mat[0].

Also, in production code with unrestricted dimensions, use a
sufficiently wide integer type when multiplying dimensions to
avoid integer overflow.

===============================================================================
22. COMMON MISTAKES AND HOW TO AVOID THEM
===============================================================================

MISTAKE 1 — FORGETTING THE ELEMENT-COUNT CONDITION

Incorrect approach:

    Directly start constructing the requested matrix.

Problem:

    If the requested matrix needs more or fewer elements than
    the original matrix contains, the reshape is impossible.

Correct:

    if (rows * cols != r * c) {
        return mat;
    }

-----------------------------------------

MISTAKE 2 — USING COLUMN-WISE TRAVERSAL WHILE FLATTENING

Incorrect for this problem:

    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
            temp.push_back(mat[j][i]);
        }
    }

Problem:

    This changes the row-major ordering.

It collects original columns one by one, which is not the required
reshape behavior.

Correct:

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            temp.push_back(mat[i][j]);
        }
    }

-----------------------------------------

MISTAKE 3 — USING THE WRONG INDEX FORMULA

Incorrect:

    int index = i * rows + j;

Why incorrect?

    The new row contains c elements, not rows elements.

Correct:

    int index = i * c + j;

-----------------------------------------

MISTAKE 4 — USING THE ORIGINAL COLUMN COUNT IN THE NEW INDEX

Incorrect:

    int index = i * cols + j;

Why incorrect?

    We are rebuilding the NEW matrix.

The number of columns in the new matrix is c.

Correct:

    int index = i * c + j;

-----------------------------------------

MISTAKE 5 — DECLARING v OUTSIDE THE OUTER LOOP

Incorrect:

    vector<int> v;

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            ...
        }

        ans.push_back(v);
    }

Problem:

    The vector keeps the elements from previous rows.

Correct:

    Declare vector<int> v inside the outer loop.

-----------------------------------------

MISTAKE 6 — CONFUSING TRANSPOSE WITH RESHAPE

Transpose:

    Changes row and column positions.

Reshape:

    Preserves row-major order and changes dimensions.

They are different operations.

-----------------------------------------

MISTAKE 7 — ASSUMING THAT MATCHING ELEMENT COUNTS IS ENOUGH
              TO PRESERVE ORDER AUTOMATICALLY

The element-count condition only tells us whether reshaping
is possible.

We still need to use the correct traversal and index mapping
to preserve the required order.

===============================================================================
23. CORRECTNESS PROOF
===============================================================================

We can establish correctness through three important properties.

PROPERTY 1 — ALL ORIGINAL ELEMENTS ARE COLLECTED

The first pair of nested loops visits:

    mat[0][0], mat[0][1], ..., mat[0][C-1]

Then:

    mat[1][0], mat[1][1], ..., mat[1][C-1]

And continues until the last row.

Therefore, every original element is inserted into 'temp' exactly
once.

PROPERTY 2 — ROW-MAJOR ORDER IS PRESERVED

The outer loop moves from the first original row to the last.

The inner loop moves from the first original column to the last.

Therefore, the sequence in 'temp' is exactly the original
row-major sequence.

PROPERTY 3 — EVERY ELEMENT IS PLACED AT ITS CORRECT NEW POSITION

During rebuilding, for every new matrix position [i][j], we
calculate:

    index = i * c + j

This identifies the corresponding position in the row-major
flattened sequence.

We then assign:

    v.push_back(temp[index]);

Therefore, the new matrix receives the original sequence in
the correct row-major order.

PROPERTY 4 — OUTPUT DIMENSIONS ARE CORRECT

The outer loop executes exactly r times.

For each outer iteration, the inner loop executes exactly c times.

Therefore:

    ans contains r rows.

    Each row contains c elements.

The result has dimensions:

    r x c

CONCLUSION:

If the element counts match, the algorithm creates a matrix
with exactly the requested dimensions while preserving every
original element and its row-major order.

If the element counts do not match, the algorithm returns
the original matrix.

Therefore, the algorithm correctly solves the problem.

===============================================================================
24. IMPORTANT MATHEMATICAL RELATIONSHIPS TO REMEMBER
===============================================================================

RELATIONSHIP 1 — 2D TO 1D INDEX

For a matrix with C columns:

    index = i * C + j

Where:

    i = Row index.
    j = Column index.

RELATIONSHIP 2 — 1D TO 2D INDEX

For a matrix with C columns:

    row = index / C

    col = index % C

Where:

    / means integer division.

    % means remainder.

RELATIONSHIP 3 — RESHAPE VALIDITY

    Original element count = rows * cols

    Requested element count = r * c

    Reshape possible when:

        rows * cols == r * c

RELATIONSHIP 4 — NEW MATRIX POSITION

    New matrix position [i][j] reads from:

        temp[i * c + j]

These formulas are extremely useful in matrix and array problems.

===============================================================================
25. INTERVIEW QUESTIONS AND ANSWERS
===============================================================================

Q1. What does matrix reshaping mean?

Answer:

It means changing the number of rows and columns of a matrix
without changing its elements or their row-major ordering.

------------------------------------------------------------

Q2. When is matrix reshaping possible?

Answer:

When the original and requested matrices contain the same
number of elements.

    rows * cols == r * c

------------------------------------------------------------

Q3. Why do we flatten the matrix first?

Answer:

Flattening separates the element sequence from the original
matrix dimensions.

Once the elements are stored in a 1D vector, we can rebuild
them using the requested dimensions.

------------------------------------------------------------

Q4. What is row-major order?

Answer:

It is the order in which elements are processed row by row,
from left to right.

------------------------------------------------------------

Q5. Why can't we use column-wise traversal to flatten the matrix?

Answer:

Because it changes the sequence of elements.

The problem requires preserving row-major ordering.

------------------------------------------------------------

Q6. Explain the formula:

    index = i * c + j

Answer:

Before reaching row i in the new matrix, we have already
passed i complete rows.

Each new row contains c elements.

Therefore, i*c gives the number of elements in previous rows.

Adding j gives the offset within the current row.

------------------------------------------------------------

Q7. Why do we use c in the index formula instead of cols?

Answer:

Because we are calculating a position in the NEW matrix.

The new matrix has c columns.

------------------------------------------------------------

Q8. Why do we need a temporary vector?

Answer:

It stores all original elements in a single sequence so that
we can reconstruct the matrix with different dimensions.

------------------------------------------------------------

Q9. Can we solve this without an intermediate vector?

Answer:

Yes.

We can preallocate the output matrix and use a running index:

    newRow = index / c
    newCol = index % c

Then place every original element directly into its new position.

------------------------------------------------------------

Q10. What is the time complexity?

Answer:

O(R*C), because we traverse the original matrix once to flatten
it and once to construct the result.

------------------------------------------------------------

Q11. What is the auxiliary space complexity of our approach?

Answer:

O(R*C) for the temporary flattened vector, excluding the output.

The returned output itself requires O(r*c) space.

------------------------------------------------------------

Q12. Why is an additional dimension-equality check unnecessary?

Answer:

Because when the original dimensions already match the requested
dimensions, our flatten-and-rebuild process produces the same
matrix automatically.

------------------------------------------------------------

Q13. What is the difference between transpose and reshape?

Answer:

Transpose swaps the row and column indices of elements.

Reshape preserves the row-major element sequence while changing
the matrix dimensions.

------------------------------------------------------------

Q14. What does index / c represent?

Answer:

It calculates the row of an element in the new matrix when
converting a flattened index into a 2D position.

------------------------------------------------------------

Q15. What does index % c represent?

Answer:

It calculates the column of an element in the new matrix.

------------------------------------------------------------

Q16. Is the algorithm stable with respect to element ordering?

Answer:

Yes.

It preserves the exact original row-major sequence.

------------------------------------------------------------

Q17. What happens if the requested matrix has more positions
     than the original matrix contains?

Answer:

The reshape is impossible, so we return the original matrix.

------------------------------------------------------------

Q18. Is the flatten-and-rebuild approach optimal?

Answer:

Its O(R*C) time complexity is asymptotically optimal because
every element must be processed.

However, its temporary O(R*C) vector can be avoided using
direct index mapping into a preallocated output matrix.

===============================================================================
26. FINAL ACCEPTED SOLUTION — YOUR IMPLEMENTATION
===============================================================================

This is the exact approach you developed and got accepted.

The solution is divided into three clear phases:

    PHASE 1:
        Check whether reshaping is possible.

    PHASE 2:
        Flatten the original matrix into temp.

    PHASE 3:
        Build the requested matrix using:

            index = i * c + j

No additional dimension-equality condition is needed.

===============================================================================
*/

class Solution {
public:
    vector<vector<int>> matrixReshape(vector<vector<int>>& mat, int r, int c) {

        // STEP 1:
        // Get the dimensions of the original matrix.
        int rows = mat.size();
        int cols = mat[0].size();

        // STEP 2:
        // Check whether the total number of elements is unchanged.
        // If not, reshaping is impossible.
        if (rows * cols != r * c) {
            return mat;
        }

        // STEP 3:
        // Create the final answer matrix.
        vector<vector<int>> ans;

        // Create a temporary 1D vector to flatten the original matrix.
        vector<int> temp;

        // STEP 4:
        // Traverse the original matrix row by row.
        for (int i = 0; i < rows; i++) {

            for (int j = 0; j < cols; j++) {

                // Store every element in row-major order.
                temp.push_back(mat[i][j]);
            }
        }

        // STEP 5:
        // Build the new matrix with r rows.
        for (int i = 0; i < r; i++) {

            // Create a fresh vector for the current new row.
            vector<int> v;

            // Every new row must contain exactly c elements.
            for (int j = 0; j < c; j++) {

                // Calculate the corresponding index in the
                // flattened vector.
                int index = i * c + j;

                // Insert the corresponding element into the row.
                v.push_back(temp[index]);
            }

            // Insert the completed row into the answer matrix.
            ans.push_back(v);
        }

        // STEP 6:
        // Return the reshaped matrix.
        return ans;
    }
};

/*
===============================================================================
27. FINAL REVISION CHEAT SHEET
===============================================================================

PROBLEM:
    LeetCode 566 — Reshape the Matrix

MAIN IDEA:
    Flatten the original matrix and rebuild it with new dimensions.

PHASE 1 — VALIDATION:

    if (rows * cols != r * c) {
        return mat;
    }

PHASE 2 — FLATTENING:

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            temp.push_back(mat[i][j]);
        }
    }

PHASE 3 — REBUILDING:

    for (int i = 0; i < r; i++) {
        vector<int> v;

        for (int j = 0; j < c; j++) {
            int index = i * c + j;
            v.push_back(temp[index]);
        }

        ans.push_back(v);
    }

MOST IMPORTANT FORMULA:

    index = i * c + j

WHY?

    i * c = Elements in all previous new rows.

    j = Offset within the current new row.

ROW-MAJOR ORDER:

    Read left to right, top to bottom.

RESHAPE VALIDITY:

    rows * cols == r * c

TIME COMPLEXITY:

    O(R * C)

OUTPUT SPACE:

    O(r * c)

AUXILIARY SPACE:

    O(R * C) for temp.

KEY DIFFERENCE:

    Transpose:
        Swaps row and column indices.

    Reshape:
        Preserves row-major order and changes dimensions.

===============================================================================
                         END OF REVISION DOCUMENT
===============================================================================
*/
