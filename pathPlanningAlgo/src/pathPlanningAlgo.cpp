#include "pathPlanningAlgo.hpp"

pathPlanningAlgo::pathPlanningAlgo(gridMap& grid_map){

    //if (occupancy_map == nullptr){

        //std::cout << "There is no map loaded\n";

        occupancy_map = &grid_map;
        occupancy_map->setBoundaryPoses();

    // } else {

    //     std::string ans;
    //     std::cout << "Do you want to change map? [y/n]\n";
    //     std::cin >> ans;

    //     while(ans != "y" && ans != "n"){
            
    //         std::cout << "Answer not valid\n";
    //         std::cout << "Do you want to change map? [y/n]\n";
    //         std::cin >> ans;

    //     }

    //     if(ans == "y"){

    //         *occupancy_map = createMap();
    //         occupancy_map->setBoundaryPoses();

    //     }

    // }

};


void pathPlanningAlgo::printPath() const {

    if (path.size() == 0){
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
            } else if (checkPresence(handle, &path)){
                std::cout << "\033[1;32m" << (int)grid_map[j][i] << "\033[0m" << "    ";
            } else {
                std::cout << (int)grid_map[j][i] << "    ";
            }  
        }

        std::cout << "\n";
    }

    std::cout << "\n" << "init_pose: " << "(" << init_pose.x + 1 << "," << init_pose.y + 1 << ")\n";
    std::cout << "\n" << "final_pose: " << "(" << final_pose.x + 1 << "," << final_pose.y + 1 << ")\n\n";  

    std::cout << "\n";

};