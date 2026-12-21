#include "breaking_grid_common.hpp"
#include "gridMap.hpp"

class pathPlanningAlgo {

    protected:

        inline static gridMap occupancy_map{0, 0, 0};
        std::vector<Points> path{};

    public:

        pathPlanningAlgo();
        virtual void computePath() = 0;
        void printPath() const;

};