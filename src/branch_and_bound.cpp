/**
 * @file      branch_and_bound.cpp
 * @author    Kaiky França dos Reis Silva and Samuel Horta de Faria
 * @brief     Implementation of the 0/1 Knapsack solver using Best-First Branch-and-Bound.
 * @details   Sorts items by decreasing value-to-weight ratio and uses a max-heap
 *            priority queue guided by a fractional-knapsack upper bound to prune
 *            infeasible and suboptimal branches.
 * @version   0.1
 * @date      2026-12-05
 * @copyright Copyright (c) 2026 Kaiky França dos Reis Silva
 */

#include "branch_and_bound.hpp"

#include <algorithm>
#include <chrono>
#include <queue>
#include <vector>

namespace
{
    /**
     * @brief Computes the fractional-knapsack upper bound for a search-tree node.
     *
     * Greedily adds remaining whole boxes (already sorted by decreasing value/weight ratio)
     * while capacity permits, then adds the fractional value of the next box if residual
     * capacity remains.
     *
     * @param node         Current search-tree node.
     * @param capacity     Maximum capacity (W) of the knapsack.
     * @param sorted_boxes Boxes sorted in descending order of value/weight ratio (weights > 0).
     * @return Upper bound on the maximum value attainable from @p node, or 0.0 if infeasible.
     */
    double compute_bound(
        const Node &node,
        int capacity,
        const std::vector<Box> &sorted_boxes)
    {
        // Infeasible node: weight already exceeds capacity
        if (node.weight > capacity)
        {
            return 0.0;
        }

        double profit_bound = static_cast<double>(node.value);
        int total_weight = node.weight;
        int n = static_cast<int>(sorted_boxes.size());
        int j = node.level + 1;

        // Pack complete boxes while they fit in the remaining capacity
        while (j < n && total_weight + sorted_boxes[j].weight <= capacity)
        {
            total_weight += sorted_boxes[j].weight;
            profit_bound += sorted_boxes[j].value;
            j++;
        }

        // If boxes and residual capacity remain, add the fractional part of the next box
        if (j < n)
        {
            int remaining = capacity - total_weight;
            profit_bound += remaining * (static_cast<double>(sorted_boxes[j].value) / sorted_boxes[j].weight);
        }

        return profit_bound;
    }

}
/**
 * @brief Solves the 0/1 Knapsack problem via Best-First Search Branch-and-Bound.
 * @param inst Problem instance containing the capacity and boxes (all box weights must be > 0).
 * @return Result structure containing the optimal solution (mapped to original box IDs),
 *         visited/pruned node counts, and total runtime in ms (including sorting and remapping).
 */

Result solve_branch_and_bound(const Instance &inst)
{
    Result res;
    int n = static_cast<int>(inst.boxes.size());
    res.solution.assign(n, 0);

    auto start = std::chrono::high_resolution_clock::now();

    // 1. Copy and sort boxes by decreasing value-to-weight ratio
    std::vector<Box> sorted_boxes = inst.boxes;
    std::sort(sorted_boxes.begin(), sorted_boxes.end(), [](const Box &a, const Box &b)
              { return (static_cast<double>(a.value) / a.weight) >
                       (static_cast<double>(b.value) / b.weight); });

    // 2. Initialize the priority queue (max-heap by upper bound) with the root node
    std::priority_queue<Node> pq;

    Node root;
    root.level = -1;
    root.weight = 0;
    root.value = 0;
    root.taken.assign(n, 0);
    root.bound = compute_bound(root, inst.capacity, sorted_boxes);

    pq.push(root);

    std::vector<int> best_taken_sorted(n, 0);

    // 3. Main Best-First Search loop
    while (!pq.empty())
    {
        Node u = pq.top();
        pq.pop();

        // Optimality pruning on dequeue:
        // optimal_value may have improved while this node was waiting in the heap
        if (u.bound <= static_cast<double>(res.optimal_value))
        {
            res.nodes_pruned++;
            continue;
        }

        res.nodes_visited++;

        int next_level = u.level + 1;
        if (next_level >= n)
        {
            continue;
        }

        // --- Child 1: INCLUDE the next box ---
        Node include_node;
        include_node.level = next_level;
        include_node.weight = u.weight + sorted_boxes[next_level].weight;
        include_node.value = u.value + sorted_boxes[next_level].value;
        include_node.taken = u.taken;
        include_node.taken[next_level] = 1;

        if (include_node.weight <= inst.capacity)
        {
            // Update incumbent best solution if a higher value is reached
            if (include_node.value > res.optimal_value)
            {
                res.optimal_value = include_node.value;
                best_taken_sorted = include_node.taken;
            }

            include_node.bound = compute_bound(include_node, inst.capacity, sorted_boxes);
            if (include_node.bound > static_cast<double>(res.optimal_value))
            {
                pq.push(include_node);
            }
            else
            {
                // Optimality pruning on enqueue
                res.nodes_pruned++;
            }
        }
        else
        {
            // Feasibility pruning: capacity exceeded
            res.nodes_pruned++;
        }

        // --- Child 2: EXCLUDE the next box ---
        Node exclude_node;
        exclude_node.level = next_level;
        exclude_node.weight = u.weight;
        exclude_node.value = u.value;
        exclude_node.taken = u.taken;
        // exclude_node.taken[next_level] is already 0

        exclude_node.bound = compute_bound(exclude_node, inst.capacity, sorted_boxes);
        if (exclude_node.bound > static_cast<double>(res.optimal_value))
        {
            pq.push(exclude_node);
        }
        else
        {
            // Optimality pruning on enqueue
            res.nodes_pruned++;
        }
    }

    // 4. Reconstruct the solution vector in original box order using each box's ID
    for (int i = 0; i < n; i++)
    {
        if (best_taken_sorted[i] == 1)
        {
            res.solution[sorted_boxes[i].id] = 1;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    res.time_ms = std::chrono::duration<double, std::milli>(end - start).count();

    return res;
}