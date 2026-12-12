# LeetCode DP — the problems worth learning

687 DP-tagged problems on LeetCode. You don't need all of them: DP is a small set of
recurrence shapes, and each shape is learned from a few canonical problems. This list
is 70 problems in 14 groups. Do them in order within a group; the later groups assume
the earlier ones. If you can state the state definition and the recurrence for every
problem here, you can decompose essentially any DP problem you meet.

Sources for the selection: NeetCode 150 (1-D and 2-D DP sections, 23 problems) and
Striver's A2Z DP series (56 problems), extended with the patterns those two sets
under-cover: bitmask DP, digit DP, tree DP, and the stock series in full.

Status marks from your existing progression file (`leetcode-dp-progression.md`,
Nov 25, 2026): [x] coded, [~] reasoned / write-up done but not ticked as coded.

## How to use this list

Before coding each problem, write down the state definition ("`dp[i]` means…") and
the recurrence in words. If you can't state those two things, you're stuck on the
decomposition, not the code — that's the part worth drilling.
---

## 1. 1-D linear DP — the basics

The state is a prefix; each step depends on a few earlier states.

- [x] [70. Climbing Stairs](https://leetcode.com/problems/climbing-stairs/) (Easy)  [[climbing_stairs.cpp](src/dp/1_linear_dp/climbing_stairs.cpp)]
- [x] [746. Min Cost Climbing Stairs](https://leetcode.com/problems/min-cost-climbing-stairs/) (Easy)  [[min_cost_climbing_stairs.cpp](src/dp/1_linear_dp/min_cost_climbing_stairs.cpp)]
- [x] [509. Fibonacci Number](https://leetcode.com/problems/fibonacci-number/) (Easy) [[fibonacci_number.cpp](src/dp/1_linear_dp/fibonacci_number.cpp)]
- [x] [198. House Robber](https://leetcode.com/problems/house-robber/) (Medium) [[house_robber.cpp](src/dp/1_linear_dp/house_robber.cpp)]
- [x] [213. House Robber II](https://leetcode.com/problems/house-robber-ii/) (Medium) [[house_robber_ii.cpp](src/dp/1_linear_dp/house_robber_ii.cpp)]
- [x] [91. Decode Ways](https://leetcode.com/problems/decode-ways/) (Medium)  [[decode_ways.cpp](src/dp/1_linear_dp/decode_ways.cpp)]
- [x] [139. Word Break](https://leetcode.com/problems/word-break/) (Medium) [[word_break.cpp](src/dp/1_linear_dp/word_break.cpp)]
- [x] [140. Word Break II](https://leetcode.com/problems/word-break-ii/) (Hard) [[word_break_ii.cpp](src/dp/1_linear_dp/word_break_ii.cpp)]

## 2. Kadane's — best ending here

- [x] [53. Maximum Subarray](https://leetcode.com/problems/maximum-subarray/) (Medium)  [[maximum_subarray.cpp](src/dp/2_kadane/maximum_subarray.cpp)]
- [x] [152. Maximum Product Subarray](https://leetcode.com/problems/maximum-product-subarray/) (Medium) [[maximum_product_subarray.cpp](src/dp/2_kadane/maximum_product_subarray.cpp)]
- [ ] [918. Maximum Sum Circular Subarray](https://leetcode.com/problems/maximum-sum-circular-subarray/) (Medium) [[maximum_sum_circular_subarray.cpp](src/dp/2_kadane/maximum_sum_circular_subarray.cpp)]

## 3. Reachability and jumps

- [ ] [55. Jump Game](https://leetcode.com/problems/jump-game/) (Medium)  [[jump_game.cpp](src/dp/3_reachability_and_jumps/jump_game.cpp)]
- [ ] [45. Jump Game II](https://leetcode.com/problems/jump-game-ii/) (Medium) [[jump_game_ii.cpp](src/dp/3_reachability_and_jumps/jump_game_ii.cpp)]

## 4. Grid DP

- [~] [62. Unique Paths](https://leetcode.com/problems/unique-paths/) (Medium) [[unique_paths.cpp](src/dp/4_grid_dp/unique_paths.cpp)]
- [ ] [63. Unique Paths II](https://leetcode.com/problems/unique-paths-ii/) (Medium) [[unique_paths_ii.cpp](src/dp/4_grid_dp/unique_paths_ii.cpp)]
- [ ] [64. Minimum Path Sum](https://leetcode.com/problems/minimum-path-sum/) (Medium) [[minimum_path_sum.cpp](src/dp/4_grid_dp/minimum_path_sum.cpp)]
- [ ] [120. Triangle](https://leetcode.com/problems/triangle/) (Medium) [[triangle.cpp](src/dp/4_grid_dp/triangle.cpp)]
- [ ] [931. Minimum Falling Path Sum](https://leetcode.com/problems/minimum-falling-path-sum/) (Medium) [[minimum_falling_path_sum.cpp](src/dp/4_grid_dp/minimum_falling_path_sum.cpp)]
- [ ] [174. Dungeon Game](https://leetcode.com/problems/dungeon-game/) (Hard) [[dungeon_game.cpp](src/dp/4_grid_dp/dungeon_game.cpp)]
- [ ] [329. Longest Increasing Path in a Matrix](https://leetcode.com/problems/longest-increasing-path-in-a-matrix/) (Hard) [[longest_increasing_path_in_a_matrix.cpp](src/dp/4_grid_dp/longest_increasing_path_in_a_matrix.cpp)]

## 5. Knapsack — 0/1

One use per item. The loop order (items outer, capacity inner, backwards) is the lesson.

- [ ] [416. Partition Equal Subset Sum](https://leetcode.com/problems/partition-equal-subset-sum/) (Medium) [[partition_equal_subset_sum.cpp](src/dp/5_knapsack_01/partition_equal_subset_sum.cpp)]
- [ ] [494. Target Sum](https://leetcode.com/problems/target-sum/) (Medium) [[target_sum.cpp](src/dp/5_knapsack_01/target_sum.cpp)]
- [ ] [1049. Last Stone Weight II](https://leetcode.com/problems/last-stone-weight-ii/) (Medium) [[last_stone_weight_ii.cpp](src/dp/5_knapsack_01/last_stone_weight_ii.cpp)]
- [ ] [698. Partition to K Equal Sum Subsets](https://leetcode.com/problems/partition-to-k-equal-sum-subsets/) (Medium) [[partition_to_k_equal_sum_subsets.cpp](src/dp/5_knapsack_01/partition_to_k_equal_sum_subsets.cpp)]

## 6. Knapsack — unbounded

Items reusable. Coins outer / amount inner counts combinations; amount outer / coins inner counts permutations.

- [ ] [322. Coin Change](https://leetcode.com/problems/coin-change/) (Medium) [[coin_change.cpp](src/dp/6_knapsack_unbounded/coin_change.cpp)]
- [~] [518. Coin Change II](https://leetcode.com/problems/coin-change-ii/) (Medium) [[coin_change_ii.cpp](src/dp/6_knapsack_unbounded/coin_change_ii.cpp)]
- [ ] [279. Perfect Squares](https://leetcode.com/problems/perfect-squares/) (Medium) [[perfect_squares.cpp](src/dp/6_knapsack_unbounded/perfect_squares.cpp)]
- [ ] [377. Combination Sum IV](https://leetcode.com/problems/combination-sum-iv/) (Medium) [[combination_sum_iv.cpp](src/dp/6_knapsack_unbounded/combination_sum_iv.cpp)]

## 7. LIS and patience sorting

- [ ] [300. Longest Increasing Subsequence](https://leetcode.com/problems/longest-increasing-subsequence/) (Medium) [[longest_increasing_subsequence.cpp](src/dp/7_lis_patience_sorting/longest_increasing_subsequence.cpp)]
- [ ] [673. Number of Longest Increasing Subsequence](https://leetcode.com/problems/number-of-longest-increasing-subsequence/) (Medium) [[number_of_longest_increasing_subsequence.cpp](src/dp/7_lis_patience_sorting/number_of_longest_increasing_subsequence.cpp)]
- [ ] [646. Maximum Length of Pair Chain](https://leetcode.com/problems/maximum-length-of-pair-chain/) (Medium) [[maximum_length_of_pair_chain.cpp](src/dp/7_lis_patience_sorting/maximum_length_of_pair_chain.cpp)]
- [ ] [354. Russian Doll Envelopes](https://leetcode.com/problems/russian-doll-envelopes/) (Hard) [[russian_doll_envelopes.cpp](src/dp/7_lis_patience_sorting/russian_doll_envelopes.cpp)]

## 8. Two strings — LCS and alignment

State `dp[i][j]` = answer for the prefixes `s[:i]` and `t[:j]`; decide on the last
characters; fill top-left to bottom-right.

- [~] [1143. Longest Common Subsequence](https://leetcode.com/problems/longest-common-subsequence/) (Medium)  [[longest_common_subsequence.cpp](src/dp/8_two_strings_lcs_alignment/longest_common_subsequence.cpp)]
- [ ] [1035. Uncrossed Lines](https://leetcode.com/problems/uncrossed-lines/) (Medium) [[uncrossed_lines.cpp](src/dp/8_two_strings_lcs_alignment/uncrossed_lines.cpp)]
- [ ] [583. Delete Operation for Two Strings](https://leetcode.com/problems/delete-operation-for-two-strings/) (Medium) [[delete_operation_for_two_strings.cpp](src/dp/8_two_strings_lcs_alignment/delete_operation_for_two_strings.cpp)]
- [ ] [1092. Shortest Common Supersequence](https://leetcode.com/problems/shortest-common-supersequence/) (Hard) [[shortest_common_supersequence.cpp](src/dp/8_two_strings_lcs_alignment/shortest_common_supersequence.cpp)]
- [~] [72. Edit Distance](https://leetcode.com/problems/edit-distance/) (Medium) [[edit_distance.cpp](src/dp/8_two_strings_lcs_alignment/edit_distance.cpp)]
- [ ] [97. Interleaving String](https://leetcode.com/problems/interleaving-string/) (Medium) [[interleaving_string.cpp](src/dp/8_two_strings_lcs_alignment/interleaving_string.cpp)]
- [ ] [115. Distinct Subsequences](https://leetcode.com/problems/distinct-subsequences/) (Hard) [[distinct_subsequences.cpp](src/dp/8_two_strings_lcs_alignment/distinct_subsequences.cpp)]
- [ ] [44. Wildcard Matching](https://leetcode.com/problems/wildcard-matching/) (Hard) [[wildcard_matching.cpp](src/dp/8_two_strings_lcs_alignment/wildcard_matching.cpp)]
- [ ] [10. Regular Expression Matching](https://leetcode.com/problems/regular-expression-matching/) (Hard) [[regular_expression_matching.cpp](src/dp/8_two_strings_lcs_alignment/regular_expression_matching.cpp)]

## 9. One string — palindromes and intervals

Interval DP `dp[i][j]` over the substring `s[i..j]`, filled by increasing substring length.

- [ ] [5. Longest Palindromic Substring](https://leetcode.com/problems/longest-palindromic-substring/) (Medium) [[longest_palindromic_substring.cpp](src/dp/9_one_string_palindromes_and_intervals/longest_palindromic_substring.cpp)]
- [ ] [647. Palindromic Substrings](https://leetcode.com/problems/palindromic-substrings/) (Medium) [[palindromic_substrings.cpp](src/dp/9_one_string_palindromes_and_intervals/palindromic_substrings.cpp)]
- [ ] [516. Longest Palindromic Subsequence](https://leetcode.com/problems/longest-palindromic-subsequence/) (Medium) [[longest_palindromic_subsequence.cpp](src/dp/9_one_string_palindromes_and_intervals/longest_palindromic_subsequence.cpp)]
- [ ] [1312. Minimum Insertion Steps to Make a String Palindrome](https://leetcode.com/problems/minimum-insertion-steps-to-make-a-string-palindrome/) (Hard) [[minimum_insertion_steps_to_make_a_string_palindrome.cpp](src/dp/9_one_string_palindromes_and_intervals/minimum_insertion_steps_to_make_a_string_palindrome.cpp)]
- [ ] [132. Palindrome Partitioning II](https://leetcode.com/problems/palindrome-partitioning-ii/) (Hard) [[palindrome_partitioning_ii.cpp](src/dp/9_one_string_palindromes_and_intervals/palindrome_partitioning_ii.cpp)]
- [ ] [32. Longest Valid Parentheses](https://leetcode.com/problems/longest-valid-parentheses/) (Hard) [[longest_valid_parentheses.cpp](src/dp/9_one_string_palindromes_and_intervals/longest_valid_parentheses.cpp)]

## 10. Interval DP — think about the last operation

- [ ] [312. Burst Balloons](https://leetcode.com/problems/burst-balloons/) (Hard) [[burst_balloons.cpp](src/dp/10_interval_dp/burst_balloons.cpp)]
- [ ] [1039. Minimum Score Triangulation of Polygon](https://leetcode.com/problems/minimum-score-triangulation-of-polygon/) (Medium) [[minimum_score_triangulation_of_polygon.cpp](src/dp/10_interval_dp/minimum_score_triangulation_of_polygon.cpp)]
- [ ] [1547. Minimum Cost to Cut a Stick](https://leetcode.com/problems/minimum-cost-to-cut-a-stick/) (Hard) [[minimum_cost_to_cut_a_stick.cpp](src/dp/10_interval_dp/minimum_cost_to_cut_a_stick.cpp)]
- [ ] [410. Split Array Largest Sum](https://leetcode.com/problems/split-array-largest-sum/) (Hard) [[split_array_largest_sum.cpp](src/dp/10_interval_dp/split_array_largest_sum.cpp)]
- [ ] [1335. Minimum Difficulty of a Job Schedule](https://leetcode.com/problems/minimum-difficulty-of-a-job-schedule/) (Hard) [[minimum_difficulty_of_a_job_schedule.cpp](src/dp/10_interval_dp/minimum_difficulty_of_a_job_schedule.cpp)]

## 11. Stocks — state machines

The state is (day, holding?, transactions left / cooldown). One framework covers all six.

- [ ] [121. Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) (Easy) [[best_time_to_buy_and_sell_stock.cpp](src/dp/11_stocks/best_time_to_buy_and_sell_stock.cpp)]
- [ ] [122. Best Time to Buy and Sell Stock II](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-ii/) (Medium) [[best_time_to_buy_and_sell_stock_ii.cpp](src/dp/11_stocks/best_time_to_buy_and_sell_stock_ii.cpp)]
- [ ] [123. Best Time to Buy and Sell Stock III](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/) (Hard) [[best_time_to_buy_and_sell_stock_iii.cpp](src/dp/11_stocks/best_time_to_buy_and_sell_stock_iii.cpp)]
- [ ] [188. Best Time to Buy and Sell Stock IV](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/) (Hard) [[best_time_to_buy_and_sell_stock_iv.cpp](src/dp/11_stocks/best_time_to_buy_and_sell_stock_iv.cpp)]
- [ ] [309. Best Time to Buy and Sell Stock with Cooldown](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/) (Medium) [[best_time_to_buy_and_sell_stock_with_cooldown.cpp](src/dp/11_stocks/best_time_to_buy_and_sell_stock_with_cooldown.cpp)]
- [ ] [714. Best Time to Buy and Sell Stock with Transaction Fee](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-transaction-fee/) (Medium) [[best_time_to_buy_and_sell_stock_with_transaction_fee.cpp](src/dp/11_stocks/best_time_to_buy_and_sell_stock_with_transaction_fee.cpp)]

## 12. Matrix shapes

- [ ] [221. Maximal Square](https://leetcode.com/problems/maximal-square/) (Medium) [[maximal_square.cpp](src/dp/12_matrix_shapes/maximal_square.cpp)]
- [ ] [85. Maximal Rectangle](https://leetcode.com/problems/maximal-rectangle/) (Hard) [[maximal_rectangle.cpp](src/dp/12_matrix_shapes/maximal_rectangle.cpp)]
- [ ] [1277. Count Square Submatrices with All Ones](https://leetcode.com/problems/count-square-submatrices-with-all-ones/) (Medium) [[count_square_submatrices_with_all_ones.cpp](src/dp/12_matrix_shapes/count_square_submatrices_with_all_ones.cpp)]

## 13. Tree DP

The state is per node; the answer combines children's answers.

- [ ] [337. House Robber III](https://leetcode.com/problems/house-robber-iii/) (Medium) [[house_robber_iii.cpp](src/dp/13_tree_dp/house_robber_iii.cpp)]
- [ ] [124. Binary Tree Maximum Path Sum](https://leetcode.com/problems/binary-tree-maximum-path-sum/) (Hard) [[binary_tree_maximum_path_sum.cpp](src/dp/13_tree_dp/binary_tree_maximum_path_sum.cpp)]
- [ ] [968. Binary Tree Cameras](https://leetcode.com/problems/binary-tree-cameras/) (Hard) [[binary_tree_cameras.cpp](src/dp/13_tree_dp/binary_tree_cameras.cpp)]

## 14. Bitmask and digit DP — the advanced shapes

Bitmask: the state is a set of used items, encoded as bits. Digit: the state is
(position, tight, started, …) while building a number digit by digit.

- [ ] [526. Beautiful Arrangement](https://leetcode.com/problems/beautiful-arrangement/) (Medium) [[beautiful_arrangement.cpp](src/dp/14_bitmask_and_digit_dp/beautiful_arrangement.cpp)]
- [ ] [464. Can I Win?](https://leetcode.com/problems/can-i-win/) (Medium) [[can_i_win.cpp](src/dp/14_bitmask_and_digit_dp/can_i_win.cpp)]
- [ ] [847. Shortest Path Visiting All Nodes](https://leetcode.com/problems/shortest-path-visiting-all-nodes/) (Hard) [[shortest_path_visiting_all_nodes.cpp](src/dp/14_bitmask_and_digit_dp/shortest_path_visiting_all_nodes.cpp)]
- [ ] [233. Number of Digit One](https://leetcode.com/problems/number-of-digit-one/) (Hard) [[number_of_digit_one.cpp](src/dp/14_bitmask_and_digit_dp/number_of_digit_one.cpp)]
- [ ] [902. Numbers At Most N Given Digit Set](https://leetcode.com/problems/numbers-at-most-n-given-digit-set/) (Hard) [[numbers_at_most_n_given_digit_set.cpp](src/dp/14_bitmask_and_digit_dp/numbers_at_most_n_given_digit_set.cpp)]
- [ ] [1012. Numbers With Repeated Digits](https://leetcode.com/problems/numbers-with-repeated-digits/) (Hard) [[numbers_with_repeated_digits.cpp](src/dp/14_bitmask_and_digit_dp/numbers_with_repeated_digits.cpp)]

---

## Count

70 problems: 8 + 3 + 2 + 7 + 4 + 4 + 4 + 9 + 6 + 5 + 6 + 3 + 3 + 6.
Already done or reasoned from your progression file: 70, 746, 198 (in progress),
1143, 62, 518, 72. That leaves 63 to go.

## What this list deliberately leaves out

- **Greedy problems that look like DP** (e.g. Jump Game's greedy solution): covered
  in group 3 with a note to know both.
- **DP on graphs / shortest paths** (Bellman-Ford, Floyd-Warshall, DAG shortest path):
  graph algorithms, not DP practice — your CSCI 6850 notes already cover them.
- **Matrix exponentiation / closed forms**: not DP — no subproblems are computed and reused.
- **Niche LeetCode DP tags** (e.g. 887 Super Egg Drop, 466 Count the Repetitions):
  good stretch problems once the 75 are done, not part of the core.
