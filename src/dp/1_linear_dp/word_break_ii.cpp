/**
 * @file word_break_ii.cpp
 * @brief LeetCode 140: Word Break II.
 *
 * Problem: Word Break II
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/word-break-ii/
 *
 * Given a string s and a dictionary of strings wordDict, add spaces in s to construct a sentence where each word is a valid dictionary word. Return all such possible sentences in any order.
 *
 * Note that the same word in the dictionary may be reused multiple times in the segmentation.
 *
 *  
 *
 * Example 1:
 *
 * Input: s = "catsanddog", wordDict = ["cat","cats","and","sand","dog"]
 * Output: ["cats and dog","cat sand dog"]
 *
 * Example 2:
 *
 * Input: s = "pineapplepenapple", wordDict = ["apple","pen","applepen","pine","pineapple"]
 * Output: ["pine apple pen apple","pineapple pen apple","pine applepen apple"]
 * Explanation: Note that you are allowed to reuse a dictionary word.
 *
 * Example 3:
 *
 * Input: s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
 * Output: []
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= s.length <= 20
 *
 * - 1 <= wordDict.length <= 1000
 *
 * - 1 <= wordDict[i].length <= 10
 *
 * - s and wordDict[i] consist of only lowercase English letters.
 *
 * - All the strings of wordDict are unique.
 *
 * - Input is generated in a way that the length of the answer doesn't exceed 105.
 */

#include <string>
#include <vector>
#include <iostream>

/**
 * Same as word break, instead of returning true / false, return the whole possible combinations.
 *
 * Store combinations(as int) and len > 0 means true.
 */
class Solution
{
public:
    std::vector<std::string> wordBreak(std::string s, std::vector<std::string> &wordDict)
    {
        size_t n = s.size();
        std::vector<std::vector<std::vector<int>>> dp(n + 1);

        dp[0] = {{}};
        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < (int)wordDict.size(); ++j) {
                const std::string& word = wordDict[j];
                int len = word.size();
                if (len > i) continue;
                if (s.substr(i - len, len) != word) continue;
                for (auto comb : dp[i - len]) {  // only combinations ending at i - len
                    comb.push_back(j);
                    dp[i].push_back(move(comb));
                }
            }
        }

        std::vector<std::string> result;
        for (auto& comb : dp[n]) {
            std::string r;
            for (int idx : comb) {
                if (!r.empty()) r += ' ';
                r += wordDict[idx];
            }
            result.push_back(move(r));
        }
        return result;
    }
};
