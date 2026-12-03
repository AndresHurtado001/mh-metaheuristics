#include "funciones.h"
#include "snimpproblem.h"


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


// Construcción de solución greedy-randomizada (GRASP)
tSolution construir_solucion_grasp(HeuristicProblem* problem, mt19937& rng) {
    
    int num_nodes = problem->getSolutionDomainRange().second;
    int m = problem->getSolutionSize();
    tSolution solucion; // Sel
    vector<tOption> candidatos(num_nodes); // S
    for (size_t i = 0; i < num_nodes; i++) candidatos[i] = i;

    // Cast para acceder a la lista de adyacencia
    SnimpProblem* snimp = dynamic_cast<SnimpProblem*>(problem);

    // 2. Calcular las heurísticas de todos los nodos, H
    // Usar la función heuristic existente para mayor eficiencia
    vector<tHeuristic> H_inicial = problem->heuristic(solucion, candidatos);
    vector<tHeuristic> H(num_nodes, 0.0f);
    for (size_t i = 0; i < candidatos.size(); ++i) {
        H[candidatos[i]] = H_inicial[i];
    }

    // 3. Escoger el primer nodo aleatoriamente en Sel, y eliminarlo de S: S = S – si*
    uniform_int_distribution<> dist_cand(0, candidatos.size() - 1);
    int idx0 = dist_cand(rng);
    int primer_nodo = candidatos[idx0];
    solucion.push_back(primer_nodo);
    candidatos.erase(candidatos.begin() + idx0);

    // while (|Sel| < m)
    while (solucion.size() < m) {
        // 3. Actualizar H eliminando para cada nodo n vecino si* sus vecinos:
        // hj = hj – |Nu+| para todo j es vecino de i
        if (!solucion.empty()) {
            int ultimo_insertado = solucion.back(); // si* (último nodo insertado)
            const auto& vecinos_ultimo = snimp->get_neighbors(ultimo_insertado);
            
            // Crear set de candidatos para búsquedas O(1)
            unordered_set<int> candidatos_set(candidatos.begin(), candidatos.end());
            
            // Contar vecinos del último insertado que siguen en candidatos (una sola vez)
            int vecinos_en_candidatos = 0;
            for (int vecino : vecinos_ultimo) {
                if (candidatos_set.count(vecino)) {
                    vecinos_en_candidatos++;
                }
            }
            
            // Para cada vecino j del nodo recién insertado (si*)
            for (int j : vecinos_ultimo) {
                // Solo actualizar si j sigue siendo candidato
                if (candidatos_set.count(j)) {
                    // hj = hj – |Nu+|
                    H[j] = max(0.0f, H[j] - (float)vecinos_en_candidatos);
                }
            }
        }

        // 4. Actualizar hmax, hmin μ = hmax - rand() · (hmax - hmin)
        vector<tHeuristic> H_candidatos;
        H_candidatos.reserve(candidatos.size()); // Pre-reservar memoria
        for (int candidato : candidatos) {
            H_candidatos.push_back(H[candidato]);
        }
        
        tHeuristic heurmax = *max_element(H_candidatos.begin(), H_candidatos.end());
        tHeuristic heurmin = *min_element(H_candidatos.begin(), H_candidatos.end());
        uniform_real_distribution<> dist_real(0.0, 1.0);
        double rand_val = dist_real(rng);
        double umbral = heurmax - rand_val * (heurmax - heurmin);

        // 5. Escoger los nodos no seleccionados con heurística superior a μ y meterlo en LRC
        vector<size_t> LRC_idx;
        for (size_t i = 0; i < candidatos.size(); ++i) {
            if (H[candidatos[i]] >= umbral) {
                LRC_idx.push_back(i);
            }
        }
        
        // Si LRC está vacío, incluir al menos el mejor candidato
        if (LRC_idx.empty()) {
            auto max_it = max_element(H_candidatos.begin(), H_candidatos.end());
            size_t best_idx = distance(H_candidatos.begin(), max_it);
            LRC_idx.push_back(best_idx);
        }

        // 6. Escoger aleatoriamente un elemento si* de LRC
        uniform_int_distribution<> dist_lrc(0, LRC_idx.size() - 1);
        size_t elegido_idx = LRC_idx[dist_lrc(rng)];
        int elegido = candidatos[elegido_idx];

        // 7. Incluir si* en Sel: Sel = Sel ∪ {si*}
        solucion.push_back(elegido);

        // 8. Eliminar si* de S: S = S - {si*}
        candidatos.erase(candidatos.begin() + elegido_idx);
    }
    
    return solucion;
}
