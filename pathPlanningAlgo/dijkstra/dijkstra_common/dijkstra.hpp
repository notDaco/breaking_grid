#include "pathPlanningAlgo.hpp"

class dijkstra : public pathPlanningAlgo {

    public:

        dijkstra(gridMap& grid_map) : pathPlanningAlgo(grid_map){};
        void computePath() override;
    
};