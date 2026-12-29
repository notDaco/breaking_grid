#ifndef GRIDMAP_HPP
#define GRIDMAP_HPP

#include "breaking_grid_common.hpp"

class gridMap {

    private:
        
        std::vector<std::vector<std::uint8_t>> grid_map;
        Points init_pose{};
        Points final_pose{};
        std::uint8_t init_ok{};
        std::uint8_t final_ok{};

    public:

        gridMap(std::uint8_t pct_free_points, std::uint16_t size_x, std::uint16_t size_y);
        
        std::vector<std::vector<std::uint8_t>> getMap() const;
        void printMap() const;
        int setBoundaryPoses();
        Points getInitPose() const;
        Points getFinalPose() const;

};

gridMap createMap();

Neighbour neighIdentification(Points pose, std::vector<std::vector<std::uint8_t>>* map);

#endif