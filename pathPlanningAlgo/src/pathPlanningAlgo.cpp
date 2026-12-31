#include "pathPlanningAlgo.hpp"

pathPlanningAlgo::pathPlanningAlgo(gridMap& grid_map, std::uint8_t new_map){

    if (occupancy_map == nullptr || new_map){

        occupancy_map = &grid_map;
        occupancy_map->setBoundaryPoses();

        graph_mat = {};

        createAdjMatrix();

    }

};


void pathPlanningAlgo::printPath() const {

    if (path.nodes.size() == 0){
        std::cerr << "Path is not being computed or there is no path that could lead to final destination\n";
        return;
    }

    // DA FARE IL CONTROLLO SE L'ALGO RITORNA UN PATH NON COMPLETO E QUINDI C'E' UN PROBLEMA NELLA BACKPROPAGATION

    std::cout << "\n";

    Points init_pose = occupancy_map->getInitPose();
    Points final_pose = occupancy_map->getFinalPose();
    std::vector<std::vector<std::uint8_t>> grid_map = occupancy_map->getMap();
    Points handle;

    for(int j = grid_map.size() - 1; j >= 0; j += -1){
        for(int i = 0; i < grid_map[0].size(); i++){
            
            handle = {(std::uint16_t)i, (std::uint16_t)j};

            if (handle == init_pose){
                std::cout << "\033[1;34m" << (int)grid_map[j][i] << "\033[0m" << "    ";
            } else if (handle == final_pose){
                std::cout << "\033[1;31m" << (int)grid_map[j][i] << "\033[0m" << "    ";
            } else if (checkPresence(handle, &path.nodes)){
                std::cout << "\033[1;32m" << (int)grid_map[j][i] << "\033[0m" << "    ";
            } else {
                std::cout << (int)grid_map[j][i] << "    ";
            }  
        }

        std::cout << "\n";
    }

    std::cout << "\n" << "init_pose: " << "(" << init_pose.x + 1 << "," << init_pose.y + 1 << ")\n";
    std::cout << "\n" << "final_pose: " << "(" << final_pose.x + 1 << "," << final_pose.y + 1 << ")\n\n";
    
    std::cout << "Length of the path: " << path.length << "\n";
    std::cout << "Cost of the path: " << path.cost;

    std::cout << "\n\n";

};


void pathPlanningAlgo::createAdjMatrix(){

    if(occupancy_map == nullptr){
        std::cout << "There is no map loaded\n";
        return;
    }

    std::vector<std::vector<std::uint8_t>> act_grid = occupancy_map->getMap();

    std::random_device rd;
    std::mt19937 gen(rd());         
    
    std::uniform_real_distribution<float> random_weight(0, 10);
    
    for(int j = 0; j < act_grid.size(); j++){
        for(int i = 0; i < act_grid[0].size(); i++){

            if (act_grid[j][i] == (std::uint8_t)1){

                Points handle = {(std::uint16_t)i, (std::uint16_t)j};

                graph_mat.nodes_vec.push_back(handle);
            
            }

        }
    }

    std::uint32_t nodes_len = graph_mat.nodes_vec.size();

    graph_mat.weights_mat.resize(nodes_len);
    for(int i = 0; i < nodes_len; i++){
        graph_mat.weights_mat[i].resize(nodes_len);
    }

    for(int j = 0; j < nodes_len; j++){
        for(int i = 0; i < nodes_len; i++){

            if (i == j){
                
                graph_mat.weights_mat[j][i] = 0;

            } else {

                graph_mat.weights_mat[j][i] = std::numeric_limits<float>::infinity();

            }

        }
    }

    for(int i = 0; i < nodes_len; i++){

        Points handle = graph_mat.nodes_vec[i];

        Neighbour act_neigh = neighIdentification(handle, &act_grid);

        if(act_neigh.up_free){
            Points tmp = {handle.x, (std::uint16_t)(handle.y + 1)};
            std::uint32_t idx = findArrayIdx(tmp, &graph_mat.nodes_vec);
            graph_mat.weights_mat[i][idx] = random_weight(gen);
            //PER ORA CASUALE MA: IDEALMENTE UNA FUNZIONE ESTERNA CHE CALCOLA IL PESO
        }

        if(act_neigh.right_free){
            Points tmp = {(std::uint16_t)(handle.x + 1), handle.y};
            std::uint32_t idx = findArrayIdx(tmp, &graph_mat.nodes_vec);
            graph_mat.weights_mat[i][idx] = random_weight(gen);
            //PER ORA CASUALE MA: IDEALMENTE UNA FUNZIONE ESTERNA CHE CALCOLA IL PESO
        }

        if(act_neigh.down_free){
            Points tmp = {handle.x, (std::uint16_t)(handle.y - 1)};
            std::uint32_t idx = findArrayIdx(tmp, &graph_mat.nodes_vec);
            graph_mat.weights_mat[i][idx] = random_weight(gen);
            //PER ORA CASUALE MA: IDEALMENTE UNA FUNZIONE ESTERNA CHE CALCOLA IL PESO
        }

        if(act_neigh.left_free){
            Points tmp = {(std::uint16_t)(handle.x - 1), handle.y};
            std::uint32_t idx = findArrayIdx(tmp, &graph_mat.nodes_vec);
            graph_mat.weights_mat[i][idx] = random_weight(gen);
            //PER ORA CASUALE MA: IDEALMENTE UNA FUNZIONE ESTERNA CHE CALCOLA IL PESO
        }

    }

};