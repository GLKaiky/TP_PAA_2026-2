#include "backtracking.hpp"
#include "branch_and_bound.hpp"
#include "knapsack.hpp"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

bool verify_solution(const Instance& inst, const Result& res) {
    if (res.solution.size() != inst.boxes.size()) return false;

    int total_weight = 0;
    long long total_value = 0;

    for (size_t i = 0; i < inst.boxes.size(); i++) {
        if (res.solution[i] == 1) {
            total_weight += inst.boxes[i].weight;
            total_value += inst.boxes[i].value;
        }
    }

    return total_weight <= inst.capacity && total_value == res.optimal_value;
}

// Gera instancia reproduzivel (aleatoria ou correlacionada) com razao de capacidade configuravel
Instance generate_instance(int n, const std::string& type, double cap_ratio, unsigned int seed) {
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

    inst.capacity = (int)(total_weight * cap_ratio);
    if (inst.capacity < 1) inst.capacity = 1;
    return inst;
}

// Teste 1: Comparacao direta BT vs BB (N = 10..30, W = 50%)
void run_bt_vs_bb() {
    std::vector<int> sizes = {10, 15, 18, 20, 22, 24, 26, 28, 30};
    std::vector<std::string> types = {"aleatoria", "correlacionada"};
    int runs = 5;

    std::ofstream csv("data/results.csv");
    csv << "type,N,W,run,bt_value,bt_time_ms,bt_visited,bt_pruned,"
        << "bb_value,bb_time_ms,bb_visited,bb_pruned\n";

    std::cout << "\n=== [1/3] Benchmark BT vs BB (W = 50%) ===\n";

    for (const auto& type : types) {
        std::cout << "\nCenario: " << type << "\n";
        for (int n : sizes) {
            for (int r = 1; r <= runs; r++) {
                unsigned int seed = 42 + n * 100 + r;
                Instance inst = generate_instance(n, type, 0.5, seed);

                Result bt = solve_backtracking(inst);
                Result bb = solve_branch_and_bound(inst);

                if (!verify_solution(inst, bt) || !verify_solution(inst, bb) ||
                    bt.optimal_value != bb.optimal_value) {
                    std::cerr << "ERRO DE CORRETUDE em BT vs BB! N=" << n << "\n";
                    std::exit(1);
                }

                csv << type << "," << n << "," << inst.capacity << "," << r << ","
                    << bt.optimal_value << "," << bt.time_ms << ","
                    << bt.nodes_visited << "," << bt.nodes_pruned << ","
                    << bb.optimal_value << "," << bb.time_ms << ","
                    << bb.nodes_visited << "," << bb.nodes_pruned << "\n";

                if (r == 1) {
                    std::cout << "N=" << std::setw(2) << n
                              << " | Otimo=" << std::setw(4) << bt.optimal_value
                              << " | BT: " << std::setw(8) << bt.time_ms << " ms"
                              << " | BB: " << std::setw(7) << bb.time_ms << " ms\n";
                }
            }
        }
    }
}

// Teste 2: Impacto da capacidade W (10%, 30%, 50%, 70% do peso total) em N = 24
void run_capacity_variation() {
    int n = 24;
    std::vector<double> ratios = {0.10, 0.30, 0.50, 0.70};
    std::vector<std::string> types = {"aleatoria", "correlacionada"};
    int runs = 5;

    std::ofstream csv("data/capacity_results.csv");
    csv << "type,N,cap_ratio,W,run,bt_time_ms,bt_visited,bb_time_ms,bb_visited\n";

    std::cout << "\n=== [2/3] Variacao de Capacidade W (N = " << n << ") ===\n";

    for (const auto& type : types) {
        std::cout << "\nCenario: " << type << "\n";
        for (double ratio : ratios) {
            for (int r = 1; r <= runs; r++) {
                unsigned int seed = 1000 + (int)(ratio * 100) * 10 + r;
                Instance inst = generate_instance(n, type, ratio, seed);

                Result bt = solve_backtracking(inst);
                Result bb = solve_branch_and_bound(inst);

                if (!verify_solution(inst, bt) || !verify_solution(inst, bb) ||
                    bt.optimal_value != bb.optimal_value) {
                    std::cerr << "ERRO DE CORRETUDE na variacao de W!\n";
                    std::exit(1);
                }

                csv << type << "," << n << "," << ratio << "," << inst.capacity << "," << r << ","
                    << bt.time_ms << "," << bt.nodes_visited << ","
                    << bb.time_ms << "," << bb.nodes_visited << "\n";

                if (r == 1) {
                    std::cout << "W=" << std::setw(2) << (int)(ratio * 100) << "%"
                              << " | BT: " << std::setw(7) << bt.time_ms << " ms (" << bt.nodes_visited << " nos)"
                              << " | BB: " << std::setw(7) << bb.time_ms << " ms (" << bb.nodes_visited << " nos)\n";
                }
            }
        }
    }
}

// Teste 3: Escala apenas do Branch-and-Bound para N grandes (onde BT e inviavel)
void run_bb_scale() {
    std::vector<int> sizes = {40, 50, 75, 100};
    int runs = 5;

    std::ofstream csv("data/bb_scale.csv");
    csv << "type,N,W,run,bb_value,bb_time_ms,bb_visited,bb_pruned\n";

    std::cout << "\n=== [3/3] Escala Branch-and-Bound (Aleatoria, N = 40..100) ===\n";

    for (int n : sizes) {
        for (int r = 1; r <= runs; r++) {
            unsigned int seed = 5000 + n * 100 + r;
            Instance inst = generate_instance(n, "aleatoria", 0.5, seed);

            Result bb = solve_branch_and_bound(inst);

            if (!verify_solution(inst, bb)) {
                std::cerr << "ERRO DE CORRETUDE na escala do BB! N=" << n << "\n";
                std::exit(1);
            }

            csv << "aleatoria," << n << "," << inst.capacity << "," << r << ","
                << bb.optimal_value << "," << bb.time_ms << ","
                << bb.nodes_visited << "," << bb.nodes_pruned << "\n";

            if (r == 1) {
                std::cout << "N=" << std::setw(3) << n
                          << " | Otimo=" << std::setw(4) << bb.optimal_value
                          << " | BB: " << std::setw(7) << bb.time_ms << " ms"
                          << " (" << bb.nodes_visited << " nos)\n";
            }
        }
    }
}

} // namespace

int main() {
    std::filesystem::create_directories("data");
    std::cout << std::fixed << std::setprecision(3);

    run_bt_vs_bb();
    run_capacity_variation();
    run_bb_scale();

    std::cout << "\nTodos os benchmarks finalizados! CSVs salvos em data/\n";
    return 0;
}