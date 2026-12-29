#include "pathPlanningAlgo.hpp"

class dijkstra : public pathPlanningAlgo {

    public:

        dijkstra(gridMap& grid_map, std::uint8_t new_map) : pathPlanningAlgo(grid_map, new_map){};
        void computePath() override;
    
};