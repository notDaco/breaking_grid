#include "breaking_grid_common.hpp"
#include "bfs.hpp"
#include "dijkstra.hpp"

int main(void){

    gridMap *occupancy_map_ptr = nullptr;
    gridMap occupancy_map(0,0,0);

    std::uint8_t new_map = 0;

    std::cout << std::endl;

    while(1){

        std::cout << "What do you want to do?\n";
        std::cout << "[1]: Generate a new occupancy map\n";
        std::cout << "[2]: Change free-point percentage of the occupancy map\n";
        std::cout << "[3]: Apply Breadth-First Search (BFS) algorithm\n";
        std::cout << "[4]: Apply Dijkstra algorithm\n";
        std::cout << "[5]: Exit\n";

        std::string ans;
        std::cout << "\nChoose: ";
        std::cin >> ans;

        if (ans == "1" || ans == "[1]"){

            occupancy_map = createMap();
            occupancy_map_ptr = &occupancy_map;
            new_map = 1;

            occupancy_map.printMap();

        } else if (ans == "2" || ans == "[2]"){

            if (occupancy_map_ptr == nullptr){

                std::cerr << "There is no map loaded\n\n";
            
            } else {
            
                int pct_free_points;
                std::cout << "\nInsert the percentage of how many free points you want: ";
                std::cin >> pct_free_points;

                std::vector<std::vector<std::uint8_t>> actual_map = occupancy_map_ptr->getMap();

                occupancy_map = gridMap((std::uint8_t)pct_free_points, (std::uint16_t)actual_map[0].size(), (std::uint16_t)actual_map.size());
                
                occupancy_map_ptr = &occupancy_map;

                new_map = 1;
                
                occupancy_map.printMap();
            
            }

        } else if (ans == "3" || ans == "[3]"){

            if (occupancy_map_ptr == nullptr){

                std::cerr << "There is no map loaded\n\n";

            } else {

                bfs bfs_algo(*occupancy_map_ptr, new_map);
                bfs_algo.computePath();
                bfs_algo.printPath();

                new_map = 0;

            }

        } else if (ans == "4" || ans == "[4]"){

            if (occupancy_map_ptr == nullptr){

                std::cerr << "There is no map loaded\n\n";

            } else {

                dijkstra dijkstra_algo(*occupancy_map_ptr, new_map);
                dijkstra_algo.computePath();
                dijkstra_algo.printPath();

                new_map = 0;

            }

        } else if (ans == "5" || ans == "[5]"){

            break;

        } else {

            std::cerr << "Wrong insertion!\n\n";
            
        }


    }

    return 1;

}