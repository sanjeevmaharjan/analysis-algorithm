/**
 * @file minimum_score_triangulation_of_polygon.cpp
 * @brief LeetCode 1039: Minimum Score Triangulation of Polygon.
 *
 * Problem: Minimum Score Triangulation of Polygon
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/minimum-score-triangulation-of-polygon/
 *
 * You have a convex n-sided polygon where each vertex has an integer value. You are given an integer array values where values[i] is the value of the ith vertex in clockwise order.
 *
 * Polygon triangulation is a process where you divide a polygon into a set of triangles and the vertices of each triangle must also be vertices of the original polygon. Note that no other shapes other than triangles are allowed in the division. This process will result in n - 2 triangles.
 *
 * You will triangulate the polygon. For each triangle, the weight of that triangle is the product of the values at its vertices. The total score of the triangulation is the sum of these weights over all n - 2 triangles.
 *
 * Return the minimum possible score that you can achieve with some triangulation of the polygon.
 *
 *  
 *
 * Example 1:
 *
 * Input: values = [1,2,3]
 *
 * Output: 6
 *
 * Explanation: The polygon is already triangulated, and the score of the only triangle is 6.
 *
 * Example 2:
 *
 * Input: values = [3,7,4,5]
 *
 * Output: 144
 *
 * Explanation: There are two triangulations, with possible scores: 3*7*5 + 4*5*7 = 245, or 3*4*5 + 3*4*7 = 144.
 *
 * The minimum score is 144.
 *
 * Example 3:
 *
 * ​​​​​​​
 *
 * Input: values = [1,3,1,4,1,5]
 *
 * Output: 13
 *
 * Explanation: The minimum score triangulation is 1*1*3 + 1*1*4 + 1*1*5 + 1*1*1 = 13.
 *
 *  
 *
 * Constraints:
 *
 * - n == values.length
 *
 * - 3 <= n <= 50
 *
 * - 1 <= values[i] <= 100
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     dp[i,j] = minimum triangulation score of the sub-polygon with
 *            vertices i..j (1-based, in clockwise order).
 * Recurrence: fill by increasing interval length; choose k strictly
 *            between i and j as the third vertex of the triangle that uses
 *            edge (i,j). That triangle costs v[i] * v[k] * v[j] and splits
 *            the polygon into dp[i,k] and dp[k,j]. Take the minimum over k.
 * Base case: dp[i,j] = 0 when j - i < 2 (an edge or single vertex needs
 *            no triangle).
 * Answer:    dp[1,n] over the whole polygon.
 *
 * Example: values = [3,7,4,5]
 *          dp[1,3] = 3*7*4 = 84, dp[2,4] = 7*4*5 = 140
 *          dp[1,4] = min(84 + 3*4*5, 140 + 3*7*5) = min(144, 245) = 144
 *          ->  answer 144
 */
class Solution
{
public:
    int minScoreTriangulation(std::vector<int>& values) {
        int n = values.size();
        // v[1..n] are the vertex values, matching the docstring indices.
        std::vector<int> v(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            v[i] = values[i - 1];

        std::vector<std::vector<int>> dp(n + 2, std::vector<int>(n + 2, 0));
        for (int len = 3; len <= n; ++len)
        {
            for (int i = 1; i + len - 1 <= n; ++i)
            {
                int j = i + len - 1;
                dp[i][j] = INT_MAX;
                for (int k = i + 1; k < j; ++k) // triangle (i, k, j)
                {
                    int score = dp[i][k] + dp[k][j] + v[i] * v[k] * v[j];
                    dp[i][j] = std::min(dp[i][j], score);
                }
            }
        }
        return dp[1][n];
    }
};
