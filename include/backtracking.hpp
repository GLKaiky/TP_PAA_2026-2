#pragma once

/**
 * @file    backtracking.hpp
 * @brief   Public interface for the Backtracking 0/1 Knapsack solver.
 * @version 0.1
 * @date    2026-12-05
 */

#include "knapsack.hpp"

/**
 * @brief Solves a 0/1 Knapsack instance using depth-first Backtracking.
 * @param inst Problem instance containing the capacity and list of boxes.
 * @return A Result struct with the optimal value, binary decision vector,
 *         node counters, and elapsed execution time in milliseconds.
 */
Result solve_backtracking(const Instance &inst);