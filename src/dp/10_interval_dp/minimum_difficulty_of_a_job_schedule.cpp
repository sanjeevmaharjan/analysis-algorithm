/**
 * @file minimum_difficulty_of_a_job_schedule.cpp
 * @brief LeetCode 1335: Minimum Difficulty of a Job Schedule.
 *
 * Problem: Minimum Difficulty of a Job Schedule
 * Difficulty: Hard
 * URL: https://leetcode.com/problems/minimum-difficulty-of-a-job-schedule/
 *
 * You want to schedule a list of jobs in d days. Jobs are dependent (i.e To work on the ith job, you have to finish all the jobs j where 0 <= j < i).
 *
 * You have to finish at least one task every day. The difficulty of a job schedule is the sum of difficulties of each day of the d days. The difficulty of a day is the maximum difficulty of a job done on that day.
 *
 * You are given an integer array jobDifficulty and an integer d. The difficulty of the ith job is jobDifficulty[i].
 *
 * Return the minimum difficulty of a job schedule. If you cannot find a schedule for the jobs return -1.
 *
 *  
 *
 * Example 1:
 *
 * Input: jobDifficulty = [6,5,4,3,2,1], d = 2
 * Output: 7
 * Explanation: First day you can finish the first 5 jobs, total difficulty = 6.
 * Second day you can finish the last job, total difficulty = 1.
 * The difficulty of the schedule = 6 + 1 = 7
 *
 * Example 2:
 *
 * Input: jobDifficulty = [9,9,9], d = 4
 * Output: -1
 * Explanation: If you finish a job per day you will still have a free day. you cannot find a schedule for the given jobs.
 *
 * Example 3:
 *
 * Input: jobDifficulty = [1,1,1], d = 3
 * Output: 3
 * Explanation: The schedule is one job per day. total difficulty will be 3.
 *
 *  
 *
 * Constraints:
 *
 * - 1 <= jobDifficulty.length <= 300
 *
 * - 0 <= jobDifficulty[i] <= 1000
 *
 * - 1 <= d <= 10
 */

#include <string>
#include <vector>
#include <algorithm>

/**
 * State:     dp[day,i] = minimum schedule difficulty for the first i jobs
 *            (1-based, jobDifficulty[1..i]) done in exactly `day` days,
 *            at least one job per day.
 * Recurrence: fill day from 1..d and i increasing; choose j < i as the
 *            last job of the first day-1 days, so the last day takes jobs
 *            j+1..i and costs max(jobDifficulty[j+1..i]). Then
 *            dp[day,i] = min over j of dp[day-1,j] + that maximum.
 * Base case: dp[1,i] = max(jobDifficulty[1..i]);
 *            dp[day,i] is impossible when i < day.
 * Answer:    dp[d,n], or -1 when d > n (more days than jobs).
 *
 * Example: jobDifficulty = [6,5,4,3,2,1], d = 2
 *          dp[1,i] = [6, 6, 6, 6, 6, 6]
 *          dp[2,6] = min(6+5, 6+4, 6+3, 6+2, 6+1)
 *                  = min(11, 10, 9, 8, 7) = 7  ->  answer 7
 *          (day 1: first five jobs, day 2: last job)
 */
class Solution
{
public:
    int minDifficulty(std::vector<int>& jobDifficulty, int d) {
        int n = jobDifficulty.size();
        if (d > n)
            return -1;

        // A finite sentinel far above any real total (max 10 * 1000), so
        // adding a day's difficulty to it can never overflow.
        const int INF = 1000000000;
        std::vector<std::vector<int>> dp(d + 1, std::vector<int>(n + 1, INF));

        int hardest = 0;
        for (int i = 1; i <= n; ++i)
        {
            hardest = std::max(hardest, jobDifficulty[i - 1]);
            dp[1][i] = hardest;
        }

        for (int day = 2; day <= d; ++day)
        {
            for (int i = day; i <= n; ++i) // need at least `day` jobs
            {
                int lastDayMax = 0;
                // Walk j backwards, growing the last day one job at a
                // time so its maximum updates in O(1) per step.
                for (int j = i - 1; j >= day - 1; --j)
                {
                    lastDayMax = std::max(lastDayMax, jobDifficulty[j]);
                    if (dp[day - 1][j] != INF)
                        dp[day][i] = std::min(dp[day][i],
                                              dp[day - 1][j] + lastDayMax);
                }
            }
        }
        return dp[d][n];
    }
};
