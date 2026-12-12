/**
 * @file climbing_stairs.cpp
 * @brief Unit tests for LeetCode 70: Climbing Stairs.
 *
 * Problem: Climbing Stairs
 * Difficulty: Easy
 * URL: https://leetcode.com/problems/climbing-stairs/
 *
 * You are climbing a staircase. It takes n steps to reach the top.
 *
 * Each time you can either climb 1 or 2 steps. In how many distinct ways can you climb to the top?
 *
 *  
 *
 * Example 1:
 *
 * Input: n = 2
 * Output: 2
 * Explanation: There are two ways to climb to the top.
 * 1. 1 step + 1 step
 * 2. 2 steps
 *
 * Example 2:
 *
 * Input: n = 3
 * Output: 3
 * Explanation: There are three ways to climb to the top.
 * 1. 1 step + 1 step + 1 step
 * 2. 1 step + 2 steps
 * 3. 2 steps + 1 step
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= n <= 45
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/1_linear_dp/climbing_stairs.cpp"

int main() {
    Solution solution;
    assert(solution.climbStairs(1) == 1);
    assert(solution.climbStairs(2) == 2);
    assert(solution.climbStairs(3) == 3);
    assert(solution.climbStairs(45) == 1836311903);
    return 0;
}
