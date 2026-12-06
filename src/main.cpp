/**
 * @file    main.cpp
 * @author  Kaiky França dos Reis Silva and Samuel Horta de Faria
 * @brief   Command-line entry point for running and validating both 0/1 Knapsack solvers.
 * @details Reads a single problem instance from a file path (argv[1]) or standard input,
 *          solves it with both Backtracking and Branch-and-Bound, prints performance metrics,
 *          and verifies solution feasibility and cross-solver consistency.
 * @version 0.1
 * @date    2026-12-05
 */

#include "backtracking.hpp"
#include "branch_and_bound.hpp"
#include "knapsack.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <istream>
#include <string>

/**
 * @brief Validates the feasibility and consistency of a solver's binary solution vector.
 *
 * Recomputes total weight and total value from @p res.solution to verify:
 * 1. The solution vector has exact length N (one entry per box);
 * 2. Every entry is strictly binary (0 or 1);
 * 3. The sum of selected weights does not exceed @p inst.capacity;
 * 4. The sum of selected values matches @p res.optimal_value exactly
 *    (also validating original-ID remapping in Branch-and-Bound).
 *
 * @param inst Problem instance that was solved.
 * @param res  Result returned by a solver.
 * @return True if the solution is valid and consistent, false otherwise.
 */
bool verify(const Instance &inst, const Result &res)
{
    if (res.solution.size() != inst.boxes.size())
    {
        return false;
    }

    int total_weight = 0;
    long long total_value = 0;

    for (size_t i = 0; i < inst.boxes.size(); i++)
    {
        if (res.solution[i] != 0 && res.solution[i] != 1)
        {
            return false;
        }
        if (res.solution[i] == 1)
        {
            total_weight += inst.boxes[i].weight;
            total_value += inst.boxes[i].value;
        }
    }

    return total_weight <= inst.capacity && total_value == res.optimal_value;
}

/**
 * @brief Parses a 0/1 Knapsack instance from an input stream.
 *
 * Expected format:
 * @code
 * N W
 * w1 v1
 * ...
 * wN vN
 * @endcode
 *
 * @param in   Input stream (file stream or std::cin).
 * @param inst Output Instance structure populated on success.
 * @return True if parsing succeeds and all constraints (N > 0, W >= 0, w > 0, v > 0) hold;
 *         false otherwise.
 */
bool read_instance(std::istream &in, Instance &inst)
{
    int n = 0;
    if (!(in >> n >> inst.capacity) || n <= 0 || inst.capacity < 0)
    {
        return false;
    }

    inst.boxes.resize(n);
    for (int i = 0; i < n; i++)
    {
        int w = 0, v = 0;
        if (!(in >> w >> v) || w <= 0 || v <= 0)
        {
            return false;
        }
        inst.boxes[i] = Box{i, w, v};
    }
    return true;
}

/**
 * @brief Prints formatted execution metrics and verification status for a solver run.
 * @param name Display name of the algorithm (e.g., "Backtracking", "Branch-and-Bound").
 * @param inst Problem instance evaluated.
 * @param res  Result object produced by the solver.
 */
void print_result(const std::string &name, const Instance &inst, const Result &res)
{
    int used_weight = 0;
    for (size_t i = 0; i < inst.boxes.size(); i++)
    {
        if (res.solution[i] == 1)
        {
            used_weight += inst.boxes[i].weight;
        }
    }

    std::cout << "\n--- " << name << " ---\n";
    std::cout << "Valor otimo:   " << res.optimal_value << "\n";
    std::cout << "Peso usado:    " << used_weight << " / " << inst.capacity << "\n";
    std::cout << "Nos visitados: " << res.nodes_visited << "\n";
    std::cout << "Nos podados:   " << res.nodes_pruned << "\n";
    std::cout << "Tempo (ms):    " << std::fixed << std::setprecision(4) << res.time_ms << "\n";
    std::cout << "Vetor x:       [";
    for (size_t i = 0; i < res.solution.size(); i++)
    {
        std::cout << res.solution[i] << (i + 1 < res.solution.size() ? ", " : "");
    }
    std::cout << "]\n";
    std::cout << "Verificacao:   " << (verify(inst, res) ? "OK" : "FALHOU") << "\n";
}

/**
 * @brief Program entry point: loads an instance, runs BT and BB, and checks agreement.
 * @param argc Argument count (optional file path in argv[1]).
 * @param argv Argument vector.
 * @return 0 on success, 1 on file/parsing error or solver divergence.
 */
int main(int argc, char *argv[])
{
    Instance inst;
    bool loaded = false;

    if (argc > 1)
    {
        std::ifstream file(argv[1]);
        if (!file.is_open())
        {
            std::cerr << "Erro ao abrir arquivo: " << argv[1] << "\n";
            return 1;
        }
        loaded = read_instance(file, inst);
    }
    else
    {
        loaded = read_instance(std::cin, inst);
    }

    if (!loaded)
    {
        std::cerr << "Erro ao ler instancia. Formato esperado:\n"
                  << "N W\nw1 v1\n...\nwN vN\n";
        return 1;
    }

    Result bt = solve_backtracking(inst);
    Result bb = solve_branch_and_bound(inst);

    print_result("Backtracking", inst, bt);
    print_result("Branch-and-Bound", inst, bb);

    // Ensure both exact solvers produce identical optimal values
    if (bt.optimal_value != bb.optimal_value)
    {
        std::cerr << "\n[ERRO] Divergencia entre BT e BB!\n";
        return 1;
    }

    return 0;
}