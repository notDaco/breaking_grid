#include "breaking_grid_common.hpp"
#include "bfs.hpp"

int main(void){

    while(1){

        std::cout << "What do you want to do?\n";
        std::cout << "[1]: Generate a new occupancy map\n";
        std::cout << "[2]: Change free-point percentage of the occupancy map\n";
        std::cout << "[3]: Apply Breadth-First Search (BFS) algorithm\n";

        std::string ans;
        std::cout << "\nChoose: ";
        std::cin >> ans;

        


    }

    aStar prova;
    prova.computePath();
    prova.printPath();

    return 1;

}