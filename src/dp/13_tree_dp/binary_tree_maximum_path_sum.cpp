/**
 * @file binary_tree_maximum_path_sum.cpp
 * @brief LeetCode 124: Binary Tree Maximum Path Sum.
 *
 * Problem: Binary Tree Maximum Path Sum
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/binary-tree-maximum-path-sum/
 *
 * A path in a binary tree is a sequence of nodes where each pair of adjacent nodes in the sequence has an edge connecting them. A node can only appear in the sequence at most once. Note that the path does not need to pass through the root.
 *
 * The path sum of a path is the sum of the node's values in the path.
 *
 * Given the root of a binary tree, return the maximum path sum of any non-empty path.
 *
 *  
 *
 * Example 1:
 *
 * Input: root = [1,2,3]
 * Output: 6
 * Explanation: The optimal path is 2 -> 1 -> 3 with a path sum of 2 + 1 + 3 = 6.
 *
 * Example 2:
 *
 * Input: root = [-10,9,20,null,null,15,7]
 * Output: 42
 * Explanation: The optimal path is 15 -> 20 -> 7 with a path sum of 15 + 20 + 7 = 42.
 *
 *  
 *
 * Constraints:
 *
 * - The number of nodes in the tree is in the range [1, 3 * 104].
 *
 * - -1000 <= Node.val <= 1000
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

/**
 * State:     each node returns one value to its parent: gain = the best
 *            downward path sum starting at this node and going into one
 *            subtree (the only shape a path through the parent can use).
 *            Separately, `best` tracks the best complete path seen
 *            anywhere, which may bend through a node using both sides.
 * Recurrence: post-order. A child's contribution is max(0, gain(child)):
 *            drop a side entirely if it would only subtract. Then
 *            best = max(best, val + leftContribution + rightContribution)
 *            and gain = val + max(leftContribution, rightContribution).
 * Base case: a null node returns gain 0; best starts at INT_MIN so an
 *            all-negative tree still answers its largest single node.
 * Answer:    best after the post-order traversal.
 *
 * Example: root = [-10,9,20,null,null,15,7]
 *          gains: 9 -> 9, 15 -> 15, 7 -> 7
 *          node 20: best = max so far vs 20 + 15 + 7 = 42, gain = 35
 *          root -10: through-path = -10 + 9 + 35 = 34, gain = 25
 *          ->  answer 42 (path 15 -> 20 -> 7)
 */
class Solution
{
public:
    int maxPathSum(TreeNode* root) {
        best = INT_MIN;
        gain(root);
        return best;
    }

private:
    int best;

    // Best downward path sum starting at `node`.
    int gain(TreeNode* node)
    {
        if (node == nullptr)
            return 0;

        int left = std::max(0, gain(node->left));
        int right = std::max(0, gain(node->right));

        // Path that bends through this node, using both sides.
        best = std::max(best, node->val + left + right);
        // Path handed up to the parent can use only one side.
        return node->val + std::max(left, right);
    }
};
