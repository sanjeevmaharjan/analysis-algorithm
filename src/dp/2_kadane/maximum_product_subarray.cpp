/**
 * @file maximum_product_subarray.cpp
 * @brief LeetCode 152: Maximum Product Subarray.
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

#include <string>
#include <vector>

/**
 * Maximum product subarray.
 *
 * State:     maxP[i] = largest product of a subarray ending at position i,
 *            minP[i] = smallest product of a subarray ending at position i
 *            (1-based, nums[1..n]).
 * Recurrence: maxP[i] = max(nums[i], maxP[i-1] * nums[i], minP[i-1] * nums[i])
 *             minP[i] = min(nums[i], maxP[i-1] * nums[i], minP[i-1] * nums[i])
 *            - start fresh at i, or extend the best/worst subarray ending
 *              at i-1.
 * Base case: maxP[1] = minP[1] = nums[1].
 * Answer:    max(maxP[1], ..., maxP[n]) - the best subarray can end anywhere.
 *
 * Why both extremes: a negative nums[i] flips the order, so the most
 * negative product so far becomes the largest when multiplied by it.
 * Without minP, that case is missed. A 0 resets both to 0 and the answer
 * is unaffected; the recurrence handles it on its own.
 *
 * Example: nums = [-2, 3, -4]
 *          maxP = [-2, 3, 24], minP = [-2, -6, -12]  ->  answer 24
 *          (whole array; -6 * -4 = 24).
 */
class Solution
{
public:
    int maxProduct(std::vector<int> &nums)
    {
        int maxP = nums[0], minP = nums[0], ans = nums[0];
        for (int i = 1; i < nums.size(); ++i)
        {
            int x = nums[i];
            int cand1 = maxP * x, cand2 = minP * x;
            maxP = std::max({x, cand1, cand2});
            minP = std::min({x, cand1, cand2});
            ans = std::max(ans, maxP);
        }
        return ans;
    }

    /**
     * Tighter form: if nums[i] < 0, swap maxP and minP first - the flip is
     * exactly what the swap does - then maxP = max(x, maxP * x) and
     * minP = min(x, minP * x). Unlike the sum version there is no one-max
     * trick here: the sign flip means both extremes are genuinely needed.
     */
    int maxProductOptimized(std::vector<int> &nums)
    {
        auto swap = [](long long &a, long long &b)
        {
            long long temp = a;
            a = b;
            b = temp;
        };

        long long maxP = nums[0], minP = nums[0], ans = nums[0];
        for (int i = 1; i < (int)nums.size(); ++i)
        {
            long long x = nums[i];
            if (x < 0)
                swap(maxP, minP);
            maxP = std::max(x, maxP * x);
            minP = std::min(x, minP * x);
            ans = std::max(ans, maxP);
        }
        return (int)ans;
    }
};
