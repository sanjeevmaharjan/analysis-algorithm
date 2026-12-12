/**
 * @file best_time_to_buy_and_sell_stock_with_cooldown.cpp
 * @brief Unit tests for LeetCode 309: Best Time to Buy and Sell Stock with Cooldown.
 *
 * Problem: Best Time to Buy and Sell Stock with Cooldown
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/
 *
 * You are given an array prices where prices[i] is the price of a given stock on the ith day.
 *
 * Find the maximum profit you can achieve. You may complete as many transactions as you like (i.e., buy one and sell one share of the stock multiple times) with the following restrictions:
 *
 * - After you sell your stock, you cannot buy stock on the next day (i.e., cooldown one day).
 *
 * Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the stock before you buy again).
 *
 *  
 *
 * Example 1:
 *
 * Input: prices = [1,2,3,0,2]
 * Output: 3
 * Explanation: transactions = [buy, sell, cooldown, buy, sell]
 *
 * Example 2:
 *
 * Input: prices = [1]
 * Output: 0
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= prices.length <= 5000
 *
 * - 0 <= prices[i] <= 1000
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/11_stocks/best_time_to_buy_and_sell_stock_with_cooldown.cpp"

int main() {
    Solution solution;
    std::vector<int> p1={1,2,3,0,2}; assert(solution.maxProfit(p1)==3); std::vector<int> p2={1}; assert(solution.maxProfit(p2)==0);
    return 0;
}
