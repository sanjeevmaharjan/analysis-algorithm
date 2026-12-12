/**
 * @file fibonacci_number.cpp
 * @brief LeetCode 509: Fibonacci Number.
 *
 * Problem: Fibonacci Number
 * Difficulty: Easy
 * URL: https://leetcode.com/problems/fibonacci-number/
 *
 * The Fibonacci numbers, commonly denoted F(n) form a sequence, called the Fibonacci sequence, such that each number is the sum of the two preceding ones, starting from 0 and 1. That is,
 *
 * F(0) = 0, F(1) = 1
 * F(n) = F(n - 1) + F(n - 2), for n > 1.
 *
 * Given n, calculate F(n).
 *
 *  
 *
 * Example 1:
 *
 * Input: n = 2
 * Output: 1
 * Explanation: F(2) = F(1) + F(0) = 1 + 0 = 1.
 *
 * Example 2:
 *
 * Input: n = 3
 * Output: 2
 * Explanation: F(3) = F(2) + F(1) = 1 + 1 = 2.
 *
 * Example 3:
 *
 * Input: n = 4
 * Output: 3
 * Explanation: F(4) = F(3) + F(2) = 2 + 1 = 3.
 *
 *  
 *
 * Constraints:
 *
 * - 0 <= n <= 30
 */

#include <string>
#include <vector>

// 2x2 matrix [[a, b], [c, d]]
struct Mat
{
    int a, b, c, d;
};

Mat mul(const Mat &x, const Mat &y)
{
    return {
        x.a * y.a + x.b * y.c,
        x.a * y.b + x.b * y.d,
        x.c * y.a + x.d * y.c,
        x.c * y.b + x.d * y.d};
}

Mat matPow(Mat base, int n)
{
    Mat res{1, 0, 0, 1}; // identity matrix
    while (n > 0)
    {
        if (n & 1)
            res = mul(res, base);
        base = mul(base, base);
        n >>= 1;
    }
    return res;
}

/**
 * Similar to climbing stairs. Used matrix-exponentiation for fun. **Is not a dp-based solution**
 */
class Solution
{
public:
    int fib(int n)
    {
        if (n == 0)
            return 0;
        Mat m = matPow({1, 1, 1, 0}, n);
        return m.b; // F(n) is the top-right entry of M^n
    }
};
