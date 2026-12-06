#pragma once

/**
 * @file    branch_and_bound.hpp
 * @brief   Public interface for the Branch-and-Bound 0/1 Knapsack solver.
 * @version 0.1
 * @date    2026-12-05
 */

#include "knapsack.hpp"

/**
 * @brief Solves a 0/1 Knapsack instance using Best-First Branch-and-Bound.
 * @param inst Problem instance containing the capacity and list of boxes.
 * @return A Result struct with the optimal value, binary decision vector
 *         mapped back to original box IDs, node counters, and elapsed time in ms.
 */
Result solve_branch_and_bound(const Instance &inst);