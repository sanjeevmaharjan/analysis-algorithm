/**
 * @file dungeon_game.cpp
 * @brief LeetCode 174: Dungeon Game.
 *
 * Problem: Dungeon Game
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/dungeon-game/
 *
 * The demons had captured the princess and imprisoned her in the bottom-right corner of a dungeon. The dungeon consists of m x n rooms laid out in a 2D grid. Our valiant knight was initially positioned in the top-left room and must fight his way through dungeon to rescue the princess.
 *
 * The knight has an initial health point represented by a positive integer. If at any point his health point drops to 0 or below, he dies immediately.
 *
 * Some of the rooms are guarded by demons (represented by negative integers), so the knight loses health upon entering these rooms; other rooms are either empty (represented as 0) or contain magic orbs that increase the knight's health (represented by positive integers).
 *
 * To reach the princess as quickly as possible, the knight decides to move only rightward or downward in each step.
 *
 * Return the knight's minimum initial health so that he can rescue the princess.
 *
 * Note that any room can contain threats or power-ups, even the first room the knight enters and the bottom-right room where the princess is imprisoned.
 *
 *  
 *
 * Example 1:
 *
 * Input: dungeon = [[-2,-3,3],[-5,-10,1],[10,30,-5]]
 * Output: 7
 * Explanation: The initial health of the knight must be at least 7 if he follows the optimal path: RIGHT-> RIGHT -> DOWN -> DOWN.
 *
 * Example 2:
 *
 * Input: dungeon = [[0]]
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - m == dungeon.length
 *
 * - n == dungeon[i].length
 *
 * - 1 <= m, n <= 200
 *
 * - -1000 <= dungeon[i][j] <= 1000
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[i,j] = minimum health the knight must have when he
 *            ENTERS room (i,j) to still reach the princess alive
 *            (1-based, i = 1..m rows, j = 1..n columns). Working
 *            backwards is forced: how much health a room costs
 *            depends on what the rooms after it demand, not before.
 * Recurrence: let need = min(dp[i+1,j], dp[i,j+1]) be the health
 *            required on entering the next room (down or right,
 *            whichever demands less; on the last row/column only
 *            one move exists). Entering (i,j) with health h leaves
 *            h + dungeon[i,j], which must be at least need and at
 *            least 1, so dp[i,j] = max(1, need - dungeon[i,j]).
 *            The max with 1 covers healing rooms: if the orb alone
 *            covers the rest, entering with 1 health is enough.
 * Base case: dp[m,n] = max(1, 1 - dungeon[m,n]) - after the last
 *            room he only needs to still be alive (health >= 1),
 *            i.e. need = 1 past the princess's room.
 * Answer:    dp[1,1] - minimum initial health.
 *
 * Example: dungeon = [[-2,-3,3],[-5,-10,1],[10,30,-5]]
 *          dp = [[7,5,2],
 *                [6,11,5],
 *                [1,1,6]]  ->  answer 7
 *          (path right, right, down, down: 7-2-3+3+1-5 = 1 left)
 */
class Solution
{
public:
    int calculateMinimumHP(std::vector<std::vector<int>> &dungeon)
    {
        int m = dungeon.size();
        int n = dungeon[0].size();

        std::vector<std::vector<int>> dp(m, std::vector<int>(n, 0));

        // fill backwards from the princess's room
        for (int i = m - 1; i >= 0; --i)
        {
            for (int j = n - 1; j >= 0; --j)
            {
                int need;
                if (i == m - 1 && j == n - 1)
                {
                    need = 1; // base case: just stay alive afterwards
                }
                else if (i == m - 1)
                {
                    need = dp[i][j + 1]; // last row: only right
                }
                else if (j == n - 1)
                {
                    need = dp[i + 1][j]; // last column: only down
                }
                else
                {
                    need = std::min(dp[i + 1][j], dp[i][j + 1]);
                }
                dp[i][j] = std::max(1, need - dungeon[i][j]);
            }
        }

        return dp[0][0];
    }

    /**
     * One row only: scanning bottom-up and right to left, dp[j]
     * still holds the room below (dp[i+1,j]) before it is updated,
     * and dp[j+1] already holds the room to the right (dp[i,j+1])
     * in the current row, so min(dp[j], dp[j+1]) is the same need.
     */
    int calculateMinimumHPOptimization(std::vector<std::vector<int>> &dungeon)
    {
        int m = dungeon.size();
        int n = dungeon[0].size();

        std::vector<int> dp(n, 0);

        for (int i = m - 1; i >= 0; --i)
        {
            for (int j = n - 1; j >= 0; --j)
            {
                int need;
                if (i == m - 1 && j == n - 1)
                {
                    need = 1; // base case: just stay alive afterwards
                }
                else if (i == m - 1)
                {
                    need = dp[j + 1]; // last row: only right
                }
                else if (j == n - 1)
                {
                    need = dp[j]; // last column: only down (row below)
                }
                else
                {
                    need = std::min(dp[j], dp[j + 1]);
                }
                dp[j] = std::max(1, need - dungeon[i][j]);
            }
        }

        return dp[0];
    }
};
