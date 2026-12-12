/**
 * @file best_time_to_buy_and_sell_stock_with_transaction_fee.cpp
 * @brief Unit tests for LeetCode 714: Best Time to Buy and Sell Stock with Transaction Fee.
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

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/11_stocks/best_time_to_buy_and_sell_stock_with_transaction_fee.cpp"

int main() {
    Solution solution;
    std::vector<int> p1={1,3,2,8,4,9}; assert(solution.maxProfit(p1,2)==8); std::vector<int> p2={1,3,7,5,10,3}; assert(solution.maxProfit(p2,3)==6);
    return 0;
}
