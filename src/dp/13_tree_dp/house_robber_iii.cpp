/**
 * @file house_robber_iii.cpp
 * @brief LeetCode 337: House Robber III.
 *
 * Problem: House Robber III
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/house-robber-iii/
 *
 * The thief has found himself a new place for his thievery again. There is only one entrance to this area, called root.
 *
 * Besides the root, each house has one and only one parent house. After a tour, the smart thief realized that all houses in this place form a binary tree. It will automatically contact the police if two directly-linked houses were broken into on the same night.
 *
 * Given the root of the binary tree, return the maximum amount of money the thief can rob without alerting the police.
 *
 *  
 *
 * Example 1:
 *
 * Input: root = [3,2,3,null,3,null,1]
 * Output: 7
 * Explanation: Maximum amount of money the thief can rob = 3 + 3 + 1 = 7.
 *
 * Example 2:
 *
 * Input: root = [3,4,5,1,3,null,1]
 * Output: 9
 * Explanation: Maximum amount of money the thief can rob = 4 + 5 = 9.
 *
 *  
 *
 * Constraints:
 *
 * - The number of nodes in the tree is in the range [1, 104].
 *
 * - 0 <= Node.val <= 104
 */

#include <string>
#include <vector>
#include <algorithm>
#include <utility>

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

/**
 * State:     each node returns a pair (rob, skip) for its subtree:
 *            rob  = most money from this subtree if this house is robbed,
 *            skip = most money from this subtree if it is not robbed.
 * Recurrence: post-order. Robbing this house forbids robbing its children,
 *            so rob = val + skip(left) + skip(right). Skipping it leaves
 *            each child free: skip = max(rob,skip) of left plus the same
 *            for right.
 * Base case: a null node returns (0, 0).
 * Answer:    max(rob, skip) at the root.
 *
 * Example: root = [3,2,3,null,3,null,1]
 *          leaf 3 (under 2) -> (3,0), so node 2 -> (2, 3)
 *          leaf 1 (under 3) -> (1,0), so node 3 -> (3, 1)
 *          root 3 -> rob = 3 + 3 + 1 = 7, skip = 3 + 3 = 6
 *          ->  answer max(7, 6) = 7
 */
class Solution
{
public:
    int rob(TreeNode* root) {
        std::pair<int, int> answer = solve(root);
        return std::max(answer.first, answer.second);
    }

private:
    // Returns {rob this node, skip this node} for the subtree.
    std::pair<int, int> solve(TreeNode* node)
    {
        if (node == nullptr)
            return {0, 0};

        std::pair<int, int> left = solve(node->left);
        std::pair<int, int> right = solve(node->right);

        int rob = node->val + left.second + right.second;
        int skip = std::max(left.first, left.second)
                 + std::max(right.first, right.second);
        return {rob, skip};
    }
};
