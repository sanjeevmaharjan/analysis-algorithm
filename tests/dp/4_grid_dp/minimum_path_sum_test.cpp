/**
 * @file minimum_path_sum.cpp
 * @brief Unit tests for LeetCode 64: Minimum Path Sum.
 *
 * Problem: Minimum Path Sum
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/minimum-path-sum/
 *
 * Given a m x n grid filled with non-negative numbers, find a path from top left to bottom right, which minimizes the sum of all numbers along its path.
 *
 * Note: You can only move either down or right at any point in time.
 *
 *  
 *
 * Example 1:
 *
 * Input: grid = [[1,3,1],[1,5,1],[4,2,1]]
 * Output: 7
 * Explanation: Because the path 1 → 3 → 1 → 1 → 1 minimizes the sum.
 *
 * Example 2:
 *
 * Input: grid = [[1,2,3],[4,5,6]]
 * Output: 12
 *
 *  
 *
 * Constraints:
 *
 * - m == grid.length
 *
 * - n == grid[i].length
 *
 * - 1 <= m, n <= 200
 *
 * - 0 <= grid[i][j] <= 200
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/4_grid_dp/minimum_path_sum.cpp"

int main() {
    Solution solution;
    std::vector<std::vector<int>> g1={{1,3,1},{1,5,1},{4,2,1}}; assert(solution.minPathSum(g1)==7); std::vector<std::vector<int>> g2={{1,2,3},{4,5,6}}; assert(solution.minPathSum(g2)==12);
    return 0;
}
