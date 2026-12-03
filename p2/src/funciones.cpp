#include "funciones.h"


using namespace std;

//inicializa la población inicial (totalmente aleatoria)
vector<tSolution> inicializarPoblacion(Problem *problem, int tam_poblacion) {
    vector<tSolution> poblacion;

    for (int i = 0; i < tam_poblacion; i++) {
        poblacion.push_back(problem->createSolution());
    }

    return poblacion;
}

//operador de mutación por intercambio
void operadorMutacion(tSolution& solution, Problem *problem) {
    if (solution.empty()) return;
    
    int size = static_cast<int>(solution.size());
    
    //elegir dos posiciones distintas al azar
    int pos1 = Random::get<int>(0, size - 1);
    int pos2;
    do {
        pos2 = Random::get<int>(0, size - 1);
    } while (pos2 == pos1);
    
    // Intercambiar los valores
    swap(solution[pos1], solution[pos2]);
}

//operador de selección por torneo con k=3
vector<tSolution> operadorSeleccion(const vector<tSolution>& poblacion, 
    const vector<tFitness>& fitness, int num_padres) {
    
    vector<tSolution> poblacion_sel;;

    for (int i = 0; i < num_padres; i++) {
        //selecciona 3 individuos aleatoriamente (permitiendo repetición)
        int idx1 = Random::get<int>(0, static_cast<int>(poblacion.size()) - 1);
        int idx2 = Random::get<int>(0, static_cast<int>(poblacion.size()) - 1);
        int idx3 = Random::get<int>(0, static_cast<int>(poblacion.size()) - 1);

        //selecciona el mejor de los tres
        int best_idx = idx1;
        if (fitness[idx2] > fitness[best_idx]) {
            best_idx = idx2;
        }
        if (fitness[idx3] > fitness[best_idx]) {
            best_idx = idx3;
        }

        poblacion_sel.push_back(poblacion[best_idx]);
    }

    return poblacion_sel;
}


//operador de cruce basado en el orden
pair<tSolution, tSolution> operadorCruceOrden(const tSolution& padre1, const tSolution& padre2, Problem *problem) {
    //inicializar los hijos
    size_t size = padre1.size();
    tSolution hijo1(size);
    tSolution hijo2(size);

    //genera dos puntos de cruce aleatorios distintos
    int p1 = Random::get<int>(0, size - 2);
    int p2 = Random::get<int>(p1 + 1, size - 1);

    //copia el segmento de cruce
    for (int i = p1; i <= p2; i++) {
        hijo1[i] = padre2[i];
        hijo2[i] = padre1[i];
    }

    auto rellenarHijo = [](const tSolution& padre, const unordered_set<int>& segmento, tSolution& hijo, int p1, int p2) {
        size_t size = padre.size();
        int pos_padre = (p2 + 1) % size;

        for (int i = (p2 + 1) % size, count = 0; count < size; i = (i + 1) % size, ++count) {

            if (i >= p1 && i <= p2) continue; 

            while (segmento.find(padre[pos_padre]) != segmento.end())
                pos_padre = (pos_padre + 1) % size;
            
            hijo[i] = padre[pos_padre];
            pos_padre = (pos_padre + 1) % size;
        }
    };

    unordered_set<int> segmento1(padre2.begin() + p1, padre2.begin() + p2 + 1);
    unordered_set<int> segmento2(padre1.begin() + p1, padre1.begin() + p2 + 1);

    rellenarHijo(padre1, segmento1, hijo1, p1, p2);
    rellenarHijo(padre2, segmento2, hijo2, p1, p2);

    return make_pair(hijo1, hijo2);
}


//operador de cruce en dos puntos con reparación
pair<tSolution, tSolution> operadorCruceReparacion(const tSolution& padre1, const tSolution& padre2, Problem *problem) {
    //inicializar los hijos con los padres
    tSolution hijo1 = padre1;
    tSolution hijo2 = padre2;
    
    //generar dos puntos de cruce aleatorios
    int size = static_cast<int>(padre1.size());
    int p1 = Random::get<int>(0, size - 2);
    int p2 = Random::get<int>(p1 + 1, size - 1);
    
    //realizar el cruce en dos puntos
    for (int i = p1; i <= p2; i++) {
        hijo1[i] = padre2[i];
        hijo2[i] = padre1[i];
    }

    //reparación con heurística
    HeuristicProblem* heuristicProblem = dynamic_cast<HeuristicProblem*>(problem);

    auto reparar_hijo = [&](tSolution& hijo, const tSolution& otro_padre) {

        unordered_set<int> usados(hijo.begin(), hijo.end());
        unordered_map<int, int> ocurrencias;

        for (int val : hijo) ocurrencias[val]++;

        for (int i = 0; i < hijo.size(); ++i) {
            if (ocurrencias[hijo[i]] > 1) {
                //recopilamos los candidatos disponibles
                vector<int> candidatos;

                for (int val_otro : otro_padre) {

                    if (usados.find(val_otro) == usados.end()) {
                        candidatos.push_back(val_otro);
                    }
                }

                if (!candidatos.empty()) {

                    //calculamos heuristica para cada candidato
                    vector<tHeuristic> heur = heuristicProblem->heuristic(hijo, candidatos);
                    //buscar el de mayor heuristica
                    int idx_mejor = 0;

                    for (int j = 1; j < heur.size(); ++j) {
                        if (heur[j] > heur[idx_mejor]) idx_mejor = j;
                    }

                    int elegido = candidatos[idx_mejor];
                    ocurrencias[hijo[i]]--;
                    hijo[i] = elegido;
                    
                    usados.insert(elegido);
                    ocurrencias[elegido] = 1;
                }
            }
        }
    };

    reparar_hijo(hijo1, padre2);
    reparar_hijo(hijo2, padre1);
  
    return make_pair(hijo1, hijo2);
}