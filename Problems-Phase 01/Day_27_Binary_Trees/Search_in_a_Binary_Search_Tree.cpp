
/*
============================================================
                LEETCODE #700
       SEARCH IN A BINARY SEARCH TREE
============================================================

Problem Link:
https://leetcode.com/problems/search-in-a-binary-search-tree/

Difficulty: Easy
Topic: Binary Trees, Binary Search Trees, Recursion

------------------------------------------------------------
1. PROBLEM STATEMENT
------------------------------------------------------------

You are given the root of a Binary Search Tree (BST) and an
integer value.

You need to search for a node whose value is equal to the
given target value.

If the node exists, return the node and its entire subtree.

If the node does not exist, return nullptr.

------------------------------------------------------------
2. UNDERSTANDING THE BINARY SEARCH TREE PROPERTY
------------------------------------------------------------

A Binary Search Tree follows these rules:

1. Every value in the left subtree of a node is smaller
   than the value of that node.

2. Every value in the right subtree of a node is greater
   than the value of that node.

3. Both the left and right subtrees must independently
   satisfy the BST property.

Because of this property, we do not need to search both
subtrees.

We can decide which direction to search based on the
comparison between the current node and the target value.

------------------------------------------------------------
3. APPROACH: RECURSIVE SEARCH
------------------------------------------------------------

We use recursion to search for the target value.

STEP 1:
Check whether the current root is nullptr.

If it is nullptr, the target does not exist in this
search path. Return nullptr.

STEP 2:
Check whether the current node's value is equal to the
target value.

If root->val == val, we have found the target.
Return the current root.

STEP 3:
If the current node's value is greater than the target,
the target can only exist in the left subtree.

Therefore, recursively search the left subtree.

STEP 4:
Otherwise, the current node's value is smaller than
the target.

The target can only exist in the right subtree.

Therefore, recursively search the right subtree.

------------------------------------------------------------
4. C++ IMPLEMENTATION
------------------------------------------------------------

*/

#include <bits/stdc++.h>
using namespace std;

// Binary Tree Node Definition

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode() : val(0), left(nullptr), right(nullptr) {}

    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}

    TreeNode(int x, TreeNode* left, TreeNode* right)
        : val(x), left(left), right(right) {}
};

class Solution {
public:

    TreeNode* searchBST(TreeNode* root, int val) {

        // BASE CASE 1:
        // If the current node is nullptr, the target
        // does not exist in this search path.

        if (root == nullptr) {
            return nullptr;
        }

        // BASE CASE 2:
        // If the current node contains the target value,
        // return this node and its entire subtree.

        if (root->val == val) {
            return root;
        }

        // CASE 3:
        // If the target is smaller than the current node,
        // search only in the left subtree.

        if (root->val > val) {
            return searchBST(root->left, val);
        }

        // CASE 4:
        // If the target is greater than the current node,
        // search only in the right subtree.

        else {
            return searchBST(root->right, val);
        }
    }
};


/*
------------------------------------------------------------
5. DRY RUN
------------------------------------------------------------

Consider the following Binary Search Tree:

                 4
               /   \
              2     7
             / \   /
            1   3 5

Target value = 2

Step 1:
Current node = 4

4 != 2

Since 4 > 2, move to the left subtree.

Step 2:
Current node = 2

2 == 2

Target found!

Return the current node (2).

The returned subtree is:

              2
             / \
            1   3

Notice that we return the actual node pointer, not
a newly created copy of the subtree.

------------------------------------------------------------
6. TIME COMPLEXITY ANALYSIS
------------------------------------------------------------

Let h represent the height of the Binary Search Tree.

At every recursive call, we move in only one direction:
either left or right.

We do not visit both subtrees.

Therefore:

Time Complexity = O(h)

BEST / BALANCED CASE:

If the BST is balanced, its height is approximately
logarithmic with respect to the number of nodes.

Time Complexity = O(log n)

WORST CASE:

If the BST is completely skewed, its height becomes n.

Time Complexity = O(n)

OVERALL WORST-CASE TIME COMPLEXITY = O(n)

------------------------------------------------------------
7. SPACE COMPLEXITY ANALYSIS
------------------------------------------------------------

We are using recursion.

Every recursive call creates a new stack frame.

The maximum number of recursive calls depends on the
height of the BST.

Therefore:

Space Complexity = O(h)

Balanced BST:
O(log n)

Skewed BST:
O(n)

OVERALL WORST-CASE SPACE COMPLEXITY = O(n)

------------------------------------------------------------
8. IMPORTANT INTERVIEW TAKEAWAYS
------------------------------------------------------------

1. Always remember the BST property.

2. If target < root->val, search the left subtree.

3. If target > root->val, search the right subtree.

4. If target == root->val, return the current node.

5. If root == nullptr, return nullptr.

6. Unlike searching in a normal binary tree, we do not
   need to explore both subtrees of a BST.

7. The returned pointer represents the original subtree
   rooted at the matching node.

============================================================
                    END OF SOLUTION
============================================================
*/


/*
------------------------------------------------------------
9. OPTIONAL TEST DRIVER
------------------------------------------------------------

This main function allows you to compile and test this
file locally.

For LeetCode submission, use the Solution class and the
TreeNode definition supplied by LeetCode. You do not need
this main function there.

*/

int main() {

    /*
                 4
               /   \
              2     7
             / \   /
            1   3 5
    */

    // Constructing the BST.

    TreeNode* root = new TreeNode(4);

    root->left = new TreeNode(2);
    root->right = new TreeNode(7);

    root->left->left = new TreeNode(1);
    root->left->right = new TreeNode(3);

    root->right->left = new TreeNode(5);

    // Target value.

    int target = 2;

    // Creating the solution object.

    Solution solution;

    // Searching for the target.

    TreeNode* result = solution.searchBST(root, target);

    // Displaying the result.

    if (result != nullptr) {

        cout << "Target found: " << result->val << endl;

        cout << "Returned subtree root: " << result->val << endl;
    }

    else {

        cout << "Target not found!" << endl;
    }

    // Cleaning up allocated memory.

    delete root->left->left;
    delete root->left->right;
    delete root->right->left;

    delete root->left;
    delete root->right;

    delete root;

    return 0;
}
