/**
 * @file word_break.cpp
 * @brief LeetCode 139: Word Break.
 *
 * Problem: Word Break
 * Difficulty: Medium
 * URL: https://leetcode.com/problems/word-break/
 *
 * Given a string s and a dictionary of strings wordDict, return true if s can be segmented into a space-separated sequence of one or more dictionary words.
 *
 * Note that the same word in the dictionary may be reused multiple times in the segmentation.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "leetcode", wordDict = ["leet","code"]
 * Output: true
 * Explanation: Return true because "leetcode" can be segmented as "leet code".
 *
 * Example 2:
 *
 * Input: s = "applepenapple", wordDict = ["apple","pen"]
 * Output: true
 * Explanation: Return true because "applepenapple" can be segmented as "apple pen apple".
 * Note that you are allowed to reuse a dictionary word.
 *
 * Example 3:
 *
 * Input: s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
 * Output: false
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 300
 *
 * - 1 <= wordDict.length <= 1000
 *
 * - 1 <= wordDict[i].length <= 20
 *
 * - s and wordDict[i] consist of only lowercase English letters.
 *
 * - All the strings of wordDict are unique.
 */

#include <string>
#include <vector>

/**
 * At every i-th subsequence.
 *
 * Condition 1: s[i-|w|..i] is in wordDict
 * Condition 2: s[0..i-|w|] is valid, i.e. dp[i-|w|]
 *
 * dp[i] = Condition 1 and Condition 2 for any word in wordDict
 *
 * Base case:
 * dp[Empty String] = true     // Assume empty string is valid
 */
class Solution
{
public:
    bool wordBreak(std::string s, std::vector<std::string> &wordDict)
    {
        size_t n = s.size();
        std::vector<bool> dp(n + 1);

        dp[0] = true; // base case

        // Initial case: first 1-character subsequence at 0-th index.
        for (int i = 1; i <= n; ++i)
        {
            for (const auto &word : wordDict)
            {
                if (word.size() > i)
                    continue;

                // Check Condition 1
                if (s.substr(i - word.size(), word.size()) != word)
                    continue;

                // Check Condition 2
                if (dp[i - word.size()])
                {
                    dp[i] = true;
                    break;  // Break the loop for efficiency since we are checking for ANY
                }
            }
        }

        return dp[s.size()];
    }
};
