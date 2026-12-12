/**
 * @file longest_increasing_subsequence.cpp
 * @brief Unit tests for LeetCode 300: Longest Increasing Subsequence.
 *
 * Problem: Longest Increasing Subsequence
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/longest-increasing-subsequence/
 *
 * Given an integer array nums, return the length of the longest strictly increasing subsequence.
 *
 *  
 *
 * Example 1:
 *
 * Input: nums = [10,9,2,5,3,7,101,18]
 * Output: 4
 * Explanation: The longest increasing subsequence is [2,3,7,101], therefore the length is 4.
 *
 * Example 2:
 *
 * Input: nums = [0,1,0,3,2,3]
 * Output: 4
 *
 * Example 3:
 *
 * Input: nums = [7,7,7,7,7,7,7]
 * Output: 1
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 2500
 *
 * - -104 <= nums[i] <= 104
 *
 *  
 *
 * Follow up: Can you come up with an algorithm that runs in O(n log(n)) time complexity?
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/7_lis/longest_increasing_subsequence.cpp"

int main() {
    Solution solution;
    std::vector<int> n1={10,9,2,5,3,7,101,18}; assert(solution.lengthOfLIS(n1)==4); std::vector<int> n2={0,1,0,3,2,3}; assert(solution.lengthOfLIS(n2)==4);
    return 0;
}
