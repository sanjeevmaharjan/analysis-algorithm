/**
 * @file maximum_product_subarray.cpp
 * @brief Unit tests for LeetCode 152: Maximum Product Subarray.
 *
 * Problem: Maximum Product Subarray
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/maximum-product-subarray/
 *
 * Given an integer array nums, find a subarray that has the largest product, and return the product.
 *
 * The test cases are generated so that the answer will fit in a 32-bit integer.
 *
 * Note that the product of an array with a single element is the value of that element.
 *
 *  
 *
 * ​​​​​​​Example 1:
 *
 * Input: nums = [2,3,-2,4]
 * Output: 6
 * Explanation: [2,3] has the largest product 6.
 *
 * Example 2:
 *
 * Input: nums = [-2,0,-1]
 * Output: 0
 * Explanation: The result cannot be 2, because [-2,-1] is not a subarray.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= nums.length <= 2 * 104
 *
 * - -10 <= nums[i] <= 10
 *
 * - The product of any subarray of nums is guaranteed to fit in a 32-bit integer.
 */

#include <cassert>
#include <vector>
#include <string>
#include <algorithm>

#include "../../../src/dp/2_kadane/maximum_product_subarray.cpp"

int main() {
    Solution solution;
    std::vector<int> n1={2,3,-2,4}; assert(solution.maxProduct(n1)==6); std::vector<int> n2={-2,0,-1}; assert(solution.maxProduct(n2)==0);
    return 0;
}
