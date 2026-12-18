# Competitive Programming Library

A C++ library of the algorithms, data structures and tricks I use for problem solving, built from my Notion competitive-programming notes.

Every implementation is a standalone `.cpp` file that compiles on its own (`g++ -std=c++17`). Each file starts with a short English header: what the technique does, the key idea, the complexity, and the Notion note it came from. The original Arabic explanations stay in Notion; this repository keeps the code and the insight, not the articles.

Target: ECPC / ACPC preparation.

## Structure

```
competitive-programming-library/
├── Data_Structures/
│   ├── DSU/
│   ├── Dynamic_Segment_Tree/
│   ├── Fenwick_Tree/
│   ├── Lazy_Segment_Tree/
│   ├── Mo_Algorithm/
│   ├── Segment_Tree/
│   ├── Segment_Tree_2D/
│   ├── Sparse_Table/
│   ├── Sqrt_Decomposition/
│   └── Trie/
├── Graphs/
│   ├── Bridges_Articulation/
│   ├── LCA/
│   ├── MST/
│   ├── SCC/
│   ├── Shortest_Paths/
│   └── Tree_Algorithms/
├── Dynamic_Programming/
│   ├── Bitmask_DP/
│   ├── Digit_DP/
│   ├── Knapsack/
│   └── Other_DP/
├── Strings/
│   └── Hashing/
├── Mathematics/
│   ├── Combinatorics/
│   ├── Modular_Arithmetic/
│   └── Number_Theory/
├── Algorithms/
│   ├── Backtracking/
│   └── Coordinate_Compression/
├── Bitwise/
├── Greedy/
├── Tricks/
├── Miscellaneous/
│   └── Big_Integer_Strings/
└── tests/
└── README.md
```

## Index

| Category | Subcategory | File | What it does | Complexity |
|---|---|---|---|---|
| Data Structures | DSU | [dsu_simple_union.cpp](Data_Structures/DSU/dsu_simple_union.cpp) | Merges by making the smaller leader the parent of the bigger one, which keeps | O(n) worst case per find without path compression. |
| Data Structures | DSU | [dsu_union_by_size_alt.cpp](Data_Structures/DSU/dsu_union_by_size_alt.cpp) ⚠️ | see the file header |  |
| Data Structures | DSU | [dsu_union_by_size_path_compression.cpp](Data_Structures/DSU/dsu_union_by_size_path_compression.cpp) | find_root flattens the path on the way back (amortised near O(1)); union | O(alpha(n)) amortised per operation. |
| Data Structures | Dynamic Segment Tree | [point_add_range_sum.cpp](Data_Structures/Dynamic_Segment_Tree/point_add_range_sum.cpp) | Nodes are created only along the paths that are actually touched, so the | O(log C) per update and query, C = coordinate range size. |
| Data Structures | Fenwick Tree | [bit_full_template.cpp](Data_Structures/Fenwick_Tree/bit_full_template.cpp) | Point add, prefix sum, range sum, point set, plus lower_bound on the prefix | O(log n) per operation, O(n) memory. |
| Data Structures | Lazy Segment Tree | [range_assign_range_sum.cpp](Data_Structures/Lazy_Segment_Tree/range_assign_range_sum.cpp) | A node marked lazy means "this whole range has this value" and its sum is | O(n) build, O(log n) per range update and query. |
| Data Structures | Mo Algorithm | [distinct_values_in_range.cpp](Data_Structures/Mo_Algorithm/distinct_values_in_range.cpp) | Offline queries. Brute force answer per query but sort the queries by | O((n + q) * sqrt(n)). |
| Data Structures | Mo Algorithm | [mo_hilbert_order.cpp](Data_Structures/Mo_Algorithm/mo_hilbert_order.cpp) | Instead of sorting by (block of l, r), the queries are sorted by their | O((n + q) sqrt n) with a much smaller constant. |
| Data Structures | Segment Tree | [kth_one.cpp](Data_Structures/Segment_Tree/kth_one.cpp) | The tree stores counts. To find the k-th one, descend: if the left child has | O(log n) per update and per query. |
| Data Structures | Segment Tree | [point_update_range_sum.cpp](Data_Structures/Segment_Tree/point_update_range_sum.cpp) | node/segment struct version. The tree is padded to a power of two, so every | O(n) build, O(log n) update and query, O(4n) memory. |
| Data Structures | Segment Tree 2D | [point_add_range_sum_2d.cpp](Data_Structures/Segment_Tree_2D/point_add_range_sum_2d.cpp) | Each x-node owns a full segment tree over the y dimension. Building a node | O(n*m) build, O(log n * log m) update and query, O(16*n*m) memory. |
| Data Structures | Sparse Table | [range_min_query.cpp](Data_Structures/Sparse_Table/range_min_query.cpp) | st[i][k] holds the minimum over 2^k elements starting at i; a query merges |  |
| Data Structures | Sqrt Decomposition | [lazy_range_add_range_assign_range_sum.cpp](Data_Structures/Sqrt_Decomposition/lazy_range_add_range_assign_range_sum.cpp) | Each block keeps its sum plus two lazy tags. Assign and add interact: an | O(sqrt n) per operation. |
| Data Structures | Sqrt Decomposition | [point_update_range_min.cpp](Data_Structures/Sqrt_Decomposition/point_update_range_min.cpp) | The array is split into blocks of size sqrt(n). Each block stores the merge |  |
| Data Structures | Sqrt Decomposition | [sqrt_on_sets.cpp](Data_Structures/Sqrt_Decomposition/sqrt_on_sets.cpp) | Sets are split by size around sqrt(total elements): small sets are updated | O(sqrt) per update and query. |
| Data Structures | Trie | [binary_trie_insert_delete_max_xor.cpp](Data_Structures/Trie/binary_trie_insert_delete_max_xor.cpp) | Each node has two children plus a per-branch frequency counter, so a delete | O(32) per operation for 32-bit values. |
| Data Structures | Trie | [max_xor_subarray.cpp](Data_Structures/Trie/max_xor_subarray.cpp) | subarray xor(l..r) = prefix[r] ^ prefix[l-1]. Keep every prefix xor in a | O(n * B), B = number of bits. |
| Data Structures | Trie | [string_trie_prefix_count.cpp](Data_Structures/Trie/string_trie_prefix_count.cpp) | Every node keeps `prefix` (strings passing through it) and `end` (strings | O(/s/) per insert, O(/s/) per prefix query. |
| Graphs | Bridges Articulation | [articulation_points.cpp](Graphs/Bridges_Articulation/articulation_points.cpp) | tin = entry time in the DFS, low = smallest tin reachable from the subtree. | O(n + m). |
| Graphs | Bridges Articulation | [bridges.cpp](Graphs/Bridges_Articulation/bridges.cpp) | An edge (v, child) is a bridge exactly when low[child] > tin[v]: nothing in | O(n + m). |
| Graphs | LCA | [lca_and_kth_ancestor_lambdas.cpp](Graphs/LCA/lca_and_kth_ancestor_lambdas.cpp) | get_k walks the set bits of k up the ancestor table; lca levels the two nodes | O(log n) per query. |
| Graphs | LCA | [lca_binary_lifting.cpp](Graphs/LCA/lca_binary_lifting.cpp) | ancs[v][i] is the 2^i-th ancestor of v; lifting the deeper node to the same | O(n log n) build, O(log n) per query. |
| Graphs | LCA | [min_max_edge_on_path.cpp](Graphs/LCA/min_max_edge_on_path.cpp) ⚠️ | Alongside ancs[v][i] the note stores mx[v][i] and mn[v][i], the maximum and | O(n log n) build, O(log n) per query. |
| Graphs | MST | [kruskal_mst.cpp](Graphs/MST/kruskal_mst.cpp) | Sort the edges by weight, then take an edge whenever its endpoints are in | O(m log m). |
| Graphs | SCC | [kosaraju_scc.cpp](Graphs/SCC/kosaraju_scc.cpp) ⚠️ | First DFS pushes nodes by finish time, then the edges are reversed and a | O(n + m). |
| Graphs | Shortest Paths | [bellman_ford.cpp](Graphs/Shortest_Paths/bellman_ford.cpp) | Relaxes every edge n-1 times (a shortest path has at most n-1 edges), then | O(n * m) time, O(n) memory. |
| Graphs | Shortest Paths | [bellman_ford_negative_cycle.cpp](Graphs/Shortest_Paths/bellman_ford_negative_cycle.cpp) | Initialises every distance to 0 instead of one source, so the relaxation | O(n * m) time, O(n) memory. |
| Graphs | Shortest Paths | [dijkstra.cpp](Graphs/Shortest_Paths/dijkstra.cpp) | Pop the closest unvisited node, relax its edges, push improved distances. |  |
| Graphs | Shortest Paths | [floyd_warshall.cpp](Graphs/Shortest_Paths/floyd_warshall.cpp) | dist[i][j] through an intermediate vertex k, for every k in order. Works with | O(n^3) time, O(n^2) memory. |
| Graphs | Shortest Paths | [zero_one_bfs.cpp](Graphs/Shortest_Paths/zero_one_bfs.cpp) ⚠️ | A deque replaces the priority queue: a 0-weight edge pushes to the front, a | O(n + m). |
| Graphs | Tree Algorithms | [farthest_node_from.cpp](Graphs/Tree_Algorithms/farthest_node_from.cpp) ⚠️ | The lambda returns {farthest node, distance} for its subtree and keeps the | O(n). |
| Graphs | Tree Algorithms | [tree_depth.cpp](Graphs/Tree_Algorithms/tree_depth.cpp) | Plain DFS carrying the parent so the walk does not go back up; the deepest | O(n). |
| Dynamic Programming | Bitmask DP | [bitmask_dp_example.cpp](Dynamic_Programming/Bitmask_DP/bitmask_dp_example.cpp) | A bitmask holds which elements are already used, so the state is | O(2^n * n) states. |
| Dynamic Programming | Digit DP | [digit_dp_example.cpp](Dynamic_Programming/Digit_DP/digit_dp_example.cpp) | The number is processed as a string, one digit per state, with a flag for |  |
| Dynamic Programming | Knapsack | [coin_change_count_ordered.cpp](Dynamic_Programming/Knapsack/coin_change_count_ordered.cpp) | Memoised recursion over the remaining sum; at each state every coin is tried, | O(target * coins) states. |
| Dynamic Programming | Knapsack | [coin_change_count_unordered.cpp](Dynamic_Programming/Knapsack/coin_change_count_unordered.cpp) ⚠️ | The coin loop is outside and the sum loop inside, so each multiset is counted | O(sum * coins). |
| Dynamic Programming | Knapsack | [knapsack_01_memo.cpp](Dynamic_Programming/Knapsack/knapsack_01_memo.cpp) | take-or-leave per item, memo keyed by both the item and the remaining weight. | O(n * capacity). |
| Dynamic Programming | Knapsack | [knapsack_by_value.cpp](Dynamic_Programming/Knapsack/knapsack_by_value.cpp) | When the capacity is huge but the total value is small, dp[v] = minimum | O(n * total value). |
| Dynamic Programming | Other DP | [count_paths_recursion.cpp](Dynamic_Programming/Other_DP/count_paths_recursion.cpp) | The state is the current index, the transition tries every allowed move. |  |
| Dynamic Programming | Other DP | [edit_distance.cpp](Dynamic_Programming/Other_DP/edit_distance.cpp) | dp[i][j] over the two prefixes; equal characters cost nothing, otherwise | O(n * m) time and memory. |
| Dynamic Programming | Other DP | [fibonacci_memo.cpp](Dynamic_Programming/Other_DP/fibonacci_memo.cpp) | The recursion is unchanged; a dp array remembers states that would otherwise | O(n) states, O(1) transition. |
| Dynamic Programming | Other DP | [generate_subsets_recursion.cpp](Dynamic_Programming/Other_DP/generate_subsets_recursion.cpp) | At each index you either take the element or leave it, and the base case | O(2^n) outputs. |
| Dynamic Programming | Other DP | [lcs_with_reconstruction.cpp](Dynamic_Programming/Other_DP/lcs_with_reconstruction.cpp) | Fill the usual lcs[i][j] table, then walk back from (n, m): equal characters | O(n*m) time and memory. |
| Dynamic Programming | Other DP | [longest_increasing_subsequence.cpp](Dynamic_Programming/Other_DP/longest_increasing_subsequence.cpp) | f(i) = length of the LIS ending at i, computed by trying every j < i with | O(n^2). |
| Dynamic Programming | Other DP | [max_subarray_kadane.cpp](Dynamic_Programming/Other_DP/max_subarray_kadane.cpp) | Keep the best sum ending at the current index; either extend it with the next | O(n) time, O(1) memory. |
| Dynamic Programming | Other DP | [print_all_paths_dp.cpp](Dynamic_Programming/Other_DP/print_all_paths_dp.cpp) | dp[i][j] holds the list of paths reaching that cell, so the answer is |  |
| Dynamic Programming | Other DP | [range_dp_groups.cpp](Dynamic_Programming/Other_DP/range_dp_groups.cpp) | dp[l][r][side] over a range plus a take/leave side, with a visited array so |  |
| Dynamic Programming | Other DP | [range_dp_worked_example.cpp](Dynamic_Programming/Other_DP/range_dp_worked_example.cpp) | The note's second style: choose a split point inside the range and combine |  |
| Strings | Hashing | [hash_64bit_random.cpp](Strings/Hashing/hash_64bit_random.cpp) | No modular multiplication cost and no fixed modulus to attack: the base and |  |
| Strings | Hashing | [modular_hash_template.cpp](Strings/Hashing/modular_hash_template.cpp) | hash(s) = sum s[i] * base^i mod MOD. add/sub/mul/power/inv/divide wrap the | O(/s/ log /s/) with this power-per-position form; O(/s/) if you |
| Strings | Hashing | [multi_mod_hash_init.cpp](Strings/Hashing/multi_mod_hash_init.cpp) | Comparing several independent moduli makes a collision practically |  |
| Strings | Hashing | [prefix_hash_substring_compare.cpp](Strings/Hashing/prefix_hash_substring_compare.cpp) | pre[i] = hash of s[0..i]. hash(l..r) = (pre[r] - pre[l-1]) / base^l, which | O(n log n) build, O(log n) per query with power() on the fly. |
| Strings | Hashing | [rolling_window_count_occurrences.cpp](Strings/Hashing/rolling_window_count_occurrences.cpp) | Slide a window of /t/ characters over s, maintaining the window hash by | O(/s/ log /s/) with per-step power(); O(/s/) with precomputed powers. |
| Mathematics | Combinatorics | [derangements.cpp](Mathematics/Combinatorics/derangements.cpp) ⚠️ | D(0) = 1, D(1) = 0, D(n) = (n-1) * (D(n-1) + D(n-2)). |  |
| Mathematics | Combinatorics | [ncr_npr_modular.cpp](Mathematics/Combinatorics/ncr_npr_modular.cpp) | add, sub, mul, power, inv, divide under a global MOD, then fact[], invfact[] | O(N) precomputation, O(1) per nCr. |
| Mathematics | Modular Arithmetic | [fast_power.cpp](Mathematics/Modular_Arithmetic/fast_power.cpp) | Squares the base and halves the exponent, multiplying into the result on every | O(log b). |
| Mathematics | Number Theory | [chinese_remainder_theorem.cpp](Mathematics/Number_Theory/chinese_remainder_theorem.cpp) | Builds the product of the moduli, then for each congruence adds | O(k log M). |
| Mathematics | Number Theory | [divisors_by_sqrt.cpp](Mathematics/Number_Theory/divisors_by_sqrt.cpp) | Pair each i dividing n with n/i, and add n/i only when i*i != n so the | O(sqrt n). |
| Mathematics | Number Theory | [divisors_from_factorization.cpp](Mathematics/Number_Theory/divisors_from_factorization.cpp) | DFS over the prime map: at each prime take every exponent from 0 to its | O(number of divisors * number of distinct primes). |
| Mathematics | Number Theory | [extended_gcd.cpp](Mathematics/Number_Theory/extended_gcd.cpp) | Returns gcd(a, b) and fills x, y with a solution of a*x + b*y = gcd(a, b). | O(log min(a, b)). |
| Mathematics | Number Theory | [sieve_of_eratosthenes.cpp](Mathematics/Number_Theory/sieve_of_eratosthenes.cpp) | Marks every multiple of each prime starting from i*i (smaller multiples were | O(N log log N) time, O(N) memory. |
| Mathematics | Number Theory | [sieve_to_1e7.cpp](Mathematics/Number_Theory/sieve_to_1e7.cpp) | The note's version for the upper end of the usual limits; see | O(N log log N). |
| Mathematics | Number Theory | [smallest_prime_factor_factorization.cpp](Mathematics/Number_Theory/smallest_prime_factor_factorization.cpp) | spf[x] = smallest prime dividing x, built by sieving and only writing a value | O(MAXN log log MAXN) build, O(log x) per factorisation. |
| Algorithms | Backtracking | [grid_paths_backtracking.cpp](Algorithms/Backtracking/grid_paths_backtracking.cpp) | The grid, the visited mark and the target are state; a wrong branch is undone |  |
| Algorithms | Backtracking | [n_queens_backtracking.cpp](Algorithms/Backtracking/n_queens_backtracking.cpp) | is_safe checks the row, the column and both diagonals; placing a queen and |  |
| Algorithms | Coordinate Compression | [compress.cpp](Algorithms/Coordinate_Compression/compress.cpp) | Replaces every value by its rank among the sorted distinct values, so an | O(n log n) time, O(n) extra memory. |
| Bitwise | - | [bit_set_in_range.cpp](Bitwise/bit_set_in_range.cpp) | The note builds the answer by walking the bits from the most significant one, |  |
| Greedy | - | [interval_scheduling.cpp](Greedy/interval_scheduling.cpp) | Sort by end time and take every interval that starts at or after the end of | O(n log n). |
| Greedy | - | [non_overlapping_intervals_leetcode.cpp](Greedy/non_overlapping_intervals_leetcode.cpp) | Same greedy as interval scheduling, counting removals instead of kept | O(n log n). |
| Tricks | - | [custom_sort_comparator.cpp](Tricks/custom_sort_comparator.cpp) | A comparator answers "who comes first?". Return true when a must be placed |  |
| Tricks | - | [frequency_array_offset.cpp](Tricks/frequency_array_offset.cpp) | A plain frequency array needs value >= 0. Subtracting the minimum value | O(n) time, O(max - min) memory. |
| Tricks | - | [interactive_problem_template.cpp](Tricks/interactive_problem_template.cpp) | The judge hides the input. You print a query, flush, then read the answer. |  |
| Miscellaneous | Big Integer Strings | [big_integer_strings.cpp](Miscellaneous/Big_Integer_Strings/big_integer_strings.cpp) | normalize (strip leading zeros), add, subtract (a >= b), multiply, divide by | O(len) for add/sub/mod/div, O(len(a)*len(b)) for multiply. |
| Miscellaneous | - | [template.cpp](Miscellaneous/template.cpp) | The macro block that appears at the top of almost every note in the |  |
| tests | - | [bit.cpp](tests/bit.cpp) | see the file header |  |
| tests | - | [dsu.cpp](tests/dsu.cpp) | see the file header |  |
| tests | - | [lazy_segment_tree.cpp](tests/lazy_segment_tree.cpp) | see the file header |  |
| tests | - | [lca.cpp](tests/lca.cpp) | see the file header |  |
| tests | - | [mo.cpp](tests/mo.cpp) | see the file header |  |
| tests | - | [ncr.cpp](tests/ncr.cpp) | see the file header |  |
| tests | - | [segment_tree.cpp](tests/segment_tree.cpp) | see the file header |  |
| tests | - | [segment_tree_2d.cpp](tests/segment_tree_2d.cpp) | see the file header |  |
| tests | - | [sieve.cpp](tests/sieve.cpp) | see the file header |  |

## Needs review

These files are kept in the library but their implementation has a problem I did not silently patch. Each header documents what is wrong.

- [dsu_union_by_size_alt.cpp](Data_Structures/DSU/dsu_union_by_size_alt.cpp)
- [min_max_edge_on_path.cpp](Graphs/LCA/min_max_edge_on_path.cpp)
- [kosaraju_scc.cpp](Graphs/SCC/kosaraju_scc.cpp)
- [zero_one_bfs.cpp](Graphs/Shortest_Paths/zero_one_bfs.cpp)
- [farthest_node_from.cpp](Graphs/Tree_Algorithms/farthest_node_from.cpp)
- [coin_change_count_unordered.cpp](Dynamic_Programming/Knapsack/coin_change_count_unordered.cpp)
- [derangements.cpp](Mathematics/Combinatorics/derangements.cpp)

## Verification

Every file here compiles on its own with `g++ -std=c++17`. Ten were also run against small assertions, not just compiled: Fenwick tree, DSU, sieve of Eratosthenes, modular nCr, LCA, segment tree (point update, range sum), lazy segment tree (range assign), 2D segment tree, Mo algorithm (checked against a brute-force distinct count), and the prefix-hash substring comparison. The rest are compile-checked only, so treat any file in the review list with extra care.

Run them yourself with `bash tests/run_tests.sh` (compiles and executes every test in `tests/`).

## Notes on how this was built

- Source: my Notion workspace, read page by page (Arabic explanations read first, then the code blocks extracted).

- Implementations are preserved as written in the notes; the only edits are the ones a library needs: missing includes and macros added so each file compiles alone, and the defects listed above left in place and documented.

- Duplicate implementations of the same technique were merged to the most complete version (for example the two hashing notes are the same content, so only one set of files exists).

- Individual problem solutions from the notes are not included: they are problem-specific, not reusable implementations.

