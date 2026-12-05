#pragma once
#include <vector>

/**
 * @file      knapsack.hpp
 * @author    Kaiky França dos Reis Silva
 * @brief     
 * @version   0.1
 * @date      2026-12-05
 * @copyright Copyright (c) 2026 Kaiky França dos Reis Silva
 */

/*
    Das estruturas definidas em Knapsack.hpp

    Box - Será utilizado para representar a própria caixa definida no exercício

    Instance - É a instancia total (caminhão/galpão) onde ele tem uma capacidade máxima
    e um vetor de caixas (as caixas que irão, ou não, dentro dele)

    Result - Se trata do conjunto de resultados pedidos no exercicio que serão
    anotados durante a execução do algoritmo, no caso valor ótimo, conjunto de solução 
    um vetor de decisão binária (1 para caixa embarcada, 0 para ficou no galpão), 
    nós visitados, quais galhos eu cortei, e o tempo de execução (ms)
*/

struct Box {
    int id; // Identificador unico de caixas para não perder a ordem durante o Branch n' Bound
    int weight;
    int value;
};

struct Instance {
    int capacity;
    std::vector<Box> boxes;
};

struct Result {
    long long optimal_value = 0;
    std::vector<int> solution;
    long long nodes_visited = 0;
    long long nodes_pruned = 0;
    double time_ms = 0.0;
};

struct Node {
    int level;                // Índice da última caixa decidida (-1 na raiz)
    int weight;               // Peso acumulado até agora
    long long value;          // Valor acumulado até agora
    double bound;             // Limitante superior (relaxação fracionária)
    std::vector<int> taken;   // Decisões (0/1) na ordem do vetor ordenado

    // Max-heap: priority_queue coloca no topo o nó com MAIOR bound
    bool operator<(const Node& other) const {
        return bound < other.bound;
    }
};