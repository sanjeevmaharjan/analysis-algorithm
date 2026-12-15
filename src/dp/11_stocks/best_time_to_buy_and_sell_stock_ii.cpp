/**
 * @file best_time_to_buy_and_sell_stock_ii.cpp
 * @brief LeetCode 122: Best Time to Buy and Sell Stock II.
 *
 * Problem: Best Time to Buy and Sell Stock II
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/
 *
 * You are given an integer array prices where prices[i] is the price of a given stock on the ith day.
 *
 * On each day, you may decide to buy and/or sell the stock. You can only hold at most one share of the stock at any time. However, you can sell and buy the stock multiple times on the same day, ensuring you never hold more than one share of the stock.
 *
 * Find and return the maximum profit you can achieve.
 *
 *  
 *
 * Example 1:
 *
 * Input: prices = [7,1,5,3,6,4]
 * Output: 7
 * Explanation: Buy on day 2 (price = 1) and sell on day 3 (price = 5), profit = 5-1 = 4.
 * Then buy on day 4 (price = 3) and sell on day 5 (price = 6), profit = 6-3 = 3.
 * Total profit is 4 + 3 = 7.
 *
 * Example 2:
 *
 * Input: prices = [1,2,3,4,5]
 * Output: 4
 * Explanation: Buy on day 1 (price = 1) and sell on day 5 (price = 5), profit = 5-1 = 4.
 * Total profit is 4.
 *
 * Example 3:
 *
 * Input: prices = [7,6,4,3,1]
 * Output: 0
 * Explanation: There is no way to make a positive profit, so we never buy the stock to achieve the maximum profit of 0.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= prices.length <= 3 * 104
 *
 * - 0 <= prices[i] <= 104
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     hold[i] = best balance after day i (1-based) holding one
 *            share; cash[i] = best profit after day i holding nothing.
 *            Transactions are unlimited, so the states only track
 *            whether a share is currently held.
 * Recurrence: hold[i] = max(hold[i-1], cash[i-1] - prices[i])
 *            - keep holding, or buy today out of the cash profit.
 *            cash[i] = max(cash[i-1], hold[i-1] + prices[i])
 *            - rest, or sell today. Selling and rebuying the same day
 *              is allowed, so every upward run can be captured.
 * Base case: hold[0] = -inf (nothing bought before day 1), cash[0] = 0.
 * Answer:    cash[n] - end holding nothing; a held share is unsold value.
 *
 * Example: prices = [7, 1, 5, 3, 6, 4]
 *          hold = [-7, -1, -1, 1, 1, 3]
 *          cash = [ 0,  0,  4, 4, 7, 7]  ->  answer 7
 *          (buy 1 sell 5, then buy 3 sell 6).
 */
class Solution
{
public:
    int maxProfit(std::vector<int>& prices)
    {
        long long hold = LLONG_MIN / 4; // -inf: no share bought yet
        long long cash = 0;             // profit banked, holding nothing

        for (int price : prices)
        {
            // Updating hold first is safe: selling a share bought the
            // same day nets 0, so it can never inflate cash.
            hold = std::max(hold, cash - price);
            cash = std::max(cash, hold + price);
        }

        return (int)cash;
    }
};
