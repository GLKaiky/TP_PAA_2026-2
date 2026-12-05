#include "backtracking.hpp"
#include <chrono>

/**
 * @file      backtracking.cpp
 * @author    Kaiky França dos Reis Silva
 * @brief     Fazer a solução do Knapsack problem utilizando a estratégia de backtracking
 *            em uma árvore de possibilidades
 * @version   0.1
 * @date      2026-12-05
 * @copyright Copyright (c) 2026 Kaiky França dos Reis Silva
 */



/*O intuito do namespace é puramente deixar a função de DFS para o backtracking
oculta apenas para o arquivo backtracking.cpp, tornando assim mais enxuto o processo de codigo
*/


namespace {

void dfs(
    std::size_t i,
    int current_weight,
    long long current_value,
    const Instance& inst,
    std::vector<int>& current_solution,
    Result& result
) {
    result.nodes_visited++;

    // Caso base: todas as caixas já foram decididas
    if (i == inst.boxes.size()) {
        if (current_value > result.optimal_value) {
            result.optimal_value = current_value;
            result.solution = current_solution;
        }
        return;
    }

    // Ramo 1: Tentar incluir a caixa i (Poda de Viabilidade)
    if (current_weight + inst.boxes[i].weight <= inst.capacity) {
        current_solution[i] = 1;
        dfs(
            i + 1,
            current_weight + inst.boxes[i].weight,
            current_value + inst.boxes[i].value,
            inst,
            current_solution,
            result
        );
        current_solution[i] = 0; // Backtrack: desfaz a escolha ao voltar
    } else {
        // Estorou a capacidade W -> poda o ramo inteiro
        result.nodes_pruned++;
    }

    // Ramo 2: Não incluir a caixa i (sempre viável)
    dfs(i + 1, current_weight, current_value, inst, current_solution, result);
}

} // namespace

Result solve_backtracking(const Instance& inst) {
    Result result;
    result.solution.assign(inst.boxes.size(), 0);

    std::vector<int> current_solution(inst.boxes.size(), 0);

    auto start = std::chrono::high_resolution_clock::now();
    dfs(0, 0, 0, inst, current_solution, result);
    auto end = std::chrono::high_resolution_clock::now();

    result.time_ms = std::chrono::duration<double, std::milli>(end - start).count();
    return result;
}