#include "breaking_grid_common.hpp"
#include "gridMap.hpp"

gridMap createMap(){

    int size_x;
    std::cout << "\nInsert x-size of the grid map: ";
    std::cin >> size_x;

    int size_y;
    std::cout << "\nInsert y-size of the grid map: ";
    std::cin >> size_y;

    int pct_free_points;
    std::cout << "\nInsert the percentage of how many free points you want: ";
    std::cin >> pct_free_points;

    gridMap grid_map((std::uint8_t)pct_free_points, (std::uint16_t)size_x, (std::uint16_t)size_y);

    return grid_map;

}