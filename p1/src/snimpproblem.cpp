#include "../inc/snimpproblem.h"

#include <algorithm>
#include <random.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>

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

    unsigned long seed = current_seed;
    //cout << "Semilla: " << seed << endl;
    Random::seed(35);

    for(int i=0; i < env; i++) {

        vector<bool> influenced_nodes(num_nodes, false);
        queue<int> active_queue;

        //unsigned long initialSeeed = 42 + i;
        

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
                if(!influenced_nodes[neighbor] && Random::get<double>(0,1) <= p) {
                    influenced_nodes[neighbor] = true;
                    active_queue.push(neighbor);
                    influenced++;
                }
            }
        }

        totalInfluence += influenced;
       
    }
    Random::seed(seed);
    return totalInfluence / env;  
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
