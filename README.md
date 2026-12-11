# Max Weight Matching – "Matchmaker"

A C++ program that finds a **maximum weight matching** in an undirected graph: it pairs up people so that every person is in at most one pair and the total "relation potential" of the chosen pairs is as large as possible.

Created as a university project at Gdańsk University of Technology.

## How it works

The program first checks with BFS whether the graph is **bipartite**, then picks the algorithm:

- **Bipartite graph → min-cost flow.** Source → one side → other side → sink, every edge with capacity 1 and cost `-weight`. Augmenting paths are found with **SPFA** (Bellman–Ford with a queue); the algorithm stops when no path improves the total weight.
- **General graph → bitmask DP.** `dp[mask]` is the best total weight when the people in `mask` are already decided. For the first undecided person we either leave them unmatched or pair them with a free neighbour. Complexity O(2ⁿ · deg).

A small custom `Vector<T>` class is used instead of `std::vector`.

## Input format

```
T                 number of test cases
n m               number of people and relations
a b w             m lines: people a and b (1-indexed), potential w
```

For each test case the program prints the maximum total potential.

## Build and run

```bash
g++ -std=c++17 -O2 max_weight_matching.cpp -o max_weight_matching
./max_weight_matching < input.txt
```

## Example

Input:
```
2
4 3
1 2 5
2 3 7
3 4 4
3 3
1 2 1
2 3 2
1 3 3
```

Output:
```
9
3
```

The first graph is a path (bipartite), best pairs are (1,2) and (3,4). The second is a triangle (not bipartite), only one pair fits, the best one has weight 3.

## Limitations

The DP for non-bipartite graphs works only for **n ≤ 24** people; for larger non-bipartite graphs the program returns `0`. A general solution would need Edmonds' blossom algorithm.
