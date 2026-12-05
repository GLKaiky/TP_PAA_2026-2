/**
 * @file      branch_and_bound.cpp
 * @author    Kaiky França dos Reis Silva
 * @brief     
 * @version   0.1
 * @date      2026-12-05
 * @copyright Copyright (c) 2026 Kaiky França dos Reis Silva
 */


#include "branch_and_bound.hpp"

#include <algorithm>
#include <chrono>
#include <queue>
#include <vector>

namespace {
    double compute_bound(
    const Node& node,
    int capacity,
    const std::vector<Box>& sorted_boxes
 ) {
    // Se já estourou o peso, é inviável
    if (node.weight > capacity) {
        return 0.0;
    }

    double profit_bound = static_cast<double>(node.value);
    int total_weight = node.weight;
    int n = static_cast<int>(sorted_boxes.size());
    int j = node.level + 1;

    // Adiciona caixas inteiras enquanto couberem
    while (j < n && total_weight + sorted_boxes[j].weight <= capacity) {
        total_weight += sorted_boxes[j].weight;
        profit_bound += sorted_boxes[j].value;
        j++;
    }

    // Se ainda sobrou caixa e espaço, pega a fração da próxima caixa
    if (j < n) {
        int remaining = capacity - total_weight;
        profit_bound += remaining * (static_cast<double>(sorted_boxes[j].value) / sorted_boxes[j].weight);
    }

    return profit_bound;
}

}

Result solve_branch_and_bound(const Instance& inst) {
    Result res;
    int n = static_cast<int>(inst.boxes.size());
    res.solution.assign(n, 0);

    auto start = std::chrono::high_resolution_clock::now();

    // 1. Copia e ordena as caixas por razão valor/peso decrescente
    std::vector<Box> sorted_boxes = inst.boxes;
    std::sort(sorted_boxes.begin(), sorted_boxes.end(), [](const Box& a, const Box& b) {
        return (static_cast<double>(a.value) / a.weight) >
               (static_cast<double>(b.value) / b.weight);
    });

    // 2. Inicializa a fila de prioridade com o nó raiz
    std::priority_queue<Node> pq;

    Node root;
    root.level = -1;
    root.weight = 0;
    root.value = 0;
    root.taken.assign(n, 0);
    root.bound = compute_bound(root, inst.capacity, sorted_boxes);

    pq.push(root);

    std::vector<int> best_taken_sorted(n, 0);

    // 3. Loop principal (Best-First Search)
    while (!pq.empty()) {
        Node u = pq.top();
        pq.pop();

        // Poda por otimalidade ao tirar da fila:
        // optimal_value pode ter melhorado enquanto esse nó esperava na heap
        if (u.bound <= static_cast<double>(res.optimal_value)) {
            res.nodes_pruned++;
            continue;
        }

        res.nodes_visited++;

        int next_level = u.level + 1;
        if (next_level >= n) {
            continue;
        }

        
        Node include_node;
        include_node.level = next_level;
        include_node.weight = u.weight + sorted_boxes[next_level].weight;
        include_node.value = u.value + sorted_boxes[next_level].value;
        include_node.taken = u.taken;
        include_node.taken[next_level] = 1;

        if (include_node.weight <= inst.capacity) {
            if (include_node.value > res.optimal_value) {
                res.optimal_value = include_node.value;
                best_taken_sorted = include_node.taken;
            }

            include_node.bound = compute_bound(include_node, inst.capacity, sorted_boxes);
            if (include_node.bound > static_cast<double>(res.optimal_value)) {
                pq.push(include_node);
            } else {
                res.nodes_pruned++;
            }
        } else {
            // Poda de viabilidade
            res.nodes_pruned++;
        }

        // --- Filho 2: NÃO INCLUIR a próxima caixa ---
        Node exclude_node;
        exclude_node.level = next_level;
        exclude_node.weight = u.weight;
        exclude_node.value = u.value;
        exclude_node.taken = u.taken;
        // exclude_node.taken[next_level] já é 0

        exclude_node.bound = compute_bound(exclude_node, inst.capacity, sorted_boxes);
        if (exclude_node.bound > static_cast<double>(res.optimal_value)) {
            pq.push(exclude_node);
        } else {
            res.nodes_pruned++;
        }
    }

    // 4. Remonta o vetor solução na ordem original usando o id de cada caixa
    for (int i = 0; i < n; i++) {
        if (best_taken_sorted[i] == 1) {
            res.solution[sorted_boxes[i].id] = 1;
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    res.time_ms = std::chrono::duration<double, std::milli>(end - start).count();

    return res;
}