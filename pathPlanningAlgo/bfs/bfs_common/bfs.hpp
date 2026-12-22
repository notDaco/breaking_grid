#include "pathPlanningAlgo.hpp"

class bfs : public pathPlanningAlgo {

    public:

        bfs(gridMap& grid_map) : pathPlanningAlgo(grid_map){};
        void computePath() override;
    
};