/**
 * @file binary_tree_cameras.cpp
 * @brief LeetCode 968: Binary Tree Cameras.
 *
 * Problem: Binary Tree Cameras
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/binary-tree-cameras/
 *
 * You are given the root of a binary tree. We install cameras on the tree nodes where each camera at a node can monitor its parent, itself, and its immediate children.
 *
 * Return the minimum number of cameras needed to monitor all nodes of the tree.
 *
 *  
 *
 * Example 1:
 *
 * Input: root = [0,0,null,0,0]
 * Output: 1
 * Explanation: One camera is enough to monitor all nodes if placed as shown.
 *
 * Example 2:
 *
 * Input: root = [0,0,null,0,null,0,null,null,0]
 * Output: 2
 * Explanation: At least two cameras are needed to monitor all nodes of the tree. The above image shows one of the valid configurations of camera placement.
 *
 *  
 *
 * Constraints:
 *
 * - The number of nodes in the tree is in the range [1, 1000].
 *
 * - Node.val == 0
 */

#include <string>
#include <vector>
#include <algorithm>

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

/**
 * State:     each node returns one of three states for its subtree:
 *            0 = this node still needs a camera (not covered, and no
 *                camera on it or its children),
 *            1 = this node has a camera,
 *            2 = this node is covered by a child's camera (no camera
 *                on this node itself).
 * Recurrence: post-order, placing cameras as low as possible. If either
 *            child is in state 0, only a camera on this node can cover
 *            that child, so place one here (count + 1) and return 1.
 *            Else if either child has a camera (state 1), this node is
 *            already covered: return 2. Otherwise both children are
 *            covered without cameras, so leave this node to its parent:
 *            return 0.
 * Base case: a null node returns 2 (nothing to cover, and it must never
 *            force its parent to take a camera for a leaf's sake alone).
 * Answer:    the camera count, plus one more if the root ends in state 0
 *            (it has no parent left to cover it).
 *
 * Example: root = [0,0,null,0,0] (root, left child, two leaves)
 *          both leaves return 0 (their children are null, state 2)
 *          their parent sees a child in state 0, takes a camera,
 *          returns 1, count = 1
 *          root sees a child in state 1, returns 2 (covered)
 *          ->  answer 1
 */
class Solution
{
public:
    int minCameraCover(TreeNode* root) {
        cameras = 0;
        int rootState = solve(root);
        if (rootState == 0)
            ++cameras; // nobody above the root can cover it
        return cameras;
    }

private:
    int cameras;

    // Returns 0 = needs camera, 1 = has camera, 2 = covered by a child.
    int solve(TreeNode* node)
    {
        if (node == nullptr)
            return 2;

        int left = solve(node->left);
        int right = solve(node->right);

        if (left == 0 || right == 0)
        {
            ++cameras;
            return 1;
        }
        if (left == 1 || right == 1)
            return 2;
        return 0;
    }
};
