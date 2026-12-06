#include "backtracking.hpp"
#include <chrono>

/**
 * @file      backtracking.cpp
 * @author    Kaiky França dos Reis Silva and Samuel Horta de Faria
 * @brief     Implementation of the 0/1 Knapsack solver using depth-first Backtracking.
 * @details   Explores the binary decision tree recursively and applies feasibility
 *            pruning whenever including a box would exceed the knapsack capacity.
 * @version   0.1
 * @date      2026-12-05
 * @copyright Copyright (c) 2026 Kaiky França dos Reis Silva
 */

/**
 * Anonymous namespace used strictly to keep the internal DFS helper private
 * to this translation unit (internal linkage).
 */
namespace
{

    /**
     * @brief Recursively explores the binary decision tree for the 0/1 Knapsack problem.
     *
     * Evaluates two branches at each level @p i: including box @p i (if feasible)
     * and excluding box @p i. Updates the best solution stored in @p result upon
     * reaching a leaf node with a higher cumulative value.
     *
     * @param i                Index of the current box being decided.
     * @param current_weight   Cumulative weight of the boxes selected so far.
     * @param current_value    Cumulative value of the boxes selected so far.
     * @param inst             Constant reference to the problem instance.
     * @param current_solution Working binary decision vector modified in place during DFS.
     * @param result           Output structure tracking the optimal solution and node metrics.
     */
    void dfs(
        std::size_t i,
        int current_weight,
        long long current_value,
        const Instance &inst,
        std::vector<int> &current_solution,
        Result &result)
    {
        result.nodes_visited++;

        // Base case: all boxes have been decided
        if (i == inst.boxes.size())
        {
            if (current_value > result.optimal_value)
            {
                result.optimal_value = current_value;
                result.solution = current_solution;
            }
            return;
        }

        // Branch 1: Attempt to include box i (feasibility pruning)
        if (current_weight + inst.boxes[i].weight <= inst.capacity)
        {
            current_solution[i] = 1;
            dfs(
                i + 1,
                current_weight + inst.boxes[i].weight,
                current_value + inst.boxes[i].value,
                inst,
                current_solution,
                result);
            current_solution[i] = 0; // Backtrack: undo the choice before exploring the next branch
        }
        else
        {
            // Capacity W exceeded -> prune the entire inclusion subtree
            result.nodes_pruned++;
        }

        // Branch 2: Exclude box i (always feasible)
        dfs(i + 1, current_weight, current_value, inst, current_solution, result);
    }

} // namespace

/**
 * @brief Solves the 0/1 Knapsack problem using exhaustive Backtracking with feasibility pruning.
 * @param inst Problem instance containing the capacity and boxes.
 * @return Result structure containing the optimal solution, node statistics, and runtime in ms.
 */
Result solve_backtracking(const Instance &inst)
{
    Result result;
    result.solution.assign(inst.boxes.size(), 0);

    std::vector<int> current_solution(inst.boxes.size(), 0);

    auto start = std::chrono::high_resolution_clock::now();
    dfs(0, 0, 0, inst, current_solution, result);
    auto end = std::chrono::high_resolution_clock::now();

    result.time_ms = std::chrono::duration<double, std::milli>(end - start).count();
    return result;
}