/**
 * @file can_i_win.cpp
 * @brief LeetCode 464: Can I Win.
 *
 * Problem: Can I Win
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/can-i-win/
 *
 * In the "100 game" two players take turns adding, to a running total, any integer from 1 to 10. The player who first causes the running total to reach or exceed 100 wins.
 *
 * What if we change the game so that players cannot re-use integers?
 *
 * For example, two players might take turns drawing from a common pool of numbers from 1 to 15 without replacement until they reach a total >= 100.
 *
 * Given two integers maxChoosableInteger and desiredTotal, return true if the first player to move can force a win, otherwise, return false. Assume both players play optimally.
 *
 *  
 *
 * Example 1:
 *
 * Input: maxChoosableInteger = 10, desiredTotal = 11
 * Output: false
 * Explanation:
 * No matter which integer the first player choose, the first player will lose.
 * The first player can choose an integer from 1 up to 10.
 * If the first player choose 1, the second player can only choose integers from 2 up to 10.
 * The second player will win by choosing 10 and get a total = 11, which is >= desiredTotal.
 * Same with other integers chosen by the first player, the second player will always win.
 *
 * Example 2:
 *
 * Input: maxChoosableInteger = 10, desiredTotal = 0
 * Output: true
 *
 * Example 3:
 *
 * Input: maxChoosableInteger = 10, desiredTotal = 1
 * Output: true
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= maxChoosableInteger <= 20
 *
 * - 0 <= desiredTotal <= 300
 */

#include <string>
#include <vector>

/**
 * State:     dp[mask] = can the player to move force a win when the
 *            numbers whose bits are set in mask (bit i-1 for number i)
 *            are already used? The running total is the sum of the used
 *            numbers, so mask alone determines the whole position.
 * Recurrence: with remaining = desiredTotal - (sum of used numbers),
 *            the player to move wins if some unused number i reaches
 *            the total at once (i >= remaining), or if some move i
 *            leaves the opponent in a losing state: !dp[mask | bit(i)].
 * Base case: desiredTotal <= 0 is already reached, so the first player
 *            wins; if 1 + 2 + ... + maxChoosableInteger < desiredTotal
 *            nobody can ever reach it, so the first player loses.
 * Answer:    dp[0] - empty mask, first player to move.
 *
 * Example: maxChoosableInteger = 3, desiredTotal = 5
 *          Picking 3 or 2 lets the opponent reach 5 immediately
 *          (3+2 or 2+3). Picking 1 leaves {2,3} with 4 still needed:
 *          opponent picks 3 (total 4), first player picks 2 (total 6);
 *          or opponent picks 2 (total 3), first player picks 3 (total 6).
 *          So dp[0] = true  ->  answer true
 */
class Solution
{
public:
    bool canIWin(int maxChoosableInteger, int desiredTotal)
    {
        if (desiredTotal <= 0)
            return true;

        int totalSum = maxChoosableInteger * (maxChoosableInteger + 1) / 2;
        if (totalSum < desiredTotal)
            return false;

        // memo[mask]: -1 unknown, 0 losing, 1 winning (for player to move)
        std::vector<signed char> memo(1 << maxChoosableInteger, -1);
        return solve(0, desiredTotal, maxChoosableInteger, memo);
    }

private:
    bool solve(int mask, int remaining, int maxChoosableInteger,
               std::vector<signed char> &memo)
    {
        if (memo[mask] != -1)
            return memo[mask] == 1;

        bool win = false;
        for (int i = 1; i <= maxChoosableInteger && !win; ++i)
        {
            if (mask & (1 << (i - 1)))
                continue; // number already used
            if (i >= remaining)
                win = true; // take it and reach the total now
            else if (!solve(mask | (1 << (i - 1)), remaining - i,
                            maxChoosableInteger, memo))
                win = true; // opponent loses from there
        }

        memo[mask] = win ? 1 : 0;
        return win;
    }
};
