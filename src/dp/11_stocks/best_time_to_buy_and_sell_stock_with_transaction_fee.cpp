/**
 * @file best_time_to_buy_and_sell_stock_with_transaction_fee.cpp
 * @brief LeetCode 714: Best Time to Buy and Sell Stock with Transaction Fee.
 *
 * Problem: Best Time to Buy and Sell Stock with Transaction Fee
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/
 *
 * You are given an array prices where prices[i] is the price of a given stock on the ith day, and an integer fee representing a transaction fee.
 *
 * Find the maximum profit you can achieve. You may complete as many transactions as you like, but you need to pay the transaction fee for each transaction.
 *
 * Note:
 *
 * - You may not engage in multiple transactions simultaneously (i.e., you must sell the stock before you buy again).
 *
 * - The transaction fee is only charged once for each stock purchase and sale.
 *
 *  
 *
 * Example 1:
 *
 * Input: prices = [1,3,2,8,4,9], fee = 2
 * Output: 8
 * Explanation: The maximum profit can be achieved by:
 * - Buying at prices[0] = 1
 * - Selling at prices[3] = 8
 * - Buying at prices[4] = 4
 * - Selling at prices[5] = 9
 * The total profit is ((8 - 1) - 2) + ((9 - 4) - 2) = 8.
 *
 * Example 2:
 *
 * Input: prices = [1,3,7,5,10,3], fee = 3
 * Output: 6
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= prices.length <= 5 * 104
 *
 * - 1 <= prices[i] < 5 * 104
 *
 * - 0 <= fee < 5 * 104
 */

#include <string>
#include <vector>
#include <algorithm>
#include <limits.h>

/**
 * State:     hold[i] = best balance after day i (1-based) holding one
 *            share; cash[i] = best profit after day i holding nothing.
 *            Transactions are unlimited, but each completed transaction
 *            pays the fee once.
 * Recurrence: hold[i] = max(hold[i-1], cash[i-1] - prices[i])
 *            - keep holding, or buy today out of the cash profit.
 *            cash[i] = max(cash[i-1], hold[i-1] + prices[i] - fee)
 *            - rest, or sell today and pay the fee on the sale. Charging
 *              the fee at sale time counts it exactly once per
 *              transaction; a rise smaller than the fee is never taken.
 * Base case: hold[0] = -inf (nothing bought before day 1), cash[0] = 0.
 * Answer:    cash[n] - end holding nothing; never trading returns 0.
 *
 * Example: prices = [1, 3, 2, 8, 4, 9], fee = 2
 *          hold = [-1, -1, -1, -1, 1, 1]
 *          cash = [ 0,  0,  0,  5, 5, 8]  ->  answer 8
 *          (buy 1 sell 8, then buy 4 sell 9, fee 2 each time).
 */
class Solution
{
public:
    int maxProfit(std::vector<int>& prices, int fee)
    {
        long long hold = LLONG_MIN / 4; // -inf: no share bought yet
        long long cash = 0;             // profit banked, holding nothing

        for (int price : prices)
        {
            // Updating hold first is safe: selling a share bought the
            // same day nets -fee, so it can never inflate cash.
            hold = std::max(hold, cash - price);
            cash = std::max(cash, hold + price - fee);
        }

        return (int)cash;
    }
};
