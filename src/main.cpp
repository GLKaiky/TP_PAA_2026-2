#include "backtracking.hpp"
#include "branch_and_bound.hpp"
#include "knapsack.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <istream>
#include <string>

/*
 * Função verify:
 * Valida se o vetor binário de solução (x) retornado pelo algoritmo é realmente
 * válido e consistente com o valor ótimo reportado.
 *
 * Ela percorre o vetor solution recalculando o peso total e o valor total das
 * caixas marcadas com 1, garantindo três coisas:
 *  1. O vetor tem exatamente N posições (uma para cada caixa);
 *  2. A soma dos pesos não ultrapassa a capacidade máxima W do caminhão;
 *  3. A soma dos valores das caixas escolhidas bate exatamente com optimal_value
 *     (o que também valida a remontagem pelos IDs originais no Branch-and-Bound).
 */
bool verify(const Instance& inst, const Result& res) {
    if (res.solution.size() != inst.boxes.size()) {
        return false;
    }

    int total_weight = 0;
    long long total_value = 0;

    for (size_t i = 0; i < inst.boxes.size(); i++) {
        if (res.solution[i] != 0 && res.solution[i] != 1) {
            return false;
        }
        if (res.solution[i] == 1) {
            total_weight += inst.boxes[i].weight;
            total_value += inst.boxes[i].value;
        }
    }

    return total_weight <= inst.capacity && total_value == res.optimal_value;
}

bool read_instance(std::istream& in, Instance& inst) {
    int n = 0;
    if (!(in >> n >> inst.capacity) || n <= 0 || inst.capacity < 0) {
        return false;
    }

    inst.boxes.resize(n);
    for (int i = 0; i < n; i++) {
        int w = 0, v = 0;
        if (!(in >> w >> v) || w <= 0 || v <= 0) {
            return false;
        }
        inst.boxes[i] = Box{i, w, v};
    }
    return true;
}

void print_result(const std::string& name, const Instance& inst, const Result& res) {
    int used_weight = 0;
    for (size_t i = 0; i < inst.boxes.size(); i++) {
        if (res.solution[i] == 1) {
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
    for (size_t i = 0; i < res.solution.size(); i++) {
        std::cout << res.solution[i] << (i + 1 < res.solution.size() ? ", " : "");
    }
    std::cout << "]\n";
    std::cout << "Verificacao:   " << (verify(inst, res) ? "OK" : "FALHOU") << "\n";
}

int main(int argc, char* argv[]) {
    Instance inst;
    bool loaded = false;

    if (argc > 1) {
        std::ifstream file(argv[1]);
        if (!file.is_open()) {
            std::cerr << "Erro ao abrir arquivo: " << argv[1] << "\n";
            return 1;
        }
        loaded = read_instance(file, inst);
    } else {
        loaded = read_instance(std::cin, inst);
    }

    if (!loaded) {
        std::cerr << "Erro ao ler instancia. Formato esperado:\n"
                  << "N W\nw1 v1\n...\nwN vN\n";
        return 1;
    }

    Result bt = solve_backtracking(inst);
    Result bb = solve_branch_and_bound(inst);

    print_result("Backtracking", inst, bt);
    print_result("Branch-and-Bound", inst, bb);

    if (bt.optimal_value != bb.optimal_value) {
        std::cerr << "\n[ERRO] Divergencia entre BT e BB!\n";
        return 1;
    }

    return 0;
}