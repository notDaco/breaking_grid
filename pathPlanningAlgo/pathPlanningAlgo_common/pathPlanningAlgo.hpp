#include "breaking_grid_common.hpp"
#include "gridMap.hpp"

class pathPlanningAlgo {

    protected:

        inline static gridMap* occupancy_map = nullptr;
        std::vector<Points> path{};

    public:

        pathPlanningAlgo(gridMap& grid_map);
        virtual void computePath() = 0;
        void printPath() const;

};