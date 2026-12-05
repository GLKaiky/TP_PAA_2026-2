#include "backtracking.hpp"
#include "branch_and_bound.hpp"
#include "knapsack.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// Gera uma instancia de teste reproduzivel
Instance generate_instance(int n, const std::string& type, unsigned int seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> weight_dist(1, 50);
    std::uniform_int_distribution<int> value_dist(10, 100);

    Instance inst;
    inst.boxes.resize(n);

    int total_weight = 0;
    for (int i = 0; i < n; i++) {
        int w = weight_dist(rng);
        int v = (type == "correlacionada") ? (w + 10) : value_dist(rng);

        inst.boxes[i] = Box{i, w, v};
        total_weight += w;
    }

    // Capacidade W = 50% do peso total (cenario mais desafiador)
    inst.capacity = total_weight / 2;
    return inst;
}

int main() {
    // Tamanhos de N para o benchmark (ajuste se o Backtracking demorar demais)
    std::vector<int> sizes = {10, 15, 18, 20, 22, 24, 26, 28, 30};
    std::vector<std::string> types = {"aleatoria", "correlacionada"};
    int runs_per_size = 5; // Repeticoes para tirar media nos graficos

    std::ofstream csv("data/results.csv");
    if (!csv.is_open()) {
        std::cerr << "Erro: crie a pasta 'data/' antes de executar.\n";
        return 1;
    }

    csv << "type,N,W,run,bt_value,bt_time_ms,bt_visited,bt_pruned,"
        << "bb_value,bb_time_ms,bb_visited,bb_pruned\n";

    std::cout << std::fixed << std::setprecision(3);

    for (const auto& type : types) {
        std::cout << "\n=== Cenario: " << type << " ===\n";

        for (int n : sizes) {
            for (int r = 1; r <= runs_per_size; r++) {
                unsigned int seed = 42 + n * 100 + r;
                Instance inst = generate_instance(n, type, seed);

                Result bt = solve_backtracking(inst);
                Result bb = solve_branch_and_bound(inst);

                // Checagem automatica de corretude
                if (bt.optimal_value != bb.optimal_value) {
                    std::cerr << "ERRO DE CORRETUDE! N=" << n
                              << " BT=" << bt.optimal_value
                              << " BB=" << bb.optimal_value << "\n";
                    return 1;
                }

                csv << type << "," << n << "," << inst.capacity << "," << r << ","
                    << bt.optimal_value << "," << bt.time_ms << ","
                    << bt.nodes_visited << "," << bt.nodes_pruned << ","
                    << bb.optimal_value << "," << bb.time_ms << ","
                    << bb.nodes_visited << "," << bb.nodes_pruned << "\n";

                if (r == 1) {
                    std::cout << "N=" << std::setw(2) << n
                              << " | Otimo=" << std::setw(4) << bt.optimal_value
                              << " | BT: " << std::setw(8) << bt.time_ms << " ms (" << bt.nodes_visited << " nos)"
                              << " | BB: " << std::setw(8) << bb.time_ms << " ms (" << bb.nodes_visited << " nos)\n";
                }
            }
        }
    }

    csv.close();
    std::cout << "\nBenchmark finalizado! Resultados salvos em data/results.csv\n";
    return 0;
}