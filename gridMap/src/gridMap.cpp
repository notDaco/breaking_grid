#include "gridMap.hpp"

gridMap::gridMap(std::uint8_t pct_free_points, std::uint16_t size_x, std::uint16_t size_y){

    std::random_device rd;
    std::mt19937 gen(rd());         
    
    std::uniform_int_distribution<int> map(0, 100);

    for(int j = 0; j < size_y; j++){
        std::vector<std::uint8_t> row; 
        for(int i = 0; i < size_x; i++){
            std::uint8_t tmp = (std::uint8_t)map(gen);
            if (pct_free_points == 100 || pct_free_points == 0){
                row.push_back((std::uint8_t)(pct_free_points/100));
            } else if (tmp >= (100 - pct_free_points)){
                row.push_back((std::uint8_t)1); 
            } else {
                row.push_back((std::uint8_t)0);
            }
        }
        grid_map.push_back(row);
        row.clear();
    }

    // 0 means occupied point, 1 means free point
}

std::vector<std::vector<std::uint8_t>> gridMap::getMap() const {
    return grid_map;
}

void gridMap::printMap() const {

    std::cout << "\n";

    if (!init_ok && !final_ok) {
        
        for(int j = grid_map.size() - 1; j >= 0; j += -1){
            for(int i = 0; i < grid_map[0].size(); i++){    
                std::cout << (int)grid_map[j][i] << "    "; 
            }
            std::cout << "\n";
        }

    } else if(init_ok && final_ok) {

        for(int j = grid_map.size() - 1; j >= 0; j += -1){
            for(int i = 0; i < grid_map[0].size(); i++){    
                if (i == init_pose.x && j == init_pose.y){
                    std::cout << "\033[1;34m" << (int)grid_map[j][i] << "\033[0m" << "    ";
                } else if (i == final_pose.x && j == final_pose.y){
                    std::cout << "\033[1;31m" << (int)grid_map[j][i] << "\033[0m" << "    ";
                } else {
                    std::cout << (int)grid_map[j][i] << "    ";
                }  
            }
            std::cout << "\n";
        }

        std::cout << "\n" << "init_pose: " << "(" << init_pose.x + 1 << "," << init_pose.y + 1 << ")\n";
        std::cout << "\n" << "final_pose: " << "(" << final_pose.x + 1 << "," << final_pose.y + 1 << ")\n\n";
    
    }

    std::cout << "\n";

}

int gridMap::setBoundaryPoses(){

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<std::uint16_t> pos_x(0, grid_map[0].size() - 1);
    std::uniform_int_distribution<std::uint16_t> pos_y(0, grid_map.size() - 1);

    size_t max_iters = C_SAFETY_PARAM * (grid_map[0].size() * grid_map.size());
    size_t safety_counter = 0;

    init_ok = 0;
    final_ok = 0;

    std::uint8_t same_points = 1;

    while((init_ok == ((std::uint8_t)0) || final_ok == (std::uint8_t)0) && safety_counter <= max_iters && same_points){

        if (init_ok == (std::uint8_t)0){
            
            init_pose.x = pos_x(gen);
            init_pose.y = pos_y(gen);

            if (grid_map[init_pose.y][init_pose.x] == (std::uint8_t)1){
                init_ok = (std::uint8_t)1;
            }

        }

        if (final_ok == (std::uint8_t)0){
            
            final_pose.x = pos_x(gen);
            final_pose.y = pos_y(gen);

            if (grid_map[final_pose.y][final_pose.x] == (std::uint8_t)1){
                final_ok = (std::uint8_t)1;
            }

        }

        if (final_ok && init_ok){
            if ((init_pose.x == final_pose.x) && (init_pose.y == final_pose.y)){
                same_points = (std::uint8_t)1;
                init_ok = (std::uint8_t)0;
                final_ok = (std::uint8_t)0;
            } else {
                same_points = (std::uint8_t)0;
            }
        }

        safety_counter++;
    }

    if((safety_counter > max_iters) && (init_ok == (std::uint8_t)0 && final_ok == (std::uint8_t)0)){
        std::cerr << "\nReached max iterations number to find valid starting/ending points.\n" << 
        "Try again or change free points percentage.\n";
        return 0;
    }

    return 1;
    
}

Points gridMap::getInitPose() const {
    return init_pose;
}

Points gridMap::getFinalPose() const {
    return final_pose;
}