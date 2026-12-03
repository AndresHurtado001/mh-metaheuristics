#include "../inc/snimpproblem.h"

#include <algorithm>
#include <random>
#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <unordered_set>


using namespace std;

extern long int current_seed;

SnimpProblem::SnimpProblem(const std::string& filename, size_t size)
    : HeuristicProblem(), filename(filename), size(size), num_nodes(0), num_edges(0), adj_list() {
    load_graph();
}

void SnimpProblem::load_graph() {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error al abrir el archivo: " << filename << endl;
        return;
    }

    string line;
    
    getline(file, line);
    getline(file, line);

    //línea con el número de nodos y conexiones
    getline(file, line);
    stringstream ss(line);
    string token;
    ss >> token; // "#"
    ss >> token; // "Nodes:"
    ss >> num_nodes;
    ss >> token; // "Edges:"
    ss >> num_edges;


    adj_list.resize(num_nodes);

    //línea con los nombres de las columnas
    getline(file, line);


    int from_node, to_node;
    while (file >> from_node >> to_node) {
        if (from_node >= 0 && from_node < num_nodes && to_node >= 0 && to_node < num_nodes) {
            adj_list[from_node].push_back(to_node);
        } else {
            cerr << "Advertencia: Nodos fuera de rango en la conexión: " << from_node << " -> " << to_node << endl;
        }
    }

    file.close();
    cout << "Grafo cargado. Nodos: " << num_nodes << ", Aristas: " << num_edges << endl;
}



tFitness SnimpProblem::fitness(const tSolution &solution) {
    const double p = 0.01;
    const int env = 10;
    double totalInfluence = 0.0;

    // Inicialización local del generador de números aleatorios con semilla fija 35
    std::mt19937 rng(35);
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    for(int i=0; i < env; i++) {

        vector<bool> influenced_nodes(num_nodes, false);
        queue<int> active_queue;

        int influenced = 0;

        for(int j=0; j < solution.size(); j++) {
            
            int node_index = solution[j];
            
            if(!influenced_nodes[node_index]) {
                influenced_nodes[node_index] = true;
                active_queue.push(node_index);
                influenced++;
                
            }
        }

        while(!active_queue.empty()) {
            int node = active_queue.front();
            active_queue.pop();

            for(int neighbor : adj_list[node]) {
                // Usar el generador local en vez de Random::get<double>(0,1)
                if(!influenced_nodes[neighbor] && dist(rng) <= p) {
                    influenced_nodes[neighbor] = true;
                    active_queue.push(neighbor);
                    influenced++;
                }
            }
        }

        totalInfluence += influenced;
       
    }
    return totalInfluence / env;  
}

const std::vector<int>& SnimpProblem::get_neighbors(int u) const {
    return adj_list[u];
}

tSolution SnimpProblem::createSolution() {
    tSolution solution(size);
    for (int i = 0; i < solution.size(); i++) {
      solution[i] = Random::get<int>(0,num_nodes-1);
    }
    return solution;
}


vector<tHeuristic> SnimpProblem::heuristic(tSolution &sol, const vector<tOption> &options) {
    vector<tHeuristic> values;

    for (auto option : options) {
        int u = option;  
        tHeuristic heuristic_value = adj_list[u].size();

        for (int v : adj_list[u]) {
            heuristic_value += adj_list[v].size();  // Agregar la conectividad de sus vecinos
        }

        values.push_back(heuristic_value);
    }

    return values;
}


/*

// Heurística GRASP para SNIMP: dispersión (suma de distancias a los seleccionados actuales),
// actualizando la heurística restando vecinos del último nodo insertado en Sel.
vector<tHeuristic> SnimpProblem::heuristic_grasp(const tSolution &sol, const vector<tOption> &options) {
    // Si Sel está vacío (primer paso), dispersión 0 para todos
    if (sol.empty()) {
        return vector<tHeuristic>(options.size(), 0);
    }
    vector<tHeuristic> values(options.size(), 0);
    // Para cada candidato, suma la distancia a los seleccionados actuales (Sel)
    for (size_t i = 0; i < options.size(); ++i) {
        int option = options[i];
        tHeuristic suma = 0;
        for (int sel : sol) {
            // Distancia 1 si son vecinos, 0 si no
            if (find(adj_list[option].begin(), adj_list[option].end(), sel) != adj_list[option].end() ||
                find(adj_list[sel].begin(), adj_list[sel].end(), option) != adj_list[sel].end()) {
                suma += 1;
            }
        }
        values[i] = suma;
    }
    // Actualización: para cada candidato, restar los vecinos del último nodo insertado
    int ultimo = sol.back();
    unordered_set<int> vecinos_ultimo(adj_list[ultimo].begin(), adj_list[ultimo].end());
    for (size_t i = 0; i < options.size(); ++i) {
        if (vecinos_ultimo.count(options[i])) {
            values[i] = max<tHeuristic>(0, values[i] - 1);
        }
    }
    return values;
}

*/