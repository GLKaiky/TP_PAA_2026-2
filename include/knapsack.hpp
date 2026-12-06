#pragma once
#include <vector>

/**
 * @file      knapsack.hpp
 * @author    Kaiky França dos Reis Silva
 * @brief     Core data structures for the 0/1 Knapsack Problem solvers.
 * @details   Defines the item representation (Box), problem input (Instance),
 *            execution metrics and optimal output (Result), and search-tree
 *            state (Node) used by the Branch-and-Bound solver.
 * @version   0.1
 * @date      2026-12-05
 * @copyright Copyright (c) 2026 Kaiky França dos Reis Silva
 */

/**
 * @brief Represents a single box (item) available to be loaded.
 */

struct Box
{
    int id;     ///< Original 0-based index used to restore item order after sorting in Branch-and-Bound.
    int weight; ///< Weight of the box (must be strictly positive).
    int value;  ///< Value (profit) of the box.
};

/**
 * @brief Represents a complete 0/1 Knapsack problem instance.
 */
struct Instance
{
    int capacity;           ///< Maximum weight capacity (W) of the truck/knapsack.
    std::vector<Box> boxes; ///< Collection of candidate boxes.
};

/**
 * @brief Stores the optimal solution and performance metrics of a solver run.
 */
struct Result
{
    long long optimal_value = 0; ///< Maximum total value achieved.
    std::vector<int> solution;   ///< Binary decision vector in original box order (1 = loaded, 0 = excluded).
    long long nodes_visited = 0; ///< Total number of search-tree nodes explored.
    long long nodes_pruned = 0;  ///< Total number of branches/nodes pruned by feasibility or optimality.
    double time_ms = 0.0;        ///< Elapsed execution time in milliseconds.
};

/**
 * @brief Represents a node in the Branch-and-Bound state-space tree.
 */
struct Node
{
    int level;              ///< Index of the last decided box in the sorted vector (-1 at the root).
    int weight;             ///< Cumulative weight of the boxes selected so far.
    long long value;        ///< Cumulative value of the boxes selected so far.
    double bound;           ///< Upper bound on the achievable profit from this node (fractional relaxation).
    std::vector<int> taken; ///< Binary decision vector (0/1) indexed according to the sorted boxes.

    /**
     * @brief Compares two nodes by their upper bound for max-heap ordering.
     * @param other Another search-tree node to compare against.
     * @return True if this node has a strictly smaller upper bound than @p other,
     *         causing std::priority_queue to prioritize nodes with higher bounds.
     */
    bool operator<(const Node &other) const
    {
        return bound < other.bound;
    }
};